// CAnimationEntry::~CAnimationEntry() -- release the entry's component map
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00450BBA, length 26 bytes.
// Name: all three PDBs have ??1CAnimationEntry@@QAE@XZ. It is written in the header: FableWin.pdb has it at 0x019F5FC4 on line 80 of animation_set.hpp.
// Callees: virtual slot 1 (+0x04) of the component map when its count reaches zero.
// Shape: `and dword ptr [esi+0Ch],0` for the null store marks a size-optimised translation unit; engine/CAnimationEntry.h gives the body under
//   optimize("s"). The counted pointer's destructor is expanded.
// Leaf: ??1CAnimationEntry@@QAE@XZ
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_DTOR_DIRECT_CLEAR
#define FABLE_RETAIL_CANIMATIONENTRY_DTOR_SIZE_BODY
#include "engine/CAnimationEntry.h"
#pragma optimize("s", on)

// A helper that Fable.exe does not have: the call makes the compiler write the inline destructor out, which is this row.
namespace {
template<class T> __declspec(noinline) void destroy(T* p) { p->~T(); }
template void destroy<CAnimationEntry>(CAnimationEntry*);
}
