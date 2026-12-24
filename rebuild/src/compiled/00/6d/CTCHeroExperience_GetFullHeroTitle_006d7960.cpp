// Leaf: ?GetFullHeroTitle@CTCHeroExperience@@QBE?AVCWideString@@XZ
// SW2 sweep (advisor/006d7960/probe/t1.cpp), on the chunk-301 lane source.
// CTCHeroExperience::GetFullHeroTitle() const -- hero title text, plus " - " and the best earned title from the experience def's list
// Callees (NF14): CTCBase::GetDefinitionManager() const 0x006869D0, CDefinitionManager::GetPDefFromGlobalIndex(long) const 0x009AD9E0,
//   CDefClassBase::GetSubDef<CHeroTitleDef> const 0x005B1E5A (its StatGetTypeName literal is "CHeroTitleDef"; was CTitleDef).
// Shared headers (ED2 2026-12-23): GetSubDef<T> is the shared body of engine/CDefClassBase_GetSubDef.h, called out of line. Component 4 is TCI_HERO_STATS and
//   +0x70 its RenownLevel; the tests read CHeroTitleDef IsAutomatic, RequiredRenownLevel and the three Required..ExpLevel, the list is
//   CHeroExperienceDef::HeroLevelTitles +0x34 (Ego_r.pdb members).
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_DTOR_DIRECT_CLEAR
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_CHEROTITLEDEF_SIZE_BODY
#define FABLE_RETAIL_CHEROTITLEDEF_TYPENAME
#define FABLE_RETAIL_CHEROTITLEDEF
#define FABLE_RETAIL_CHEROTITLEDEF_MEMBERS
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_NOINLINE
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCE
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_TEXTBANK
#define FABLE_RETAIL_CTCHEROSTATS
#define FABLE_RETAIL_CTCHERO_TITLEGUITEXT
#define FABLE_RETAIL_CHEROEXPERIENCEDEF_LEVELTITLES
#define FABLE_RETAIL_CTCHEROSTATS_SERIALISE
#define FABLE_RETAIL_CTCHEROSTATS_FOLLOWER_LIMIT
#define FABLE_RETAIL_CTCHEROEXPERIENCE
#define FABLE_RETAIL_CTCHEROEXPERIENCE_TOTALSTAT
#define FABLE_RETAIL_CTCHEROEXPERIENCE_GETFULLHEROTITLE
#include "stlport/fable_containers.h"
#include "engine/CThing.h"
#include "engine/CThingBaseDef.h"
#include "engine/CHeroTitleDef.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CMainGameComponent.h"
#include "engine/NGameText_CDataBank.h"
#include "engine/CTCHero.h"
#include "engine/CTCHeroStats.h"
#include "engine/CHeroExperienceDef.h"
#include "engine/CTCHeroExperience.h"
#include "engine/CDefClassBase_GetSubDef.h"

CWideString CTCHeroExperience::GetFullHeroTitle() const
{
    const CTCHero* hero;
    ParentThing->PeekTC(TCI_HERO, &hero);
    CWideString title = hero->GetTitleGuiText();
    const CTCHeroStats* hero_stats;
    ParentThing->PeekTC(TCI_HERO_STATS, &hero_stats);
    for (long i = PDef->HeroLevelTitles.size() - 1; i >= 0; --i) {
        CDefPointer<const CDefClassBase> def = GetDefinitionManager().GetPDefFromGlobalIndex(PDef->HeroLevelTitles[i]);
        CDefPointer<const CHeroTitleDef> title_def;
        def->GetSubDef(&title_def);
        if (!title_def.IsNull() && title_def->IsAutomatic && hero_stats->GetRenownLevel() >= title_def->RequiredRenownLevel
            && GetTotalStatLevel(HERO_STAT_STRENGTH) >= title_def->RequiredStrengthExpLevel
            && GetTotalStatLevel(HERO_STAT_SKILL) >= title_def->RequiredSkillExpLevel
            && GetTotalStatLevel(HERO_STAT_WILL) >= title_def->RequiredWillExpLevel) {
            CIVCountedPointer<const NGameText::CTextEntry> text = CMainGameComponent::Get()->GetTextBank().GetPTextEntry(title_def->HeroTitleGuiTag, true);
            if (!text.IsNull()) {
                if (title != (const unsigned short*)L"")
                    title += (const unsigned short*)L" - ";
                title += text->GetText();
                break;
            }
        }
    }
    return title;
}
