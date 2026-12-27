// CIntelligentPointer_01238c6c::CIntelligentPointer_01238c6c(long tag) -- tagged constructor: a CIntelligentPointer<CThing> member built from 0 and the flag byte at +8 cleared; the class name is still a made-up one (no call in Fable.exe, no table of its own)
// Leaf: ??0CIntelligentPointer_01238c6c@@QAE@J@Z
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00883A30, length 33 bytes (+ int3 padding).
// Callees: CBaseIntelligentPointer::CBaseIntelligentPointer @ 0x00A01B10, CBaseIntelligentPointer::SetPItem
// @ 0x00A01B90 (pushed literal 0; the stack argument is never read, it only selects the overload: ret 4).
// The vtable 0x01238C6C is CIntelligentPointer<CThing>'s (RTTI in Fable.exe): the pointer is a member, not a base; the manifest module CCombatAbilityUseProjectileWeaponDef is a propagated label and wrong
// (this body is a pointer-wrapper constructor, not a def). Sibling default constructor @ 0x008840B0.
// Shape: base ctor call, then `push 0 ; mov ecx,esi ; mov [esi],vtable ; call SetPItem ; mov byte [esi+8],0`
// (the vtable store is scheduled between the argument push and the call), `mov eax,esi` returns this.
// Class (account C, 2026-12-25): the shared engine/CIntelligentPointer.h in place of the local copy; the class table it writes has the one function of Fable.exe's (the deleting destructor).
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHING
#include "engine/CThing.h"
#include "engine/CIntelligentPointer.h"

#pragma pack(push, 1)
struct CIntelligentPointer_01238c6c {
    CIntelligentPointer<CThing> PThing;         // +0x00, vtable 0x01238C6C
    bool Locked;                                // +0x08
    CIntelligentPointer_01238c6c(long tag);
};
#pragma pack(pop)

CIntelligentPointer_01238c6c::CIntelligentPointer_01238c6c(long tag)
    : PThing(0)
    , Locked(false)
{
}
