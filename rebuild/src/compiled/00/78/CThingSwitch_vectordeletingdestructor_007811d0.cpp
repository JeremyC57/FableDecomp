// CThingSwitch::`vector_deleting_destructor' @ 0x007811D0 (retail, 48 bytes) -- a scalar deleting destructor body (`??_G`, flags in the
// Leaf: ?ScalarDeletingDestructor_007811d0@@YIPAXPAXHI@Z
// Name: ScalarDeletingDestructor_007811d0 is a generated link-only stand-in (owner 2026-12-21, EXTRA_RULES "generated link-only stand-in names"): there was
//   insufficient naming evidence for this address (no PDB name set, symbol map, RTTI, string or SDK name), so it takes
//   <stem>_<address>; the stem (ScalarDeletingDestructor) says what the body does. descriptive_names.tsv basis generated:link-only:dtor-shape; later evidence replaces it.
//   Deleting destructor; no reference found by gtable.py; class not determinable.
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// stack slot, __thiscall shape modelled as __fastcall with a dead edx): destroys the members last-to-first,
// +0x24 CBaseIntelligentPointer (~ @ 0x00A01C10), +0x1c CBaseIntelligentPointer (~ @ 0x00A01C10), then the base CCharString (~ @ 0x0099EAE0), and frees the block with operator delete
// (MSVCR71 thunk 0x00BFE9BC) when flags & 1. Each callee is declared under its own identity (vtable RTTI /
// retail labels); the class itself is not attributed, so it is named by address.
#pragma optimize("t", on)
class CCharString { public:                        // one word: CCharStringData*
    void* PStringData;
    ~CCharString();                         // 0x0099EAE0 (release @ 0x0099E9B0, instance count 0x013BD800)
};
class CBaseObject;
class CBaseObjectPointer;
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"
void __cdecl operator delete(void* block);  // MSVCR71 import thunk 0x00BFE9BC

#pragma pack(push, 1)
struct CObject_007811d0 : CCharString {
    unsigned char _pad1c[0x18];
    CBaseIntelligentPointer Member1c;           // +0x1c
    CBaseIntelligentPointer Member24;           // +0x24
};
#pragma pack(pop)

void* __fastcall ScalarDeletingDestructor_007811d0(void* self, int, unsigned int flags)
{
    CObject_007811d0* object = static_cast<CObject_007811d0*>(self);
    object->Member24.CBaseIntelligentPointer::~CBaseIntelligentPointer();
    object->Member1c.CBaseIntelligentPointer::~CBaseIntelligentPointer();
    object->CCharString::~CCharString();
    if (flags & 1)
        operator delete(object);
    return self;
}
