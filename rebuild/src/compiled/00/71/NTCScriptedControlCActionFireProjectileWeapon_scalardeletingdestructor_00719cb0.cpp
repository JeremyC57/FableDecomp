// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Leaf: ?CActionFireProjectileWeapon_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z
// B_SH_SORT_SKELMORPH (2026-12-22): the member is std::_List_base<CCountedPointer<CCreatureActionBase> >, so the call binds 0x0066A1C0 by its name. Bytes unchanged.
#pragma optimize("t", on)
#include "engine/CCountedPointer.h"
// CScriptThing: the retail model from engine/CScriptThing.h (: CBaseClass, vtable 0x01238C8C, 79 slots, 0xc).
#define FABLE_RETAIL_NSCRIPT
#include "engine/CScriptThing.h"
class CCreatureActionBase;
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_BASE_OUTOFLINE
#include "stlport/fable_containers.h"
typedef std::_List_base<CCountedPointer<CCreatureActionBase>, std::allocator<CCountedPointer<CCreatureActionBase> > > CActionListBase;   // ~_List_base 0x0066A1C0
extern void __fastcall CActionFireProjectileWeapon_Destruct(void* action);
void* __fastcall CActionFireProjectileWeapon_CompositeScalarDeletingDestructor(void* action, int, unsigned int flags)
{
    ((CActionListBase*)(static_cast<unsigned char*>(action) + 24))->~CActionListBase();
    ((CScriptThing*)(static_cast<unsigned char*>(action) + 12))->CScriptThing::~CScriptThing();
    CActionFireProjectileWeapon_Destruct(action);
    if (flags & 1)
        operator delete(action);
    return action;
}