// CHeroLogBook::AddEntry(CWideString const &,CWideString const &,CWideString const &,CHeroLogBook::CHeroLogBookEntry::ECategory,bool) -- add a unique hero-log entry and notify sound/map interfaces.
// Leaf: ?AddEntry@CHeroLogBook@@QAEXABVCWideString@@00W4ECategory@CHeroLogBookEntry@1@_N@Z
// Flags: /O2 /Oy /W3 /Gr
#define FABLE_RETAIL_STLP_TREE_INSERT_UNIQUE_HINT_BODY
#define FABLE_RETAIL_STLP_MAP_ORIGINAL_INSERT_BODY
#define FABLE_RETAIL_STLP_RB_GLOBAL_INCREMENT_SIZE_BODY_PASS27
#define FABLE_RETAIL_STLP_RB_GLOBAL_DECREMENT_SIZE_BODY
#define FABLE_RETAIL_STLP_TREE_DEC_OUTOFLINE
#define FABLE_RETAIL_STLP_MAP
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY   // __uninitialized_copy 0x0047B710, __fastcall
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N   // __uninitialized_fill_n likewise, so that the copy of _M_insert_overflow is 0x0047C140's
#define FABLE_RETAIL_STLP_VECTOR_COPY_OUTOFLINE   // copy 0x0047BB90 stays a call, body visible
#define FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE_FASTCALL
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CPLAYERMANAGER
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
// Pick-any (NF361): CDefinitionManager::GetDef<T>(long, CDefPointer<const T>*) takes the engine/CDefinitionManager.h body
//   (GETDEF_GLOBAL_BODY with the retail re-reading SetDynamicCast) in place of the former same-TU template, and the NF349 size-body
//   opt-in gives the out-of-line GetDef<NUISystem::CUIMiscThingsDef> copy owner 0x0042B312's optimize("y", off) / ("s", on) body
//   (Fidelity: scaffolding, not retail).
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_GLOBAL_BODY
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_CUIMISCTHINGSDEF_SIZE_BODY
#include "engine/CHeroLogBook.h"
#include "fable_game.h"
#include "engine/CPlayerManager.h"
#include "engine/CPlayer.h"
#include "engine/CThingPlayerCreature.h"
#include "engine/CTCSoundPlayer.h"
#include "engine/CTCInventoryMap.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/NUISystem_CUIMiscThingsDef.h"

#pragma auto_inline(off)
// Original UnassignString body is inlined by native99b510; NoStrings decrements at99b54c.
CWideString::~CWideString(){UnassignString();--NoStrings;}
// (NF361) CDefinitionManager::GetDef<T>(long, CDefPointer<const T>*): engine/CDefinitionManager.h GETDEF_GLOBAL_BODY (see the defines above).
template<class C,class I> int __cdecl std::__char_traits_base<C,I>::compare(const C* first,const C* second,size_t count) {
    for(size_t i=0;i<count;++i)if(first[i]!=second[i])return first[i]<second[i]?-1:1;
    return 0;
}
#pragma auto_inline(on)


void CHeroLogBook::AddEntry(const CWideString& name_tag,const CWideString& abbreviated_name,const CWideString& text_tag,CHeroLogBookEntry::ECategory log_category,bool add_to_map)
{
    typedef std::vector<CHeroLogBookEntry> EntryVector;
    typedef std::map<CHeroLogBookEntry::ECategory,EntryVector> EntryMap;
    for(EntryMap::iterator category=LogEntries.begin();category!=LogEntries.end();++category)
        for(EntryVector::iterator entry=category->second.begin();entry!=category->second.end();++entry)
            if(entry->GetName()==name_tag)return;
    CThingPlayerCreature* creature=CMainGameComponent::Get()->GetPlayerManager().GetMainPlayer().GetPControlledCreature();
    if(creature && !creature->IsDead() && creature->HasTC(TCI_SOUND_PLAYER)) {
        CTCSoundPlayer& sound_player=static_cast<CTCSoundPlayer&>(creature->GetTC(TCI_SOUND_PLAYER));
        sound_player.PlayAttachedCriteria("LOG_ENTRY",false,true,false,-1);
    }
    if(add_to_map && creature->HasTC(TCI_INVENTORY_MAP)) {
        CTCInventoryMap* inventory_map=static_cast<CTCInventoryMap*>(&creature->GetTC(TCI_INVENTORY_MAP));
        if(inventory_map)inventory_map->AddLogBookSaveInfo(name_tag,abbreviated_name,text_tag,log_category);
    }
    CDefPointer<const NUISystem::CUIMiscThingsDef> misc_def;
    long index=CGameDefinitionManager::Get().GetGlobalIndexFromClassIndex("UI_MISC_THINGS_DEF",1);
    CGameDefinitionManager::Get().CDefinitionManager::GetDef(index,&misc_def);
    CHeroLogBookEntry::ECategory category_from_tag=log_category==CHeroLogBookEntry::CATEGORY_TUTORIAL?CHeroLogBookEntry::CATEGORY_BASICS:log_category;
    if(text_tag.Contains(misc_def->LogBookBasicsCategoryString))category_from_tag=CHeroLogBookEntry::CATEGORY_BASICS;
    if(text_tag.Contains(misc_def->LogBookObjectsCategoryString))category_from_tag=CHeroLogBookEntry::CATEGORY_OBJECTS;
    if(text_tag.Contains(misc_def->LogBookTownsCategoryString))category_from_tag=CHeroLogBookEntry::CATEGORY_TOWNS;
    if(text_tag.Contains(misc_def->LogBookHeroCategoryString))category_from_tag=CHeroLogBookEntry::CATEGORY_HERO;
    if(text_tag.Contains(misc_def->LogBookCombatCategoryString))category_from_tag=CHeroLogBookEntry::CATEGORY_COMBAT;
    if(text_tag.Contains(misc_def->LogBookQuestCategoryString))category_from_tag=CHeroLogBookEntry::CATEGORY_QUEST;
    if(text_tag.Contains(misc_def->LogBookStoryCategoryString))category_from_tag=CHeroLogBookEntry::CATEGORY_STORY;
    CHeroLogBookEntry new_entry(name_tag,abbreviated_name,text_tag);
    EntryMap::iterator existing=LogEntries.find(category_from_tag);
    if(existing!=LogEntries.end())existing->second.push_back(new_entry);
    else {
        EntryVector new_vector;
        EntryMap::value_type new_value(category_from_tag,new_vector);
        LogEntries.insert(new_value);
        LogEntries[category_from_tag].push_back(new_entry);
    }
}
