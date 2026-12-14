// Flags: /Gr
// Leaf: ?__copy_trivial_backward@std@@YIPAXPBX0PAX@Z
#include <stddef.h>
#include <string.h>
namespace std {
void* __fastcall __copy_trivial_backward(const void* first,const void* last,void* result) {
    const ptrdiff_t count=static_cast<const char*>(last)-static_cast<const char*>(first);
    return count>0 ? memmove(static_cast<char*>(result)-count,first,count) : result;
}
}
