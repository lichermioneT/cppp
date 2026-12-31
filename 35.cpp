#include <set>
#include <map>
#include <string>
#include <iostream>
#include <unordered_map>
#include <vector>
#include <unordered_set>
#include <chrono>
using namespace std;
using namespace chrono;

// map/set 和 unordered_map和unordered_set有什么联系和区别
// 1.它们都可以实现 key和key/value的搜索场景，功能和使用基本一样的
// 2.map/set的底层是红黑树，增删查改复杂度LOGn  遍历出来有序的
// 3.unordered_map/unordered_set的底层是哈希，增删查改的复杂度1  遍历出来无序的
// 4.map/set双向迭代器， unordered_map/unordered_set单向迭代器

// 1.直接定制法。映射只跟关键字直接或者间接相关
// 2.除留余数法。哈希冲突了，不同的值映射到同一个位置
//   1.搜索树还取决于树的高度，也就是说数据量越大效率逐步降低
//   2.而哈希通过映射关系进行查找，效率非常高，那么哈希最大的问题，解决哈希冲突。

// 闭散列：开发定址法。哈希表效率：哈希冲突。
// 1开发定址法：线程探测
// 1开发定址法：二次探测

// 除留余数法：不是每个值一个位置。限定的空间将我们的值，映射进去。key mod size 取余数。
//              不同的值，映射到同一个位置，导致哈希冲突。哈希冲突越多，效率越低。
//              如何解决哈希冲突。
//              1.闭散列，开放定制法。 a.线程探测 b.二次探测
//              2.开散列，拉链法。哈希桶。挂起来。重点

enum State 
{
  EMPTY,
  EXITS,
  DELETE
};

template<class T>
struct HashData
{
  T _data;
  State _state;
};

template<class K, class T, class KeyOfT>
class HashTable
{
public:
  bool Insert(const T& d)
  {
    // 负载因子，衡量哈希表数据满的程度，越满效率越低。
    // 重新开空间，重新映射的。
    


    KeyOfT koft;

    size_t index = koft(d) % _tables.size();
    while(_tables[index]._state == EXITS)
    {
      // 1,存在，插入失败
      if(koft(_tables[index]._data) == koft(d))
      {
        return false;
      }

      ++index;
      if(index == _tables.size())
      {
        index = 0;
      }
    }

    _tables[index]._data = d;
    _tables[index]._state = EXITS;
    _num++;

    return true;
  }

  HashData<T>* Find(const K& key)
  {
    KeyOfT koft;
    size_t index = key % _tables.size();
    
    while(_tables[index]._state != EMPTY)
    {
      if(koft(_tables[index]._data) == key)
      {
        if(_tables[index]._state == EXITS)
        {
          return &_tables[index];
        }
        else if(_tables[index]._state == DELETE)
        {
          return  nullptr;
        }
      }
      
      ++index;

      if(index == _tables.size())
      {
        index = 0;
      }
    }

    return nullptr;
  }
  
  bool Erase(const K& key)
  {
    HashData<T>* ret = Find(key);
    if(ret)
    {
      ret->_state = DELETE;
      _num--;
      return true;
    }
    else 
    {
      return false;
    }
  }

private:
  vector<HashData<K>> _tables;
  int _num;         // 有效数据个数
};



int main()
{
  return 0;
}
