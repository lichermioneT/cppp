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

void test()
{
    int n = 1000000;

    vector<int> v;
    v.reserve(n);

    set<int> s;

    // vector
    auto t1 = steady_clock::now();

    for (int i = 0; i < n; ++i)
    {
        v.push_back(i);
    }

    auto t2 = steady_clock::now();

    cout << "vector: "
         << duration_cast<chrono::milliseconds>(t2 - t1).count()
         << " ms" << endl;

    // set
    auto t3 = steady_clock::now();

    for (int i = 0; i < n; ++i)
    {
        s.insert(i);
    }

    auto t4 = steady_clock::now();

    cout << "set: "
         << duration_cast<chrono::milliseconds>(t4 - t3).count()
         << " ms" << endl;
}

void test_unordered_set()
{
// 1.去重(哈希表)
  unordered_set<int> us;
  us.insert(7);
  us.insert(4);
  us.insert(6);
  us.insert(5);
  us.insert(3);
  us.insert(1);
  us.insert(2);
  us.insert(2);
  us.insert(2);
  us.insert(2);
  us.insert(2);

  unordered_set<int>::iterator it = us.begin();
  while(it != us.end())
  {
    cout<< *it << " ";
    ++it;
  }
  cout<<endl;


// 2.去重 + 去重(红黑树)
  set<int> s;
  s.insert(7);
  s.insert(4);
  s.insert(6);
  s.insert(5);
  s.insert(3);
  s.insert(1);
  s.insert(2);
  s.insert(2);
  s.insert(2);
  s.insert(2);
  s.insert(2);

  set<int>::iterator it2 = s.begin();
  while(it2 != s.end())
  {
    cout<< *it2 << " ";
    ++it2;
  }
  cout<<endl;
}

void test_unordered_map()
{
// 1.去重
  unordered_map<int,string> dict;
  dict.insert(make_pair(1, "one"));
  dict.insert(make_pair(3, "three"));
  dict.insert(make_pair(2, "two"));
  dict.insert(make_pair(5, "five"));
  dict.insert(make_pair(4, "four"));
  dict.insert(make_pair(1, "one"));
  dict.insert(make_pair(1, "one"));
  dict[6] = "six";
  unordered_map<int, string>::iterator it = dict.begin();
  while(it != dict.end())
  {
    cout<< it->first << ":" << it->second  << " ";
    ++it;
  }
  cout<<endl;
 
// 2.排序+去重
  map<int, string> m;
  m.insert(make_pair(1, "one"));
  m.insert(make_pair(3, "three"));
  m.insert(make_pair(2, "two"));
  m.insert(make_pair(5, "five"));
  m.insert(make_pair(4, "four"));
  m.insert(make_pair(1, "one"));
  m.insert(make_pair(1, "one"));
  m.insert(make_pair(6, "six"));
  map<int,string>::iterator it2 = m.begin();
  while(it2 != m.end())
  {
      cout<< it2->first << ":" << it2->second << " ";
      ++it2;
  }
  cout<<endl;
}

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


int main()
{
  test();
  return 0;
}
