#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#define FABLE_RETAIL_STLP_LIST
#include "stlport/fable_containers.h"
class CClass;
namespace std {
// Call the three explicit instantiations from the subject object.
typedef _List_iterator<CClass*,_Const_traits<CClass*> > ClassCursor;
template<> ClassCursor::_List_iterator(const ClassCursor::iterator&);
template<> ClassCursor::reference ClassCursor::operator*() const;
template<> ClassCursor& ClassCursor::operator++();
}
int main()
{
    std::_List_node<CClass*> nodes[64];
    unsigned storage[64];
    for (int n=1;n<=64;++n) {
        for (int i=0;i<n;++i) {
            nodes[i]._M_next=&nodes[(i+1)%n];
            nodes[i]._M_prev=&nodes[(i+n-1)%n];
            nodes[i]._M_data=i%3 ? reinterpret_cast<CClass*>(&storage[i]) : 0;
        }
        for (int j=0;j<n;++j) {
            std::ClassCursor::iterator origin(&nodes[j]);
            std::ClassCursor cursor(origin);
            if (cursor._M_node!=&nodes[j] || &*cursor!=&nodes[j]._M_data) return 1;
            if (*cursor!=nodes[j]._M_data || &++cursor!=&cursor) return 2;
            if (cursor._M_node!=&nodes[(j+1)%n] || origin._M_node!=&nodes[j]) return 3;
        }
    }
    puts("00986b10_TEST PASS");
    return 0;
}
