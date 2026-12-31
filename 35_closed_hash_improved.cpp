#include <iostream>
#include <string>
#include <vector>
#include <functional>
#include <utility>
using namespace std;

// 闭散列（Closed Hashing）也叫开放定址法（Open Addressing）
// 哈希冲突后，不额外申请链表结点，而是在哈希表内部继续寻找空位置。
// 常见探测方法：
// 1. 线性探测：index = (start + i) % capacity
// 2. 二次探测：index = (start + i * i) % capacity

enum State
{
    EMPTY,   // 从未存放过数据
    EXIST,   // 当前有有效数据
    DELETE   // 曾经有数据，但已经被删除（墓碑标记）
};

template<class T>
struct HashData
{
    T _data;
    State _state;

    HashData()
        : _state(EMPTY)
    {}
};

// K      : key 的类型
// T      : 实际存入哈希表的数据类型
// KeyOfT : 从 T 中取出 key 的仿函数
// Hash   : 把 K 转换成 size_t 的哈希函数，默认使用 std::hash<K>
template<class K, class T, class KeyOfT, class Hash = std::hash<K>>
class HashTable
{
public:
    HashTable(size_t capacity = 10)
        : _tables(capacity < 10 ? 10 : capacity)
        , _num(0)
        , _deleteNum(0)
    {}

    bool Insert(const T& data)
    {
        // 对开放定址法来说，表越满，冲突越严重。
        // 这里把“有效元素 + DELETE 墓碑”一起考虑，达到 70% 就重新哈希。
        if ((_num + _deleteNum + 1) * 10 >= _tables.size() * 7)
        {
            Rehash(_tables.size() * 2);
        }

        KeyOfT keyOfT;
        Hash hash;
        const K& key = keyOfT(data);

        size_t start = hash(key) % _tables.size();
        size_t firstDelete = _tables.size();

        // 最多探测一整张表，防止哈希表没有 EMPTY 时死循环。
        for (size_t i = 0; i < _tables.size(); ++i)
        {
            size_t index = (start + i) % _tables.size();

            if (_tables[index]._state == EXIST)
            {
                // key 已存在，不允许重复插入。
                if (keyOfT(_tables[index]._data) == key)
                {
                    return false;
                }
            }
            else if (_tables[index]._state == DELETE)
            {
                // DELETE 可以复用，但不能立刻插入。
                // 因为后面可能还有一个相同 key 的 EXIST 元素。
                if (firstDelete == _tables.size())
                {
                    firstDelete = index;
                }
            }
            else // EMPTY
            {
                // 如果前面遇到过 DELETE，优先复用墓碑位置。
                size_t insertIndex =
                    (firstDelete == _tables.size()) ? index : firstDelete;

                _tables[insertIndex]._data = data;
                _tables[insertIndex]._state = EXIST;
                ++_num;

                if (insertIndex == firstDelete)
                {
                    --_deleteNum;
                }

                return true;
            }
        }

        // 理论上由于前面的扩容，这里一般不会发生。
        // 如果整张表只有 EXIST/DELETE，没有 EMPTY，则复用 DELETE。
        if (firstDelete != _tables.size())
        {
            _tables[firstDelete]._data = data;
            _tables[firstDelete]._state = EXIST;
            ++_num;
            --_deleteNum;
            return true;
        }

        // 兜底：扩容后重新插入。
        Rehash(_tables.size() * 2);
        return Insert(data);
    }

    HashData<T>* Find(const K& key)
    {
        if (_tables.empty())
        {
            return nullptr;
        }

        KeyOfT keyOfT;
        Hash hash;
        size_t start = hash(key) % _tables.size();

        for (size_t i = 0; i < _tables.size(); ++i)
        {
            size_t index = (start + i) % _tables.size();

            // 遇到 EMPTY 才能确定：后面不可能再有这个 key。
            if (_tables[index]._state == EMPTY)
            {
                return nullptr;
            }

            // DELETE 不能直接停止查找，要继续往后探测。
            if (_tables[index]._state == EXIST &&
                keyOfT(_tables[index]._data) == key)
            {
                return &_tables[index];
            }
        }

        return nullptr;
    }

