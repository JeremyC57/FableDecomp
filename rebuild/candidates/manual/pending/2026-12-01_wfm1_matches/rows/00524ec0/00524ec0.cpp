// Leaf: ?LoadFromGameStateBinary@CEntityRuntimePersistence@NThingManager@@QAEXAAVCPersistContext@@@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_CPERSISTCONTEXT
#define FABLE_RETAIL_CPERSISTTRAITS
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_CWORLDMAP
#define FABLE_RETAIL_CWORLDMAP_MAPNUMBERFROMMAPUID
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_CGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_WORLD
#define FABLE_RETAIL_CENTITYRUNTIMEPERSISTENCE_LOADSCRIPT
#define FABLE_RETAIL_ENTITY_LOAD_BINARY_PASS30
#include "fable_assert.h"
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
#include "fable_string.h"
#include "engine/CArray.h"
#include "engine/CMemoryDataInputStream.h"
#include "engine/CDataOutputStream.h"
#include "engine/CPersistContext.h"
#include "engine/CPersistTraits.h"
#include "engine/CMapInfo.h"
#include "engine/CWorldMap.h"
#include "engine/CWorld.h"
#include "engine/CMainGameComponent.h"
#include "engine/NThingManager_CEntityRuntimePersistence.h"

#include "engine/fable_runtime_persistence_binary.h"

inline void NThingManager::CEntityRuntimePersistence::AddPersistedDeadEntity(
    unsigned __int64 uid, bool gamePersistent, unsigned long sectionNameCRC)
{
    if (uid != 0) {
        CPersistedDeadEntity entity;
        entity.UID = uid;
        entity.GamePersistent = gamePersistent;
        entity.SectionNameCRC = sectionNameCRC;
        PersistedDeadEntities.insert(std::map<unsigned __int64, CPersistedDeadEntity>::value_type(uid, entity));
    }
}

void NThingManager::CEntityRuntimePersistence::LoadFromGameStateBinary(CPersistContext& context)
{
    Clear();
    const CWorldMap& world_map = CMainGameComponent::Get()->PeekWorld().PeekWorldMap();
    long no_scripts = 0;
    context.Transfer(no_scripts);
    for (long c1 = 0; c1 < no_scripts; ++c1) {
        long script_size = 0;
        context.Transfer(script_size);
        if (script_size > 0) {
            CMemoryDataInputStream script_is;
            script_is.OpenMemorySource(context.GetPLoadStream()->ReadConstData(script_size), script_size);
            CPersistContext script_context(script_is, true);
            unsigned long level_id = 0;
            script_context.Transfer(level_id);
            if (level_id >= static_cast<unsigned long>(world_map.GetNoMaps())) {
                long map_number = world_map.GetMapNumberFromMapUID(level_id);
                if (map_number > 0)
                    level_id = map_number;
            }
            unsigned long data_size = 0;
            script_context.Transfer(data_size);
            unsigned long uncompressed_size = 0;
            script_context.Transfer(uncompressed_size);
            const void* save_data = script_context.GetPLoadStream()->ReadConstData(data_size);
            FABLE_RETAIL_ASSERT(save_data != NULL);
            SetGamePersistentSaveDataCompressed(level_id, save_data, data_size, uncompressed_size);
            CCharString script;
            script_context.Transfer(script);
            SetGamePersistentScript(level_id, script);
            FABLE_RETAIL_ASSERT(script_context.GetPLoadStream()->GetPosition() == script_size);
        }
    }
    unsigned long no_dead_things = 0;
    context.Transfer(no_dead_things);
    for (unsigned long c_dead = 0; c_dead < no_dead_things; ++c_dead) {
        CPersistedDeadEntity dead_entity;
        context.Transfer(dead_entity.UID);
        context.Transfer(dead_entity.SectionNameCRC);
        AddPersistedDeadEntity(dead_entity.UID, true, dead_entity.SectionNameCRC);
    }
}
