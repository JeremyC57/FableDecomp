// CThingHolySite::Alloc() -- the class-registry factory for CThingHolySite: allocate and construct a holy site (thing type 7): the physical/game-object base chain and a null def pointer; null when the thing manager refuses the allocation
// Leaf: ?Alloc@CThingHolySite@@SIPAVCClass@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0052AC90, 79 bytes, `ret` (Ego_r.pdb `?Alloc@CThingHolySite@@SIPAVCClass@@XZ`: static __fastcall,
//   no arguments, returns CClass*).
// Callees: CThing::operator new(unsigned int, bool) 0x004C7380 (landed; size 0xd8, flag false), CThingPhysical::
//   CThingPhysical(long type) 0x005296B0 (type 7), CBaseIntelligentPointer::CBaseIntelligentPointer 0x00A01B10.
// Vtables: CThingGameObject 0x01244F7C, CIntelligentPointer<CThing> 0x01238C6C, CThingHolySite 0x012452DC (rtti-vtables.tsv).
// Callers: a call at 0x0083BBFB (the CThingHolySite TU) and the class-registry reference at 0x00522E99 (CThingManager TU).
// Layout: Ego_r.pdb CThingHolySite (0xf0) has Def (CDefPointer<const CThingHolySiteDef>) +0xe8, PlayerStart +0xec;
//   retail is 0x18 bytes narrower: +0xd0 / +0xd4, 0xd8 bytes, as in engine/CThingHolySite.h, whose overrides give the
//   class table its 71 slots.
// Shape: `new (false) T` through CThing's protected static __fastcall operator new(size, bool); the CDefPointer member's
//   inline default ctor stores the zero after the derived vtable.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCLASS_CTOR
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#define FABLE_RETAIL_CTHING_ORIGINAL_SAVE
#define FABLE_RETAIL_CTHING_DTOR
#define FABLE_RETAIL_CTHING_CLASSTYPE_CTOR
#define FABLE_RETAIL_CTHING_OPERATORNEW
#define FABLE_RETAIL_CTHING_OPERATORDELETE
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGPHYSICAL_OVERRIDES
#define FABLE_RETAIL_CTHINGPHYSICAL_HEALTHOVERTIMEHELPER
#define FABLE_RETAIL_CTHINGPHYSICAL_HEALTHOVERTIMEEFFECTS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGGAMEOBJECT_OVERRIDES
#define FABLE_RETAIL_CTHINGPHYSICAL_CTOR
#define FABLE_RETAIL_CTHINGGAMEOBJECT_CTOR
#define FABLE_RETAIL_CTHINGGAMEOBJECT_LEVELSCRIPT
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CTHING_MOREACCESS
#define FABLE_RETAIL_CDEFPOINTER_RELEASE_SELFDELETING_POINTEE
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_RELEASE_DELETES
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCE
#define FABLE_RETAIL_CTHINGBASEDEF
#define FABLE_RETAIL_CTHINGHOLYSITE_DEFINITION
#define FABLE_RETAIL_CTHINGHOLYSITE_VSLOTS
#define FABLE_RETAIL_CTHINGHOLYSITE_ONCREATE
#define FABLE_RETAIL_CTHINGHOLYSITE_WORLDUPDATE
#define FABLE_RETAIL_CTHINGHOLYSITE_DRAWISDRAWABLE
#define FABLE_RETAIL_CTHINGHOLYSITE_OVERRIDES
#define FABLE_RETAIL_CTHINGHOLYSITE_CTOR
#include "fable_string.h"
#include "engine/CThingHolySite.h"

CClass* __fastcall CThingHolySite::Alloc()
{
    return new (false) CThingHolySite;
}