    const HashData<T>* Find(const K& key) const
    {
        return const_cast<HashTable*>(this)->Find(key);
    }

    bool Erase(const K& key)
    {
        HashData<T>* ret = Find(key);
        if (ret == nullptr)
        {
            return false;
        }

        // 开放定址法不能直接把位置改成 EMPTY，
        // 否则会截断后面发生冲突的数据的查找路径。
        ret->_state = DELETE;
        --_num;
        ++_deleteNum;

        return true;
    }

    size_t Size() const
    {
        return _num;
    }

    size_t Capacity() const
    {
        return _tables.size();
    }

    double LoadFactor() const
    {
        return _tables.empty() ? 0.0
                               : static_cast<double>(_num) / _tables.size();
    }

    void Print() const
    {
        for (size_t i = 0; i < _tables.size(); ++i)
        {
            cout << '[' << i << "] ";

            if (_tables[i]._state == EMPTY)
                cout << "EMPTY";
            else if (_tables[i]._state == DELETE)
                cout << "DELETE";
            else
                cout << "EXIST";

            cout << '\n';
        }
    }

private:
    void Rehash(size_t newCapacity)
    {
        HashTable<K, T, KeyOfT, Hash> newHT(newCapacity);

        // 扩容不能简单复制原下标。
        // capacity 改变后，hash(key) % capacity 的结果也可能改变，
        // 所以所有有效元素都必须重新计算位置。
        for (size_t i = 0; i < _tables.size(); ++i)
        {
            if (_tables[i]._state == EXIST)
            {
                newHT.Insert(_tables[i]._data);
            }
        }

        _tables.swap(newHT._tables);
        _num = newHT._num;
        _deleteNum = newHT._deleteNum;
    }

private:
    // 原代码这里写成 vector<HashData<K>> 是一个关键问题：
    // 哈希表真正保存的是 T，所以应当是 HashData<T>。
    vector<HashData<T>> _tables;

    size_t _num;        // 有效元素个数
    size_t _deleteNum;  // DELETE 墓碑个数
};

// -------------------- set 场景 --------------------
struct SetKeyOfT
{
    const int& operator()(const int& value) const
    {
        return value;
    }
};

// -------------------- map 场景 --------------------
struct MapKeyOfT
{
    const string& operator()(const pair<string, int>& kv) const
    {
        return kv.first;
    }
};

int main()
{
    // 1. 模拟 unordered_set<int>
    HashTable<int, int, SetKeyOfT> hs;

    hs.Insert(1);
    hs.Insert(11);  // 1 和 11 在容量为 10 时发生冲突
    hs.Insert(21);  // 继续冲突，线性向后探测
    hs.Insert(31);

    cout << boolalpha;
    cout << "find 21: " << (hs.Find(21) != nullptr) << '\n';

    hs.Erase(11);
    cout << "erase 11, find 11: " << (hs.Find(11) != nullptr) << '\n';

    // 删除 11 后，21 仍然必须能找到。
    // 这就是为什么删除位置不能直接改成 EMPTY。
    cout << "after erase 11, find 21: " << (hs.Find(21) != nullptr) << '\n';

    cout << "size: " << hs.Size()
         << ", capacity: " << hs.Capacity()
         << ", load factor: " << hs.LoadFactor() << '\n';

    // 2. 模拟 unordered_map<string, int>
    HashTable<string, pair<string, int>, MapKeyOfT> hm;
    hm.Insert({"apple", 10});
    hm.Insert({"banana", 20});

    auto ret = hm.Find("apple");
    if (ret)
    {
        cout << "apple -> " << ret->_data.second << '\n';
    }

    return 0;
}
