#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
namespace std {
template<class T>class allocator {};
template<class T>struct _Nonconst_traits {};
template<class T>struct _List_node { _List_node* next; _List_node* prev; T value; };
template<class T,class Traits>struct _List_iterator {
    _List_node<T>* node;
    explicit _List_iterator(_List_node<T>* it=0):node(it){}
};
template<class T,class Alloc=allocator<T> >class list {
protected:
    _List_node<T>* _M_create_node(const T&);
public:
    typedef _List_iterator<T,_Nonconst_traits<T> > iterator;
    _List_node<T>* sentinel;
    iterator insert(iterator,const T&);
};
}
class LongListTest : public std::list<long> {
public:
    using std::list<long>::_M_create_node;
};
int main(){
    LongListTest ls;std::_List_node<long> head;ls.sentinel=&head;
    for(long i=0;i<8192;++i){
        long value=(i-4096)*23;
        std::_List_node<long>* p=ls._M_create_node(value);assert(p && p->value==value);free(p);
    }
    puts("00429fe3_TEST PASS 8192 signed list values and node invariants");
}
