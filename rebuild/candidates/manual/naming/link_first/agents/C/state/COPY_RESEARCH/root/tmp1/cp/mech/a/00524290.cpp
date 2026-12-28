// CThingManager::SaveGameState(CPersistContext& context) -- save the runtime entity persistence and the NPC name map (binary or script).
// Leaf: ?SaveGameState@CThingManager@@QAEXAAVCPersistContext@@@Z
// Retail: 0x00524290, 1553 bytes, thiscall `ret 4`. FableWin 0x01D37E80 (structure, assert, statement order).
// Flags: /d2inlT105
// Inline-budget: /d2inlT105 -- retail expands both one-argument CPersistContext::Transfer<long> / Transfer<unsigned __int64> (the release
//   persist macro form: CheckCRC with the pooled empty key 0x0122D70E, 0x005243A6 / 0x005243DE); VC7.1 calls both out of line at the default
//   threshold, expands only Transfer<long> at T98..T104 (1505 bytes), and T105 is the smallest threshold that expands both (T105..T200 same bytes).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CCLASSFACTORY
#define FABLE_RETAIL_CPERSISTCONTEXT
#define FABLE_RETAIL_CPERSISTCONTEXT_ISBINARY
#define FABLE_RETAIL_CPERSISTCONTEXT_WRITESECTIONS
#define FABLE_RETAIL_ENTITY_LOAD_BINARY_PASS30
#define FABLE_RETAIL_STLP_VECTOR_ASSIGN
#define FABLE_RETAIL_STLP_RB_INCREMENT_SIZE_OWNER_PASS27
#define FABLE_RETAIL_CENTITYRUNTIMEPERSISTENCE_DTOR_DECL
#define FABLE_RETAIL_CPERSISTTRAITS
#define FABLE_RETAIL_CQUESTMANAGER_RESETPOSITIONOFALLQUESTCARDS
#define FABLE_RETAIL_CTHINGMANAGER_NPCNAMES
#define FABLE_RETAIL_CTHINGMANAGER_RUNTIMESAVE
#define FABLE_RETAIL_CTHINGMANAGER_HEROSAVE
#define FABLE_RETAIL_CTHINGMANAGER_SAVEGAMESTATE
#define FABLE_RETAIL_CENTITYRUNTIMEPERSISTENCE_LOADSCRIPT
#define FABLE_RETAIL_ENTITY_SAVE_SCRIPT_PASS29
#define FABLE_RETAIL_CGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CPLAYERMANAGER
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGPLAYERCREATURE
#define FABLE_RETAIL_CTHING_IS_THING_ALIVE_PASS30
#define FABLE_RETAIL_CQUESTMANAGER
#define FABLE_RETAIL_ASSERT_DEAD_ARM
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY   // 0x00528340 as in Fable.exe
#include "fable_assert.h"
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
#include "engine/CThingManager.h"
#include "engine/CWorld.h"
#include "engine/CPlayerManager.h"
#include "engine/CPlayer.h"
#include "engine/CThing.h"
#include "engine/CThingPlayerCreature.h"
#include "engine/CQuestManager.h"
#include "engine/CMemoryDataInputStream.h"
#include "engine/CDataOutputStream.h"
#include "engine/CPersistContext.h"
#include "engine/CPersistContextWriteSection.h"
#include "engine/CPersistTraits.h"
#include "engine/fable_runtime_persistence_binary.h"
CCharString FABLE_FASTCALL GFIntToCharString(long);                 // 0x0099F830
CCharString FABLE_FASTCALL GFUIntToCharString(unsigned long);       // 0x0099F8B0
CCharString FABLE_FASTCALL GFUHUGEToCharString(unsigned __int64);   // 0x0099F930

void CThingManager::SaveGameState(CPersistContext& context)
{
    bool binary = context.IsBinary();
    long version = 2;
    NThingManager::CEntityRuntimePersistence old_persistence;
    if (World.IsSerialisingHeroState()) {
        old_persistence = EntityRuntimePersistence;
        EntityRuntimePersistence.Clear();
        RuntimeSaveGameHero(binary);
    } else {
        CThingPlayerCreature* phero = PlayerManager.GetMainPlayer().GetPControlledCreature();
        FABLE_RETAIL_ASSERT(IS_THING_ALIVE(phero));
        if (IS_THING_ALIVE(phero))
            CQuestManager::Get().ResetPositionOfAllQuestCards();
        RuntimeSaveGamePersistentEntitiesInLoadedMaps(binary);
    }
    if (binary) {
        if (!World.IsSerialisingHeroState()) {
            context.Transfer(version);
            context.Transfer(CurrentUniqueID);
        }
        CPersistContextWriteSection section;
        context.StartSection(section, "SAVED_ENTITIES");
        EntityRuntimePersistence.SaveToGameStateBinary(context);
        context.EndSection(section);
        context.StartSection(section, "SAVED_NPC_NAMES");
        if (!World.IsSerialisingHeroState()) {
            context.GetPSaveStream()->WriteULONG(NPCNameMap.size());
            std::map<unsigned __int64, std::pair<CCharString, CWideString> >::iterator it;
            for (it = NPCNameMap.begin(); it != NPCNameMap.end(); ++it) {
                context.GetPSaveStream()->WriteUHUGE(it->first);
                if (it->second.first == "")
                    context.GetPSaveStream()->WritePresizedString("UNATTACHED");
                else
                    context.GetPSaveStream()->WritePresizedString(it->second.first);
                context.GetPSaveStream()->WriteNullTerminatedWString(it->second.second);
            }
        }
        context.EndSection(section);
    } else {
        CCharString script;
        if (!World.IsSerialisingHeroState()) {
            script += "TNGGameStateVersion " + GFIntToCharString(version) + ";\r\n";
            script += "GlobalUIDCount " + GFIntToCharString((long)CurrentUniqueID) + ";\r\n\r\n";
        }
        script += "START_SAVED_ENTITIES\r\n\r\n";
        EntityRuntimePersistence.SaveToGameStateScript(script);
        script += "END_SAVED_ENTITIES\r\n\r\n";
        context.WriteString(script);
        script = "START_SAVED_NPC_NAMES\r\n\r\n";
        if (!World.IsSerialisingHeroState()) {
            script += GFUIntToCharString(NPCNameMap.size()) + "\r\n";
            std::map<unsigned __int64, std::pair<CCharString, CWideString> >::iterator it;
            for (it = NPCNameMap.begin(); it != NPCNameMap.end(); ++it) {
                script += GFUHUGEToCharString(it->first) + "\r\n";
                if (it->second.first == "")
                    script += "UNATTACHED\r\n";
                else
                    script += it->second.first + "\r\n";
                script += it->second.second.ToCharString() + "\r\n";
            }
        }
        script += "END_SAVED_NPC_NAMES\r\n\r\n";
        context.WriteString(script);
    }
    if (World.IsSerialisingHeroState())
        EntityRuntimePersistence = old_persistence;
}