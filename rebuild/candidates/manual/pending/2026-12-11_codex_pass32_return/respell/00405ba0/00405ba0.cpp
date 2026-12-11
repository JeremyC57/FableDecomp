// Leaf: ?__copy_trivial@std@@YIPAXPBX0PAX@Z
// STLport's POD copy returns the pointer immediately after the copied range.
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_COPY_TRIVIAL_OUTOFLINE
#include "rebuild_abi.h"
#include "fable_compiler.h"
#include "stlport/fable_containers.h"

void* FABLE_FASTCALL std::__copy_trivial(const void* first, const void* last, void* result)
{
    if (last != first) {
        const char* begin = static_cast<const char*>(first);
        const char* end = static_cast<const char*>(last);
        result = static_cast<char*>(memmove(result, first, end - begin)) + (end - begin);
    }
    return result;
}
