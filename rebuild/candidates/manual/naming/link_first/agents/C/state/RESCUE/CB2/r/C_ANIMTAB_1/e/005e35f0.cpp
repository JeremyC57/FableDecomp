// CAnimComponentMap::`scalar deleting destructor'(unsigned int flags) -- destroy the map's vector out of line, the inline base destructor stores the base's table, then free for flag bit 0
// Leaf: ??_GCAnimComponentMap@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005E35F0, 39 bytes; slot 0 of the class table 0x01255878 (RTTI CAnimComponentMap).
// Retail bytes:  push esi ; mov esi,ecx ; lea ecx,[esi+0x8] ; call ~vector ; test byte ptr [esp+8],1 ; mov dword ptr [esi],offset CIVCountedPointeeBase::`vftable' ; je K ; push esi ; call operator delete ; add esp,4 ; K: mov eax,esi ; pop esi ; ret 4
// Callees: the destructor of the vector in Map (+0x08) @ 0x005E3040, operator delete @ 0x00BFE9BC. The destructor is the compiler's in the three PDBs.
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE_FASTCALL
#define FABLE_RETAIL_ANIMCOMPONENT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_CTOR
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RELEASE_INNER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_GET
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CANIMATIONENTRY_GETCOMPONENT
#define FABLE_RETAIL_CANIMATIONENTRY_GETCOMPONENT_BODY
#include "engine/CAnimComponentBase.h"
#include "engine/CAnimationEntry.h"

namespace {
void* MakeOne() { return new CAnimComponentMap; }   // Fidelity: scaffolding, not retail; a use of the class, so that the compiler writes its table and deleting destructor
}
