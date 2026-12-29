// Behaviour test for 0x0053CB02 std::list<std::pair<long, long> >::insert(position, first, last) for const iterators, linked with the row's object: the
// three iterators go on to _M_insert_dispatch in their order, with a tag.
#include <cstdio>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { ++g_bad; std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
namespace std {
template <class T> class allocator;
template <class A, class B> struct pair { A first; B second; pair() { } pair(const pair& o) : first(o.first), second(o.second) { } };
struct __false_type { };
template <class T> struct _Nonconst_traits { };
template <class T> struct _Const_traits { };
template <class T, class R> struct _List_iterator { void* _M_node; };
template <class T, class A = allocator<T> > class list {
public:
    void* _M_node;
    template <class I> void insert(_List_iterator<T, _Nonconst_traits<T> > position, I first, I last);
    template <class I> void _M_insert_dispatch(_List_iterator<T, _Nonconst_traits<T> > position, I first, I last, const __false_type& tag);
};
}
typedef std::pair<long, long> TValue;
typedef std::_List_iterator<TValue, std::_Nonconst_traits<TValue> > TIterator;
typedef std::_List_iterator<TValue, std::_Const_traits<TValue> > TConst;
static int g_calls = 0; static const void *g_this = 0, *g_position = 0, *g_first = 0, *g_last = 0, *g_tag = 0;
namespace std {
template <class T, class A> template <class I> void list<T, A>::_M_insert_dispatch(_List_iterator<T, _Nonconst_traits<T> > position, I first, I last, const __false_type& tag)
{
    ++g_calls; g_this = this; g_position = position._M_node; g_first = first._M_node; g_last = last._M_node; g_tag = &tag;
}
template void list<TValue>::_M_insert_dispatch<TConst>(TIterator, TConst, TConst, const __false_type&);
}
int main()
{
    int a, b, c, local;
    std::list<TValue> l; l._M_node = 0;
    TIterator position; TConst first, last;
    position._M_node = &a; first._M_node = &b; last._M_node = &c;
    l.insert(position, first, last);
    CHECK(g_calls == 1 && g_this == &l); CHECK(g_position == &a && g_first == &b && g_last == &c);
    CHECK((unsigned)((char*)&local - (char*)g_tag) < 0x1000);        // the tag stands on the stack
    CHECK(l._M_node == 0 && position._M_node == &a && first._M_node == &b && last._M_node == &c);
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("0053cb02_TEST PASS\n");
    return 0;
}
