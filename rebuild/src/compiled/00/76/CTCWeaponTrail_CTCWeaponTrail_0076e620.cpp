// CTCWeaponTrail::CTCWeaponTrail(CThing& thing) -- no trails, an empty primitive handle, empty lists, not active
// Leaf: ??0CTCWeaponTrail@@AAE@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0076E620, 126 bytes.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Callees: CTCBase::CTCBase 0x00686800, CBaseClass::CBaseClass 0x0099A2D0, malloc 0x00BFEA0E.
// Class tables: 0x0126A5B4, 0x0122F598.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_DTOR
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_STLP_LIST_BASE_DTOR_DECL_ONLY
#define FABLE_RETAIL_STLP_LIST_DTOR_DECL_ONLY
#define FABLE_RETAIL_CTCWEAPONTRAIL_UPDATE
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/C3DVector.h"
#include "engine/CTCWeaponTrail.h"

CTCWeaponTrail::CTCWeaponTrail(CThing& thing)
    : CTCBase(thing), NoTrails(-1), WeaponTrailActive(false)
{
}
