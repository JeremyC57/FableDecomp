// Leaf: ?__copy_trivial@std@@YIPAXPBX0PAX@Z
// Descriptive: one-source:caller. The frozen relocation from 00485b6c and the shared 30-byte STLport memmove body use this spelling.
// Flags: /O2 /Oy /W3
#include <string.h>

// The const byte distance is the STLport _algobase.h random-access range.
namespace std {
inline void* __fastcall __copy_trivial(const void* first, const void* last, void* result)
{
    if (last != first)
        result = static_cast<char*>(memmove(result, first, static_cast<const char*>(last) - static_cast<const char*>(first)))
               + (static_cast<const char*>(last) - static_cast<const char*>(first));
    return result;
}
}

// Fidelity: taking the address emits the STLport inline copy as its own selectable function.
namespace {
typedef void* (__fastcall *CopyRange)(const void*,const void*,void*);
static CopyRange const& copyRange = &std::__copy_trivial;
}
