// CAnimationEntry::~CAnimationEntry() -- destructor of a record whose only non-trivial member is a CIVCountedPointer at +0x0c
// Leaf: ??1CAnimationEntry@@QAE@XZ
// Retail: Fable.exe @ 0x00450BBA, 26 bytes; catalog label "_Dest_val<allocator<pair<EAnimComponent,CIVCountedPointer<..>>>>" is
// wrong (that helper takes the allocator and pointer as arguments; this is a thiscall with `ret`). Callers: 0x00451504
// (`add ecx,4 ; jmp` -- an owner's dtor destroying its member at +4) and the folded vector-deleting dtor 0x00451C83.
// Body: CIVCountedPointer release -- `if (p) { p->Release(); p = 0; }` with Release = `if (--IVRefCount == 0) slot1()`.
// Layout: engine/CAnimationEntry.h (BankIndex, AnimName, GroupName; Components +0x0c, the CIVCountedPointer).
// Opt: size TU (`and dword ptr [esi+0Ch],0`).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_DTOR_DIRECT_CLEAR
#include "engine/CAnimationEntry.h"
#pragma optimize("s", on)
namespace {
void EmitCAnimationEntryDestructor(CAnimationEntry* entry)   // emits the implicit destructor; not a retail function
{
    entry->CAnimationEntry::~CAnimationEntry();
}
}
