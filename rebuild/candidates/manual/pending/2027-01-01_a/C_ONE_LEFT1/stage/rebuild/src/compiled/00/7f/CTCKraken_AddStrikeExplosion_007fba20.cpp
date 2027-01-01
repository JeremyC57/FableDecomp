// CTCKraken::AddStrikeExplosion(CThing* explosion) -- remembers a tentacle-strike explosion in the explosion list and tells its driver to leave the kraken and every living tentacle unharmed
// Leaf: ?AddStrikeExplosion@CTCKraken@@QAEXPAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007FBA20, length 224 bytes (`ret 4`, + int3 padding); speed TU (no frame pointer).
// Callees: CBaseIntelligentPointer::CBaseIntelligentPointer @ 0x00A01B10, SetPItem @ 0x00A01B90, GetPItem @ 0x00A01B50 and
// ~CBaseIntelligentPointer @ 0x00A01C10 (CIntelligentPointer<CThing> vtable 0x01238C6C), malloc @ 0x00BFEA0E (the STLport list node),
// CTCDExplosion::SetThingAsImmune(CThing&) @ 0x0080CBF0.
// Classes: engine/CTCKraken.h, CThing.h, CTCDExplosion.h, CIntelligentPointer.h and std::list of the shared headers.
// Layout: retail CTCKraken ParentThing +0x04, ExplosionList +0x30 and Tentacles +0x44 (PDB +0x30/+0x4C: 4-byte list heads; node
// {next, prev, CIntelligentPointer}, 16 bytes). CThing: components bitset +0x20, PTCDriver +0x5C (PDB +0x6C), Dead = +0x91 bit 0.
// Shape: the explosion is wrapped in a local intelligent pointer (base ctor, vtable, SetPItem) that push_back copies into the
// malloc'd node (the placement-new null test, GetPItem on the source) and links before the header; the driver
// comes from the landed GetTCDriver out-pointer template (0x00750DD0 shape: interface 0x41 -> the cached driver, the bitset
// test folds to `test [thing+28h],2`) and is not tested: the uninitialised out word shares the dead `explosion` argument slot, so
// the absent arm reads `[esp+1Ch]` and `this` stays in ebp (a plain value-returning getter caches the argument in ebp instead);
// the tentacle walk re-reads the header every pass and skips empty or dead pointers (two GetPItem calls per live tentacle).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHING_TCDRIVER
#define FABLE_RETAIL_CTHING_GETTCDRIVER
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY_ORIGINAL_CHAIN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CRIGHTHANDEDSET
#define FABLE_RETAIL_CINTELLIGENTPOINTER_DEREFERENCE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CSPECIALEFFECTSDEF_TYPENAME
#define FABLE_RETAIL_CSPECIALEFFECTSDEF_GETEFFECT_BODY
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_NOINLINE
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_DUMMYOBJECT
#define FABLE_RETAIL_CTCSHOTDEFINITIONBASE_COLLISION
#define FABLE_RETAIL_CTCDEXPLOSION_CREATE_START_END
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CAIGAMECAMERABASE
#define FABLE_RETAIL_CGAMECAMERAMANAGER_FULL
#define FABLE_RETAIL_CGAMECAMERAMANAGER_CONST_ACCESSORS
#define FABLE_RETAIL_CCAMERA_CTORS
#define FABLE_RETAIL_NCAMERAMODES_CTOOLS_CTOR
#define FABLE_RETAIL_CTCDPARTICLEEMITTER_CREATE
#define FABLE_RETAIL_NCAMERAMODES_CTOOLS_PASS22_LOS
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/C3DVector.h"
#include "engine/CRightHandedSet.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CDefPointer.h"
#include "engine/CThing.h"
#include "engine/CTCBase.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CThingCreatureBase.h"
#include "engine/NGraphicAppearance_CTCGraphicAppearance.h"
#include "engine/CDefinitionManager.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CDefClassBase.h"
#include "engine/CThingBaseDef.h"
#include "engine/CSpecialEffectsDef.h"
#include "engine/CDefClassBase_GetSubDef.h"
#include "engine/CTCDriverBase.h"
#include "engine/CTCDExplosion.h"
#include "engine/CTCDParticleEmitter.h"
#include "engine/CWorld.h"
#include "engine/CAIGameCameraBase.h"
#include "engine/CGameCameraManager.h"
#include "engine/NCameraModes_CTools.h"
#include "engine/ThingAlive.h"
#include "engine/CKrakenDef.h"
#include "engine/CTCKraken.h"
void CTCKraken::AddStrikeExplosion(CThing* explosion)
{
    ExplosionList.push_back(CIntelligentPointer<CThing>(explosion));
    CTCDExplosion* ptcd_explosion;
    explosion->GetTCDriver(&ptcd_explosion);
    ptcd_explosion->SetThingAsImmune(*ParentThing);
    for (std::list<CIntelligentPointer<CThing> >::iterator it = Tentacles.begin(); it != Tentacles.end(); ++it) {
        if ((*it).Get() && !(*it)->IsDead())
            ptcd_explosion->SetThingAsImmune(*(*it).Get());
    }
}
