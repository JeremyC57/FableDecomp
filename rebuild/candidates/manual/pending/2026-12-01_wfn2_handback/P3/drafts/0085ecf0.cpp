// __fastcall this=ecx, flags=stack. base /O2 /Oy (no pragma). family len30 x22 (template 00412b00)
// Leaf: ?ScalarDeletingDestructor@CThingMap@@QAEPAXI@Z
// NThingMap::CThingMap scalar deleting destructor (slot 0 of the CThingMap vftable) @ 0x0085ECF0: run the destructor, free when bit 0 of
//   the flags is set, return the object. The self stays the HEAD stand-in member (a hand-written deleting destructor cannot carry the
//   compiler's name).
// Callee: NThingMap::CThingMap::~CThingMap() @ 0x0085D0A0 (Ego_r.pdb / FableWin.pdb ??1CThingMap@NThingMap@@UAE@XZ, public virtual),
//   called non-virtually (qualified); operator delete(void*).
// wfn2 WN2C (2026-12-01): the destructor callee moved off the stand-in ?Dtor@CThingMap@@QAEXXZ onto engine/NThingMap_CThingMap.h
//   (FABLE_RETAIL_MAP_VALIDATE, as the landed 0x00750E30) and its PDB destructor.
#define FABLE_RETAIL_MAP_VALIDATE
#include "engine/NThingMap_CThingMap.h"
struct CThingMap { void* ScalarDeletingDestructor(unsigned flags); };
void __cdecl operator delete(void* p);
void* CThingMap::ScalarDeletingDestructor(unsigned flags) {
    NThingMap::CThingMap* map = reinterpret_cast<NThingMap::CThingMap*>(this);
    map->NThingMap::CThingMap::~CThingMap();
    if (flags & 1) ::operator delete(this);
    return this;
}
