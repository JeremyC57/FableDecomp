// Flags: /Gr
// Leaf: ?SaveToGameStateBinary@CEntityRuntimePersistence@NThingManager@@QAEXAAVCPersistContext@@@Z
#define FABLE_RETAIL_CPERSISTTRAITS_SCALAR_BINARYIN_SPEED_COPIES
#define FABLE_RETAIL_CDATAINPUTSTREAM_READ_ISVALIDPOSITION
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_CMEMORYDATAOUTPUTSTREAM
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLDMAP
#define FABLE_RETAIL_CPERSISTCONTEXT
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_CGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#include "stlport/fable_containers.h"
#include "engine/NThingManager_CEntityRuntimePersistence.h"
#include "engine/CMemoryDataOutputStream.h"
#include "engine/CMemoryDataInputStream.h"
#include "engine/CPersistContext.h"
#include "engine/CPersistTraits.h"
#include "fable_game.h"
#include "engine/CWorld.h"
#include "engine/CWorldMap.h"

#pragma auto_inline(off)
// 0x005269B0: STLport 4.6 __uninitialized_copy (non-POD path) for the dead-entity vector growth.
namespace std {
template<> NThingManager::CEntityRuntimePersistence::CPersistedDeadEntity*
__uninitialized_copy(NThingManager::CEntityRuntimePersistence::CPersistedDeadEntity* first,NThingManager::CEntityRuntimePersistence::CPersistedDeadEntity* last,
                     NThingManager::CEntityRuntimePersistence::CPersistedDeadEntity* result,const __false_type&)
{
    NThingManager::CEntityRuntimePersistence::CPersistedDeadEntity* cur=result;
    for(;first!=last;++first,++cur) _Construct(&*cur,*first);
    return cur;
}
}
// 0x0040FE60 / 0x0040F8A0 / 0x0044B890: the scalar traits readers.
#define FABLE_RETAIL_ENTITY_SAVE_BINARY_U64_READER
#include "engine/fable_runtime_persistence_binary.h"
#pragma auto_inline(on)
template<> inline void CPersistContext::Transfer<long>(long& val) {
    CheckCRC("");
    CPersistTraits<long> traits;
    switch(Mode) {
    case MODE_LOAD_BINARY: traits.TransferBinaryIn(*PLoadStream,val);break;
    case MODE_SAVE_BINARY: PSaveStream->WriteSLONG(val);break;
    }
}
template<> inline void CPersistContext::Transfer<unsigned long>(unsigned long& val) {
    CheckCRC("");
    CPersistTraits<unsigned long> traits;
    switch(Mode) {
    case MODE_LOAD_BINARY: traits.TransferBinaryIn(*PLoadStream,val);break;
    case MODE_SAVE_BINARY: PSaveStream->WriteSLONG(val);break;
    }
}
template<> inline void CPersistContext::Transfer<unsigned __int64>(unsigned __int64& val) {
    CheckCRC("");
    CPersistTraits<unsigned __int64> traits;
    switch(Mode) {
    case MODE_LOAD_BINARY: traits.TransferBinaryIn(*PLoadStream,val);break;
    case MODE_SAVE_BINARY: PSaveStream->WriteUHUGE(val);break;
    }
}
void NThingManager::CEntityRuntimePersistence::SaveToGameStateBinary(CPersistContext& context)
{
    const CWorldMap& world_map=CMainGameComponent::Get()->PeekWorld().PeekWorldMap();
    long no_scripts=GamePersistentEntityScripts.size();
    context.Transfer(no_scripts);
    for(long c1=0;c1<no_scripts;++c1) {
        const CCharString* script=GetGamePersistentScript(c1);
        CMemoryDataOutputStream script_os;
        CPersistContext script_context(script_os,true);
        if(script) {
            unsigned long map_uid=world_map.GetMapUID(c1);
            script_context.Transfer(map_uid);
            CEntityScriptInfo& info=GamePersistentEntityScripts[c1];
            unsigned long data_size=info.SaveData.size();
            script_context.Transfer(data_size);
            script_context.Transfer(info.UncompressedSize);
            script_context.GetPSaveStream()->Write(info.SaveData.GetAsCArray(),data_size);
            script_context.Transfer(info.Script);
        }
        long script_size=script_os.GetLength();
        context.Transfer(script_size);
        context.GetPSaveStream()->Write(script_os.PeekData(),script_size);
    }
    CArray<CPersistedDeadEntity> dead_entities;
    for(std::map<unsigned __int64,CPersistedDeadEntity>::iterator it=PersistedDeadEntities.begin();it!=PersistedDeadEntities.end();++it)
        if(it->second.GamePersistent) dead_entities.push_back(it->second);
    unsigned long no_dead_things=dead_entities.size();
    context.Transfer(no_dead_things);
    for(unsigned long c2=0;c2<no_dead_things;++c2) {
        context.Transfer(dead_entities[c2].UID);
        context.Transfer(dead_entities[c2].SectionNameCRC);
    }
}
