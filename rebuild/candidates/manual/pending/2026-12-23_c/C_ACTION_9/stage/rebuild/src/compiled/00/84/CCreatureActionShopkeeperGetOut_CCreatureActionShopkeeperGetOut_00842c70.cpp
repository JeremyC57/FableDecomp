// CCreatureAction_ShopkeeperGetOut::CCreatureAction_ShopkeeperGetOut(CThingCreatureBase*, CTCShop*, const C3DVector&, const CRightHandedSet&, long) -- base CCreatureActionBase(owner, -1.0, 1.0, the owner's GET_OUT animation, zeroed CSoundPair, 0, 0), then TCShop, Goods, Pos and RHSet
// Leaf: ??0CCreatureAction_ShopkeeperGetOut@@QAE@AAVCThingCreatureBase@@PAVCTCShop@@ABVC3DVector@@ABVCRightHandedSet@@J@Z
// Name fix (NF34, 2026-11-16): Ego_r.pdb + FableWin.pdb take the owner by reference (??0..@@QAE@AAVCThingCreatureBase@@PAVCTCShop@@..@Z); callee declarations unchanged.
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00842C70, length 206 bytes (+ int3 padding), `ret 14h`. Vtable 0x01273FCC.
// Callees: CCharString::CCharString(const char*, long) @ 0x0099EBF0, the animation lookup by name @ 0x006924B0
// (`__fastcall`: ecx owner, edx the name), CCreatureActionBase::CCreatureActionBase(CThingCreatureBase*, float, float,
// const CAnimationEntry&, const CSoundPair&, long, long) @ 0x00693B30, CCharString::~CCharString @ 0x0099EAE0.
// Shape: as CCreatureAction_SendMessage (0x00982210): the literal converts implicitly to a CCharString temporary built
// first; the init-list members after the vtable store in declaration order, the vector and the right-handed set copied
// dword by dword through their memberwise copy constructors.
// Layout: Ego_r.pdb TCShop +0xb4, Goods +0xb8, Pos +0xbc, RHSet +0xc8 (0x18 bytes); retail CCreatureActionBase is 0xa8,
// so they sit 12 bytes lower (+0xa8 / +0xac / +0xb0 / +0xbc).
// Class (account C, 2026-12-25): the shared headers in place of the local copies; the class table has retail's whole list.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_CCREATUREACTIONBASE_ANIMCTOR
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThing.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCreatureAction_ShopkeeperGetOut.h"
CCreatureAction_ShopkeeperGetOut::CCreatureAction_ShopkeeperGetOut(CThingCreatureBase& owner, CTCShop* shop, const C3DVector& pos, const CRightHandedSet& rhSet, long goods)
    : CCreatureActionBase(owner, -1.0f, 1.0f, GetRandomAnimFromName(owner, "GET_OUT"), CSoundPair(), 0, 0)
    , TCShop(shop)
    , Goods(goods)
    , Pos(pos)
    , RHSet(rhSet)
{
}
