// public: bool __thiscall CThingSearchTools::GetPBestLeafThing<class std::binder2nd<class std::const_mem_fun1_ref_t<bool, class CThing, enum ETCInterfaceType>>, class CThingCompare_Nearest, class CThing
// Leaf: ??$GetPBestLeafThing@V?$binder2nd@V?$const_mem_fun1_ref_t@_NVCThing@@W4ETCInterfaceType@@@std@@@std@@VCThingCompare_Nearest@@$$CBVCThingVillage@@@CThingSearchTools@@QBE_NABV?$binder2nd@V?$const_mem_fun1_ref_t@_NVCThing@@W4ETCInterfaceType@@@std@@@std@@ABVCThingCompare_Nearest@@PAPBVCThingVillage@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0048CBD0; RELOCATION_MATCH, and the COMDAT is identical (bytes, relocation names) to the caller's copy.
// Name (PDB, pdb): the retail caller 0x004886F0 (CPlayer::GetPNearestTCVillage) binds this address under this spelling (census) and the
//   tracker's PDB name set spells it so.
//   Was the stand-in spelling ??$GetPBestLeafThing@V?$binder2nd@V?$const_mem_fun1_ref_t@_NVCThing@@J@std@@@std@@VCThingCompare_Nearest@@$$CB....
// Model: the caller 0x004886F0's own declarations (its directives, forward declarations and type definitions, no function bodies) and one
//   explicit instantiation of the member (FZ2 template-instance generator, LF22 kit tool; generated at 6a7ea7844d).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_SCANINCLUSION_ISALIVE
#define FABLE_RETAIL_CTHINGVILLAGE_STATGETTYPE
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGPLAYERCREATURE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_PLAYER_NEARESTVILLAGE
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CTHINGSEARCHTOOLS
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_BESTLEAF
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCVILLAGE
#define FABLE_RETAIL_CTCVILLAGE_TCI
#define FABLE_RETAIL_IS_THING_ALIVE
#include "engine/CThing.h"
#include "engine/CPlayer.h"
#include "engine/CThingPlayerCreature.h"
#include "engine/CThingVillage.h"
#include "engine/CTCVillage.h"
#include "engine/CThingCompare_Nearest.h"
#include "engine/CThingSearchTools.h"
#include "engine/ThingAlive.h"
#include "stlport/member_binders.h"
template bool CThingSearchTools::GetPBestLeafThing<std::binder2nd<std::const_mem_fun1_ref_t<bool, CThing, ETCInterfaceType> >, CThingCompare_Nearest, CThingVillage const>(std::binder2nd<std::const_mem_fun1_ref_t<bool, CThing, ETCInterfaceType> > const &, CThingCompare_Nearest const &, CThingVillage const **) const;
