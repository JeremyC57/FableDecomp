// CHitLocationDef::Copy(const CDefClassBase* other) -- copy every member of another CHitLocationDef: `*this = *(const CHitLocationDef*)other;`
// Leaf: ?Copy@CHitLocationDef@@UAEXPBVCDefClassBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00461AC8, 5 bytes: a thiscall tail call, `jmp` to CHitLocationDef::operator= 0x00461ACD.
// Identity (NF425, 2026-11-25): self ?Copy@CHitLocationDef@@UAEXPBVCDefClassBase@@@Z: RTTI placement + Ego_r/FableWin; target
//   ??4CHitLocationDef@@QAEAAV0@ABV0@@Z: bound at 0x00461ACD (owner Leaf); Ego_r/FableWin name set; its body opens with a call of the
//   ancestor operator= ??4CParentDefClassBase (0x00431ED0): a derived class's assignment.
// Respell (NF425): was the stand-in self _CHitLocationDef_Copy; now the real virtual member, so the RTTI-placed name is defined.
// Header: the class's own header engine/CHitLocationDef.h with the prelude of 00/44/CGameDefinitionManager_InitAndCompile_0044c72b.cpp
//   (the header declares Copy and operator=).
// Size mode: 0x00461AC8 is no multiple of 16, so the file was compiled for size (VC7.1 puts a function compiled for speed on a multiple of 16).
#pragma optimize("s", on)
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFINITIONMANAGER_ADDDEFCLASS
#define FABLE_RETAIL_CDEFINITIONMANAGER_COMPILE
#define FABLE_RETAIL_CDEFINITIONMANAGER_PATHLISTS
#define FABLE_RETAIL_STLP_VECTOR_ASSIGN
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER_DEFPOINTERS
#define FABLE_RETAIL_CTHINGBUILDINGDEF
#define FABLE_RETAIL_CTHINGOBJECTDEF_VALIDATE
#define FABLE_RETAIL_CDEGRADABLEDEF_ORIGINAL_FUNCTORS
#define FABLE_RETAIL_SKYBEAM_ORIGINAL
#define FABLE_RETAIL_CSIMBUILDINGDEF
#define FABLE_RETAIL_CENVIRONMENTDEF_PARENT
#define FABLE_RETAIL_CENVIRONMENTTHEMEDAYSETDEF
#define FABLE_RETAIL_CSPECIALABILITIESFIREBALLSPELLDEF_MEMBERS
#define FABLE_RETAIL_CJACKDRAGONDEF
#define FABLE_RETAIL_CCOMBATABILITYDATA
#define FABLE_RETAIL_CCOMBATABILITYBLOCKINGDATA
#define FABLE_RETAIL_CCOMBATABILITYPROJECTILEATTACKDATA
#define FABLE_RETAIL_CACTIONUSEDEF_ALLOC
#define FABLE_RETAIL_CAPPEARANCEDEF_ALLOC
#define FABLE_RETAIL_CAPPEARANCEMODIFIERDEF_ALLOC
#define FABLE_RETAIL_CARMOURDEF_ALLOC
#define FABLE_RETAIL_CAUGMENTATIONDEF_ALLOC
#define FABLE_RETAIL_CBONUSITEMDEF_ALLOC
#define FABLE_RETAIL_CBRIARROSEDEF_ALLOC
#define FABLE_RETAIL_CCAMERAMANAGERSETDEF_ALLOC
#define FABLE_RETAIL_CCARRYSLOTDEF_ALLOC
#define FABLE_RETAIL_CCOMBATABILITYBLOCKCOUNTERATTACKDEF_ALLOC
#define FABLE_RETAIL_CCOMBATABILITYBLOCKHEAVYWEAPONATTACKDEF_ALLOC
#define FABLE_RETAIL_CCOMBATABILITYBLOCKLIGHTWEAPONATTACKDEF_ALLOC
#define FABLE_RETAIL_CCOMBATABILITYBLOCKPROJECTILEWEAPONATTACKDEF_ALLOC
#define FABLE_RETAIL_CCOMBATABILITYBLOCKUNARMEDATTACKDEF_ALLOC
#define FABLE_RETAIL_CCOMBATABILITYFLOURISHCOUNTERATTACKDEF_ALLOC
#define FABLE_RETAIL_CCOMBATABILITYGETHITCOUNTERATTACKDEF_ALLOC
#define FABLE_RETAIL_CCOMBATABILITYSTRAFEDEF_ALLOC
#define FABLE_RETAIL_CCOMBATABILITYUSEPROJECTILEWEAPONDEF_ALLOC
#define FABLE_RETAIL_CCOMBATTYPEDEF_ALLOC
#define FABLE_RETAIL_CCONTEXTSENSITIVEITEMDEF_ALLOC
#define FABLE_RETAIL_CCREATUREDEF_ALLOC
#define FABLE_RETAIL_CCREATUREGENERATIONFAMILYDEF_ALLOC
#define FABLE_RETAIL_CCREATURESTATSDEF_ALLOC
#define FABLE_RETAIL_CDRAGONACTIONSWOOPDEF_ALLOC
#define FABLE_RETAIL_CENGINEDEF_ALLOC
#define FABLE_RETAIL_CENGINEVIDEOOPTIONSDEF_ALLOC
#define FABLE_RETAIL_CENTITYSOUNDDEF_ALLOC
#define FABLE_RETAIL_CEXPLOSIVETRAILDEF_ALLOC
#define FABLE_RETAIL_CHAIRCARDDEF_ALLOC
#define FABLE_RETAIL_CHEROABILITYDEF_ALLOC
#define FABLE_RETAIL_CHEROCOMBATDEF_ALLOC
#define FABLE_RETAIL_CHEROMARRIAGEDEF_ALLOC
#define FABLE_RETAIL_CHEROSTATSDEF_ALLOC
#define FABLE_RETAIL_CHEROTITLEDEF_ALLOC
#define FABLE_RETAIL_CINVENTORYDEF_ALLOC
#define FABLE_RETAIL_CINVENTORYITEMDEF_ALLOC
#define FABLE_RETAIL_CLIGHTNINGDEF_ALLOC
#define FABLE_RETAIL_CMATERIALDEF_ALLOC
#define FABLE_RETAIL_CMESSAGEEVENTDEF_ALLOC
#define FABLE_RETAIL_CPHYSICSDEF_ALLOC
#define FABLE_RETAIL_CPLAYERGUIDEF_ALLOC
#define FABLE_RETAIL_CPLAYERMOVEMENTDEF_ALLOC
#define FABLE_RETAIL_CREGIONDEF_ALLOC
#define FABLE_RETAIL_CSKYDEF_ALLOC
#define FABLE_RETAIL_CSMASHABLEDEF_ALLOC
#define FABLE_RETAIL_CSNOWTROLLDEF_ALLOC
#define FABLE_RETAIL_CSOUNDDEF_ALLOC
#define FABLE_RETAIL_CSPECIALABILITIESBERSERKDEF_ALLOC
#define FABLE_RETAIL_CSPECIALABILITIESBULLETTIMEDEF_ALLOC
#define FABLE_RETAIL_CSPECIALABILITIESDIVINEWRATHDEF_ALLOC
#define FABLE_RETAIL_CSPECIALABILITIESENFLAMEDEF_ALLOC
#define FABLE_RETAIL_CSPECIALABILITIESFORCEPUSHDEF_ALLOC
#define FABLE_RETAIL_CSPECIALABILITIESMULTISTRIKEDEF_ALLOC
#define FABLE_RETAIL_CSPECIALABILITIESPHYSICALSHIELDDEF_ALLOC
#define FABLE_RETAIL_CSPECIALABILITIESTURNCOATSPELLDEF_ALLOC
#define FABLE_RETAIL_CSPECIALABILITIESUNHOLYPOWERDEF_ALLOC
#define FABLE_RETAIL_CSUMMONERDEF_ALLOC
#define FABLE_RETAIL_CTARGETINGDEF_ALLOC
#define FABLE_RETAIL_CTATTOODEF_ALLOC
#define FABLE_RETAIL_CTHINGBASEDEF_ALLOC
#define FABLE_RETAIL_CTHINGBUILDINGDEF_ALLOC
#define FABLE_RETAIL_CTHINGCREATUREDEF_ALLOC
#define FABLE_RETAIL_CTHINGHOLYSITEDEF_ALLOC
#define FABLE_RETAIL_CTHINGMARKERDEF_ALLOC
#define FABLE_RETAIL_CTHINGMULTIARROWSHOTDEF_ALLOC
#define FABLE_RETAIL_CTHINGPHYSICALSWITCHDEF_ALLOC
#define FABLE_RETAIL_CTHINGSHOTDEF_ALLOC
#define FABLE_RETAIL_CTHINGVILLAGEDEF_ALLOC
#define FABLE_RETAIL_CUIDEF_ALLOC
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CDefClassInit.h"
#include "engine/CAnimationEntry.h"
#include "engine/CPhysicalPrimitiveInit.h"
#include "engine/NProgressDisplay.h"
#include "engine/CActionUseDef.h"
#include "engine/CAppearanceDef.h"
#include "engine/CAppearanceModifierDef.h"
#include "engine/CArmourDef.h"
#include "engine/CAugmentationDef.h"
#include "engine/CBonusItemDef.h"
#include "engine/CBriarRoseDef.h"
#include "engine/CCameraManagerSetDef.h"
#include "engine/CCarrySlotDef.h"
#include "engine/CCombatAbilityBlockCounterAttackDef.h"
#include "engine/CCombatAbilityBlockHeavyWeaponAttackDef.h"
#include "engine/CCombatAbilityBlockLightWeaponAttackDef.h"
#include "engine/CCombatAbilityBlockProjectileWeaponAttackDef.h"
#include "engine/CCombatAbilityBlockUnarmedAttackDef.h"
#include "engine/CCombatAbilityFlourishCounterAttackDef.h"
#include "engine/CCombatAbilityGetHitCounterAttackDef.h"
#include "engine/CCombatAbilityStrafeDef.h"
#include "engine/CCombatAbilityUseProjectileWeaponDef.h"
#include "engine/CCombatDialogueDef.h"
#include "engine/CCombatTypeDef.h"
#include "engine/CContextSensitiveItemDef.h"
#include "engine/CCreatureDef.h"
#include "engine/CCreatureGenerationFamilyDef.h"
#include "engine/CCreatureStatsDef.h"
#include "engine/CDegradableDef.h"
#include "engine/CDragonActionSwoopDef.h"
#include "engine/CEngineDef.h"
#include "engine/CEngineVideoOptionsDef.h"
#include "engine/CEntitySoundDef.h"
#include "engine/CEnvironmentDef.h"
#include "engine/CEnvironmentThemeDaySetDef.h"
#include "engine/CExplosiveTrailDef.h"
#include "engine/CExpressionDef.h"
#include "engine/CGlobalDef.h"
#include "engine/CHairCardDef.h"
#include "engine/CHeroAbilityDef.h"
#include "engine/CHeroCombatDef.h"
#include "engine/CHeroMarriageDef.h"
#include "engine/CHeroStatsDef.h"
#include "engine/CHeroTitleDef.h"
#include "engine/CHitLocationDef.h"

void CHitLocationDef::Copy(const CDefClassBase* other)
{
    *this = *(const CHitLocationDef*)other;
}
