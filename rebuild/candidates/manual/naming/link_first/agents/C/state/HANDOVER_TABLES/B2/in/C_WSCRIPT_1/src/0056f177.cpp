// CTCInventoryExperience::GetExperienceStatPic(EHeroTrainableStatType stat) -- creates the ring picture component for a trainable stat
// Leaf: ?GetExperienceStatPic@CTCInventoryExperience@@QAEPAVCComponent@NUISystem@@W4EHeroTrainableStatType@@@Z
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8). Also: the local CCountedPointer members m_pObject->Data, m_pCount->Info are the header CCountedPointer's (same offsets).
// Retail 0x0056F177, 248 bytes, ret 4 (`this` unused). The picture name is a default CCharString local
// (0x0099E4B0) reassigned by an if-chain (operator=(const char*) 0x0099EFE0) for the stat ids 0..5 and 9
// (PHYSIQUE, HEALTH, TOUGHNESS, SPEED, ACCURACY, GUILE, MAGIC_POWER). The front-end manager
// (CManager::GetInstance 0x0041E5F2, __fastcall) creates a "UI_RING_PIC" component
// (CManager::CreateComponent(const CCharString&, bool) 0x0041DB1D): the literal converts IMPLICITLY to the
// const CCharString& (CCharString(const char*, long) 0x0099EBF0), so VC7.1 builds the temporary in the dead
// `stat` argument slot and re-addresses it with `lea`, destroying it (0x0099EAE0) right after the call. The
// manager's graphics bank counted pointer (+0x10, see the landed CManager::SetGraphicsBank 0x00419134) is copied
// into a local (out-of-line copy ctor 0x0041BA30, dtor 0x00419108); the bank's CBankFile::FindIndexBySymbol
// 0x009CCDC0 (manifest "CQuestManager::OnQuestStartScreenDisplayed" is propagated) gives the graphic index
// handed to component virtual slot 145 (+0x244, CSprite::SetGraphicIndex).
// Frame-pointer size TU: `optimize("s", on)`.
#pragma optimize("s", on)
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_EHEROTRAINABLESTATTYPE
#define FABLE_RETAIL_CTCINVENTORYEXPERIENCE
#define FABLE_RETAIL_CMANAGER
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA_DECL_ONLY
#define FABLE_RETAIL_CBANKFILE_FINDINDEX
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#include "engine/NUISystem_CManager.h"
#include "engine/CGraphicDataBank.h"
#include "engine/NUISystem_CSprite.h"
#include "engine/EHeroTrainableStatType.h"

class CTCInventoryExperience { public:    // local: engine/CTCInventoryExperience.h does not declare this member
    NUISystem::CComponent* GetExperienceStatPic(EHeroTrainableStatType stat);
};

NUISystem::CComponent* CTCInventoryExperience::GetExperienceStatPic(EHeroTrainableStatType stat)
{
    CCharString picName;
    if (stat == HERO_STAT_STRENGTH_PHYSIQUE) picName = "UI_RING_PIC_PHYSIQUE";
    if (stat == HERO_STAT_STRENGTH_HEALTH) picName = "UI_RING_PIC_HEALTH";
    if (stat == HERO_STAT_STRENGTH_TOUGHNESS) picName = "UI_RING_PIC_TOUGHNESS";
    if (stat == HERO_STAT_SKILL_SPEED) picName = "UI_RING_PIC_SPEED";
    if (stat == HERO_STAT_SKILL_ACCURACY) picName = "UI_RING_PIC_ACCURACY";
    if (stat == HERO_STAT_SKILL_STEALTH) picName = "UI_RING_PIC_GUILE";
    if (stat == HERO_STAT_WILL_MAGIC_POWER) picName = "UI_RING_PIC_MAGIC_POWER";
    NUISystem::CManager* manager = NUISystem::CManager::GetInstance();
    NUISystem::CComponent* pic = manager->CreateComponent("UI_RING_PIC", false);
    CCountedPointer<CGraphicDataBank> bank = manager->GetGraphicsBank();
    static_cast<NUISystem::CSprite*>(pic)->SetGraphicIndex(bank->FindIndexBySymbol(picName));
    return pic;
}
