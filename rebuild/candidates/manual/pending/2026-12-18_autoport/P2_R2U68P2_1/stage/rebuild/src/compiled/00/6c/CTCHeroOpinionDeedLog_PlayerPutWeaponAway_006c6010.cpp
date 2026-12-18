// Leaf: ?ClearDeed@CDeedOwner_006c6010@@QAEXXZ
// CDeedOwner_006c6010::ClearDeed() -- when the deed index at +0x28 is set (not -1): remove it from the witness search, destroy it, remove its crime from the village, then reset the index to -1
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006C6010, length 48 bytes.
// Callees: three members on `this` taking the index (@ 0x006C5920 with ecx passed straight through, @ 0x006C59E0, @ 0x006C5F80; the manifest labels
// "RemoveDeedStillSearchingForWitnesses" / "AIState_DestroyWithPointerCleanup" / "RemoveCrimeFromVillage" are propagated). Shape: the index is re-read from the
// member for each call; the reset is an immediate -1. The chunk label is propagated (the 0x006Cxxxx module is game code); the class is named by address.
#define FABLE_RETAIL_CTCHEROOPINIONDEEDLOG_HPORT_006C5F80
#define FABLE_RETAIL_CTCHEROOPINIONDEEDLOG_HPORT_006C59E0
#define FABLE_RETAIL_STLP_TREE_ERASE_BODY
#define FABLE_RETAIL_STLP_POST_DEED_RANGE_OUTLINE
#define FABLE_RETAIL_STLP_RB_GLOBAL_INCREMENT_SIZE_BODY_PASS27
#define FABLE_RETAIL_STLP_TREE_POSTINC
#define FABLE_RETAIL_STLP_TREE_ERASE_KEY_DISTANCE
#define FABLE_RETAIL_STLP_DISTANCE_INPUT_NOINLINE
#define FABLE_RETAIL_STLP_MAP_ORIGINAL_INSERT_BODY
#define FABLE_RETAIL_STLP_RB_GLOBAL_DECREMENT_SIZE_BODY
#define FABLE_RETAIL_STLP_LIST_PUSHBACK_DECL_PASS26
#define FABLE_RETAIL_CTHING_HASTC_FORCEINLINE
#define FABLE_RETAIL_STLP_TREE_ERASE_KEY
#define FABLE_RETAIL_STLP_TREE_ERASE
#define FABLE_RETAIL_CTCHERO_TITLE
#define FABLE_RETAIL_CTCVILLAGE_TCI
#define FABLE_RETAIL_POST_DEED_PASS29
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_CTCHEROOPINIONDEEDLOG
#define FABLE_RETAIL_CTCHEROOPINIONDEEDLOG_CTOR_PASS27
#define FABLE_RETAIL_CTCHEROOPINIONDEEDLOG_DEEDS
#define FABLE_RETAIL_CTCHEROOPINIONDEEDLOG_COMPLETE
#define FABLE_RETAIL_CTCVILLAGE
#define FABLE_RETAIL_CTCVILLAGE_LIMBO
#define FABLE_RETAIL_CTCHERO
#define FABLE_RETAIL_CTCHERO_TUTORIAL
#define FABLE_RETAIL_CPLAYERGUI
#define FABLE_RETAIL_CSUBTITLERENDERER_INCUTSCENE
#define FABLE_RETAIL_CWORLDMAP
#define FABLE_RETAIL_CREGION
#define FABLE_RETAIL_CREGION_PREGIONDEF
#define FABLE_RETAIL_CENEMYDEF
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_NOINLINE
#include "fable_string.h"
#include "stlport/fable_map.h"
#include "engine/CThingAICreature.h"
#include "engine/CThingBaseDef.h"
#include "engine/ThingAlive.h"
#include "engine/COpinionDeed.h"
#include "engine/CTCHeroOpinionDeedLog.h"
#include "engine/CEnemyDef.h"
#include "engine/CDefClassBase_GetSubDef.h"
#include "engine/COpinionDeedEffectsDef.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CWorldMap.h"
#include "engine/CRegionDef.h"
#include "engine/CRegion.h"
#include "engine/CTCHero.h"
#include "engine/CTCVillage.h"
#include "engine/CPlayerGui.h"
#include "engine/NGlobalConsole.h"
#include "engine/CWorld.h"
struct CDeedOwner_006c6010 {
    unsigned char _pad[0x28];
    long          m_deedIndex;                     // +0x28 (-1 = none)
    void RemoveDeedStillSearchingForWitnesses(long deed);   // 0x006C5920
    void DestroyDeed(long deed);                   // 0x006C59E0
    void RemoveCrimeFromVillage(long deed);        // 0x006C5F80
    void ClearDeed();
};

void CDeedOwner_006c6010::ClearDeed()
{
    if (m_deedIndex != -1) {
        RemoveDeedStillSearchingForWitnesses(m_deedIndex);
        reinterpret_cast<CTCHeroOpinionDeedLog*>(this)->CTCHeroOpinionDeedLog::RemoveDeed(m_deedIndex);
        reinterpret_cast<CTCHeroOpinionDeedLog*>(this)->CTCHeroOpinionDeedLog::RemoveCrimeFromVillage(m_deedIndex);
        m_deedIndex = -1;
    }
}