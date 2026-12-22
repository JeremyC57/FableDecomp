#define FABLE_RETAIL_STLP_ORIGINAL_COPY_TRIVIAL_BACKWARD_PASS22
// Leaf: ?_M_fill_insert@?$vector@DV?$allocator@D@std@@@std@@QAEXPADIABD@Z
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_FILL_CHAR
#define FABLE_RETAIL_STLP_BUILTIN_TRAITS
#define FABLE_RETAIL_STLP_VECTOR_FILL_INSERT_DECL_ONLY
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#include "stlport/fable_containers.h"
namespace std {
template<> inline void vector<char>::_M_fill_insert(iterator pos, size_type n, const char& value) {
    if (n) {
        if (size_type(this->_M_end_of_storage._M_data - this->_M_finish) >= n) {
            char copy = value;
            size_type after = this->_M_finish - pos;
            char* old = this->_M_finish;
            if (after > n) {
                __copy_trivial(old-n, old, old);
                this->_M_finish += n;
                __copy_backward_ptrs(pos,old-n,old,__true_type());
                fill(pos,pos+n,copy);
            } else {
                memset(this->_M_finish, (unsigned char)copy, n-after);
                this->_M_finish += n-after;
                __copy_trivial(pos,old,this->_M_finish);
                this->_M_finish += after;
                fill(pos,old,copy);
            }
        } else { _M_insert_overflow(pos,value,__true_type(),n,false); }
    }
}
}
// The nf86 / nf88 address helper: it makes the compiler emit the pick-any instance; not part of the retail function.
namespace {
void (std::vector<char>::*FillInsertAddress())(std::vector<char>::iterator, std::vector<char>::size_type, const char&) { return &std::vector<char>::_M_fill_insert; }
}
