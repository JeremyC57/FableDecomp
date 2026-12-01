// CScriptedMapBrush scalar deleting destructor -- run ~CScriptedMapBrush, free the object when bit 0 of the flags is set, return it
// Leaf: ?CScriptedMapBrush_scalar_deleting_destructor@@YIPAXPAVCScriptedMapBrush@@HI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x008270C0 (thiscall, flags on the stack, `ret 4`; modelled as a __fastcall free function with
//   the unused edx slot: the same register / stack shape). The compiler's ??_G / ??_E body (slot 0 of vftable 0x01272518); the self
//   stays this free stand-in (a hand-written deleting destructor cannot carry the compiler's name).
// Callee: CScriptedMapBrush::~CScriptedMapBrush() @ 0x0082E780 (Ego_r.pdb / FableWin.pdb ??1CScriptedMapBrush@@UAE@XZ, public
//   virtual), called non-virtually (qualified); operator delete(void*).
// wfn2 WN2C (2026-12-01): the destructor callee moved off the free stand-in ?CScriptedMapBrush_dtor@@YIXPAVCScriptedMapBrush@@@Z onto
//   the shared engine/CScriptedMapBrush.h (opt-ins as the landed 0x0082E8F0 SetThingToDelete) and its PDB destructor.
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CSCRIPTEDMAPBRUSH
#define FABLE_RETAIL_CSCRIPTEDMAPBRUSH_THINGSETS
#include "stlport/fable_map.h"
#include "engine/CScriptedMapBrush.h"

void operator delete(void*);

void* __fastcall CScriptedMapBrush_scalar_deleting_destructor(CScriptedMapBrush* brush, int edx_unused, unsigned int flags)
{
    brush->CScriptedMapBrush::~CScriptedMapBrush();
    if (flags & 1)
        operator delete(brush);
    return brush;
}
