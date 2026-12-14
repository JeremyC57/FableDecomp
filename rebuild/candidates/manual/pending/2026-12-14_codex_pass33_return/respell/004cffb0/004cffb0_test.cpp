#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <stdlib.h>
#include <new>
#include <assert.h>
#define FABLE_RETAIL_STLP_SET
#include "004cffb0.cpp"
typedef std::_Rb_tree_base<unsigned long,std::allocator<unsigned long> > Base;
struct Probe : Base {
    Probe(bool missing) : Base(std::allocator<unsigned long>()) {
        assert(_M_header._M_data);
        if (missing) {
            _M_header.deallocate(_M_header._M_data,1);
            _M_header._M_data=0;
        }
    }
};
int main() {
    for (int i=0;i<8192;++i) { Probe owner((i&1)!=0); }
    puts("004cffb0_TEST PASS 8192 cases");
    return 0;
}
