// Owner 0x00523CF0 gained thing_manager.obj's RuntimeSaveEntities / SaveThingsOnLevelReadyForUnloading / OnLevelsUnload / OnLevelUnload
// (agent BEH53, 2026-12-07); this test does not run them, so their outside callees link to never-called stand-ins.
extern "C" void __cdecl beh53_not_called() {}
extern "C" unsigned char beh53_unused_data[8] = {0};
#pragma comment(linker,"/alternatename:?IsLevelPersistent@CThing@@QBE_NXZ=_beh53_not_called")
#pragma comment(linker,"/alternatename:?Kill@CThing@@QAEX_N@Z=_beh53_not_called")
#pragma comment(linker,"/alternatename:?OnDeactivateEntity@CQuestManager@@QAEXAAVCThing@@_N@Z=_beh53_not_called")
#pragma comment(linker,"/alternatename:?SetInLimbo@CThing@@QAEX_N@Z=_beh53_not_called")
#pragma comment(linker,"/alternatename:?SetLevelPersistentScript@CEntityRuntimePersistence@NThingManager@@QAEXJABVCCharString@@@Z=_beh53_not_called")
#pragma comment(linker,"/alternatename:?UpdateDeaths@CThingManager@@QAEXXZ=_beh53_not_called")
#pragma comment(linker,"/alternatename:?PClass@?$CTBaseSingletonNoDefaultAlloc@VCQuestManager@@@@0V?$CCountedPointer@VCQuestManager@@@@A=_beh53_unused_data")
#pragma comment(linker,"/alternatename:?g_bRuntimeSaveBinary@@3_NA=_beh53_unused_data")
// The original neighboring serializers also reference these callbacks. The map fixture fails if any is invoked.
#pragma comment(linker,"/alternatename:?IsForceNoSerialise@CThing@@QBE_NXZ=_unexpected")
#pragma comment(linker,"/alternatename:?GFIntToCharString@@YI?AVCCharString@@J@Z=_unexpected")
#pragma comment(linker,"/alternatename:?GetInventoryOwner@CTCInventoryItem@@QBEPBVCThing@@XZ=_unexpected")
#pragma comment(linker,"/alternatename:?SetCurrentMapNumber@CThing@@QAEXJ@Z=_unexpected")
#pragma comment(linker,"/alternatename:?IsLevelLess@CThing@@QBE_NXZ=_unexpected")
#pragma comment(linker,"/alternatename:@run_maps@12=?RuntimeSaveGamePersistentEntitiesInLoadedMaps@CThingManager@@AAEX_N@Z")
#pragma comment(linker,"/alternatename:??0CACompressor@@QAE@J@Z=_unexpected")
#pragma comment(linker,"/alternatename:??0CCharString@@QAE@ABV0@@Z=_unexpected")
#pragma comment(linker,"/alternatename:??0CCharString@@QAE@PBDJ@Z=@from_string@16")
#pragma comment(linker,"/alternatename:??0CCharString@@QAE@XZ=@construct@4")
#pragma comment(linker,"/alternatename:??0CMemoryDataOutputStream@@QAE@XZ=@construct@4")
#pragma comment(linker,"/alternatename:??1CCharString@@QAE@XZ=@destroy@4")
#pragma comment(linker,"/alternatename:??1CCompressorZlib@@UAE@XZ=_unexpected")
#pragma comment(linker,"/alternatename:??1CMemoryDataOutputStream@@UAE@XZ=@destroy@4")
#pragma comment(linker,"/alternatename:??4CCharString@@QAEABV0@ABV0@@Z=_unexpected")
#pragma comment(linker,"/alternatename:??H@YI?AVCCharString@@ABV0@PBD@Z=_unexpected")
#pragma comment(linker,"/alternatename:??H@YI?AVCCharString@@PBDABV0@@Z=_unexpected")
#pragma comment(linker,"/alternatename:??YCCharString@@QAEABV0@ABV0@@Z=_unexpected")
#pragma comment(linker,"/alternatename:??YCCharString@@QAEABV0@PBD@Z=_unexpected")
#pragma comment(linker,"/alternatename:??_ECCompressorZlib@@UAEPAXI@Z=_unexpected")
#pragma comment(linker,"/alternatename:?Compress@CACompressor@@UAEXPAXK0KAAVCCompressionInfo@@@Z=_unexpected")
#pragma comment(linker,"/alternatename:?Compress@CCompressorZlib@@UAEXPBXKPAXKAAVCCompressionInfo@@@Z=_unexpected")
#pragma comment(linker,"/alternatename:?CompressAsImage@CACompressor@@UAEXPAXK0KJJJAAVCCompressionInfo@@@Z=_unexpected")
#pragma comment(linker,"/alternatename:?CompressAsImage@CCompressorZlib@@UAEXPBXKPAXKJJJAAVCCompressionInfo@@@Z=_unexpected")
#pragma comment(linker,"/alternatename:?Decompress@CACompressor@@UAEXPAXK0KAAVCCompressionInfo@@@Z=_unexpected")
#pragma comment(linker,"/alternatename:?Decompress@CCompressorZlib@@UAEXPBXKPAXKAAVCCompressionInfo@@@Z=_unexpected")
#pragma comment(linker,"/alternatename:?GetLength@CMemoryDataOutputStream@@QBEKXZ=@stream_length@4")
#pragma comment(linker,"/alternatename:?GetMainPlayer@CPlayerManager@@QAEAAVCPlayer@@XZ=@get_player@4")
#pragma comment(linker,"/alternatename:?GetPControlledCreature@CPlayer@@QBEPAVCThingPlayerCreature@@XZ=@get_creature@4")
#pragma comment(linker,"/alternatename:?GetRequiredWorkspaceSize@CCompressorZlib@@SIKXZ=_unexpected")
#pragma comment(linker,"/alternatename:?GetTypeName@CThing@@QBEABVCCharString@@XZ=_unexpected")
#pragma comment(linker,"/alternatename:?Initialise@CCompressorZlib@@AAEXXZ=_unexpected")
#pragma comment(linker,"/alternatename:?InternalCompress@CCompressorZlib@@QAEKPBXKAAV?$CArray@E@@@Z=_unexpected")
#pragma comment(linker,"/alternatename:?IsGameStatePersisted@CThing@@QBE_NXZ=@persisted@4")
#pragma comment(linker,"/alternatename:?PMainGameComponent@CMainGameComponent@@1PAV1@A=_game_component")
#pragma comment(linker,"/alternatename:?PeekData@CMemoryDataOutputStream@@QBEPBXXZ=@stream_data@4")
#pragma comment(linker,"/alternatename:?Reserve@CCharString@@QAEXJ@Z=@reserve_string@12")
#pragma comment(linker,"/alternatename:?ReserveSize@CMemoryDataOutputStream@@QAEXK@Z=@reserve_stream@12")
#pragma comment(linker,"/alternatename:?SaveBinary@CThing@@QAEXAAVCDataOutputStream@@@Z=_unexpected")
#pragma comment(linker,"/alternatename:?SetGamePersistentScript@CEntityRuntimePersistence@NThingManager@@QAEXJABVCCharString@@@Z=@set_script@16")
#pragma comment(linker,"/alternatename:?SetQuality@CACompressor@@UAEXM@Z=_unexpected")
#pragma comment(linker,"/alternatename:?SetUseFastExtend@CCharString@@QAEX_N@Z=@fast_string@12")
#pragma comment(linker,"/alternatename:?Write@CMemoryDataOutputStream@@UAEXPBXJ@Z=_unexpected")
#pragma comment(linker,"/alternatename:?WriteNullTerminatedString@CDataOutputStream@@QAEXABVCCharString@@@Z=_unexpected")
#pragma comment(linker,"/alternatename:?WriteULONG@CDataOutputStream@@QAEXK@Z=_unexpected")
#pragma comment(linker,"/alternatename:?_M_erase@?$_Rb_tree@VCCharString@@V1@U?$_Identity@VCCharString@@@std@@U?$less@VCCharString@@@3@V?$allocator@VCCharString@@@3@@std@@AAEXPAU?$_Rb_tree_node@VCCharString@@@2@@Z=_unexpected")
#pragma comment(linker,"/alternatename:?insert_unique@?$_Rb_tree@VCCharString@@V1@U?$_Identity@VCCharString@@@std@@U?$less@VCCharString@@@3@V?$allocator@VCCharString@@@3@@std@@QAE?AU?$pair@U?$_Rb_tree_iterator@VCCharString@@U?$_Nonconst_traits@VCCharString@@@std@@@std@@_N@2@ABVCCharString@@@Z=_unexpected")
#pragma comment(linker,"/alternatename:?resize@?$vector@VCEntityScriptInfo@CEntityRuntimePersistence@NThingManager@@V?$allocator@VCEntityScriptInfo@CEntityRuntimePersistence@NThingManager@@@std@@@std@@QAEXI@Z=@resize_vector@12")
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct ScriptSlot {
    unsigned char previous[16];
    unsigned size;
    bool valid;
    unsigned char padding[3];
};
struct Range {void *first,*end,*capacity;};
struct Node {Node* next;Node* prev;void* thing;};
static unsigned char manager[256],world[272],map[64],game[64],maps[72*7],thing[160],player[8];
static ScriptSlot slots[7];
static Node sentinel,entry;
static void* methods[11];
extern "C" {void* game_component=game;}
static unsigned mask,seen,calls,scripts,lookups,persist_tests,resizes,string_reserves,stream_reserves;
static bool serialising, hero, binary;
static unsigned count;
static void need(bool result){if(!result)exit(17);}
extern "C" bool __fastcall is_loaded(void* self,void*,long index) {
    need(self==map && index>0 && unsigned(index)<count && manager[0x9a]==0);
    seen|=1u<<index; ++calls;return (mask&(1u<<index))!=0;
}
extern "C" void* __fastcall get_player(void* self){need(self==player);++lookups;return self;}
extern "C" void* __fastcall get_creature(void* self){need(self==player);return 0;}
extern "C" bool __fastcall persisted(void* self){need(self==thing);++persist_tests;return true;}
extern "C" void* __fastcall construct(void* self){need(manager[0x9a]==1);*(unsigned*)self=0;return self;}
extern "C" void* __fastcall from_string(void* self,void*,const char* text,long length){need(*text==0&&length==-1);return construct(self);}
extern "C" void __fastcall destroy(void*){}
extern "C" void __fastcall reserve_stream(void*,void*,unsigned n){need(n==0x2000);++stream_reserves;}
extern "C" void __fastcall reserve_string(void*,void*,long n){need(n==0x8000);++string_reserves;}
extern "C" void __fastcall fast_string(void*,void*,bool on){need(on);}
extern "C" unsigned __fastcall stream_length(void*){return 0;}
extern "C" void* __fastcall stream_data(void*){return 0;}
extern "C" void __fastcall set_script(void* self,void*,long index,const void* script){
    need(self==manager+0xa0 && manager[0x9a]==1 && !*(const unsigned*)script);
    need(index>0 && unsigned(index)<count && (mask&(1u<<index)));scripts|=1u<<index;
}
extern "C" void __fastcall resize_vector(Range* vec,void*,unsigned n) {
    need(vec==(Range*)(manager+0xac) && vec->first==slots && n==7); ++resizes;
}
extern "C" void __cdecl unexpected(){exit(88);}
extern "C" void __fastcall run_maps(void*,void*,bool);
int main(){
    unsigned tests=0;
    methods[10]=(void*)is_loaded;
    for(count=0;count<=7;++count)for(unsigned mode=0;mode<8;++mode)for(unsigned shape=0;shape<4;++shape){
        memset(manager,0,sizeof manager);memset(world,0,sizeof world);memset(slots,0,sizeof slots);
        for(unsigned k=0;k<7;++k)slots[k].size=0x11110000+k;
        mask=shape==0?0:shape==1?0x54:shape==2?0x2a:0xfe;
        hero=(mode&1)!=0;binary=(mode&2)!=0;
        sentinel.next=sentinel.prev=&sentinel;
        if(mode&4){sentinel.next=sentinel.prev=&entry;entry.next=entry.prev=&sentinel;entry.thing=thing;thing[0x91]=1;}
        *(Node**)(manager+0x18)=&sentinel;
        *(void**)(manager+0x24)=world;*(void**)(manager+0x28)=map;
        *(void***)(map)=methods;
        Range& map_range=*(Range*)(map+0x20);map_range.first=maps;map_range.end=maps+count*72;
        Range& slot_range=*(Range*)(manager+0xac);slot_range.first=slots;slot_range.end=slot_range.capacity=slots+7;
        *(void**)(game+0x1c)=player;world[0x102]=hero;
        seen=calls=scripts=lookups=resizes=persist_tests=stream_reserves=string_reserves=0;
        run_maps(manager,0,binary);
        unsigned expected=((1u<<count)-1)&~1u,loaded=0;
        for(unsigned i=0;i<7;++i){
            bool active=(expected&mask&(1u<<i))!=0;
            need(slots[i].valid==active && slots[i].size==(active?0u:0x11110000u+i));
            if(active)++loaded;
        }
        need(seen==expected && calls==(count>0?count-1:0) && scripts==(expected&mask) && !manager[0x9a]);
        need(lookups==(hero?loaded:0) && resizes==loaded && persist_tests==((!hero&&(mode&4))?loaded:0));
        need(stream_reserves==(binary?loaded:0) && string_reserves==(binary?0:loaded));
        ++tests;
    }
    printf("00523cf0_TEST PASS %u map and serialisation scenarios\n",tests);
    return 0;
}
