#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct TextData { const char* string; unsigned length; unsigned capacity; };
struct TextSlot { const TextData* data; };
struct Slots { TextSlot* first; TextSlot* end; TextSlot* limit; };
static TextData texts[64];
static unsigned text_count,frames,checks,quit_frame;
static bool spawn_alive;
static const char* destination;
static void* table[73];
static void** interface_table=table;
static unsigned char scenario[0xdc];
static const TextData* store(const char* s,unsigned length) {
    if(text_count==64)exit(1);
    TextData* data=&texts[text_count++];data->string=s;data->length=data->capacity=length;return data;
}
static bool matches(const TextSlot& x,const char* s){return x.data&&strcmp(x.data->string,s)==0;}
extern "C" TextSlot* __fastcall from_text(TextSlot* p,void*,const char* s,long n) {
    p->data=store(s,n<0?(unsigned)strlen(s):(unsigned)n);return p;
}
extern "C" TextSlot* __fastcall assign_text(TextSlot* p,void*,const char* s){return from_text(p,0,s,-1);}
extern "C" TextSlot* __fastcall copy_text(TextSlot* p,void*,const TextSlot* q){p->data=q->data;return p;}
extern "C" void __fastcall destroy_text(TextSlot*){}
extern "C" void __fastcall destroy_thing(void*){}
extern "C" long __fastcall compare_text(const char* a,const char* b){return strcmp(a,b);}
extern "C" bool __fastcall is_alive(void* t){return ((void**)t)[1]!=0;}
extern "C" bool __fastcall is_terminating(void* q){if(q!=scenario)exit(2);++checks;return frames>=quit_frame;}
static void require_interface(void* p){if(p!=&interface_table)exit(3);}
extern "C" void __fastcall new_frame(void* p){require_interface(p);++frames;}
extern "C" bool __fastcall is_loaded(void* p,void*,const TextSlot*){require_interface(p);return frames<2;}
extern "C" bool __fastcall region_message(void* p,void*,TextSlot* next){
    require_interface(p);if(frames<4)return false;assign_text(next,0,destination);return true;
}
extern "C" void* __fastcall get_spawn(void* p,void*,void** result,const TextSlot* name){
    require_interface(p);if(!matches(*name,"HTG_PartySpawnPoint"))exit(4);
    result[0]=0;result[1]=spawn_alive?result:0;result[2]=0;return result;
}
extern "C" void __fastcall monitor(void*);
#pragma comment(linker,"/alternatename:@monitor@4=?MonitorRegionPresence@CQ_HangingTreeGoodScript@NScript@@QAEXXZ")
#pragma comment(linker,"/alternatename:??0CCharString@@QAE@ABV0@@Z=@copy_text@12")
#pragma comment(linker,"/alternatename:??0CCharString@@QAE@PBDJ@Z=@from_text@16")
#pragma comment(linker,"/alternatename:??1CCharString@@QAE@XZ=@destroy_text@4")
#pragma comment(linker,"/alternatename:??1CScriptThing@@UAE@XZ=@destroy_thing@4")
#pragma comment(linker,"/alternatename:??4CCharString@@QAEABV0@PBD@Z=@assign_text@12")
#pragma comment(linker,"/alternatename:?Compare@?$CBasicString@D@@KIJPBD0@Z=@compare_text@8")
#pragma comment(linker,"/alternatename:?IsActiveThreadTerminating@CScriptBase@@QAE_NXZ=@is_terminating@4")
#pragma comment(linker,"/alternatename:?IsAlive@CScriptThing@@UBE_NXZ=@is_alive@4")
int main(){
    table[7]=(void*)new_frame;table[12]=(void*)is_loaded;table[22]=(void*)region_message;table[72]=(void*)get_spawn;
    for(unsigned mode=0;mode<5;++mode){
        memset(scenario,0,sizeof scenario);text_count=frames=checks=0;quit_frame=mode==4?0:6;
        destination=mode==1?"BowerstoneJail":"DesertedFarm";spawn_alive=mode!=3;
        *(void**)(scenario+0x40)=&interface_table;scenario[0x53]=mode!=2;
        monitor(scenario);
        Slots& seen=*(Slots*)(scenario+0xc4);unsigned count=(unsigned)(seen.end-seen.first);
        if(!count||!matches(seen.first[0],"BowerstoneJail"))return 5;
        if(mode==0 && (count!=2||!matches(seen.first[1],destination)||!scenario[0x4f]||scenario[0x4b]||!scenario[0x4c]||!matches(*(TextSlot*)(scenario+0x98),destination)||frames<quit_frame))return 6;
        if((mode==1||mode==2) && (count!=1||scenario[0x4f]||scenario[0x4b]))return 7;
        if(mode==3 && (count!=1||scenario[0x4f]||!scenario[0x4b]||!matches(*(TextSlot*)(scenario+0x9c),"TEXT_QST_030_FAILURE_LEFT_MAIN_ROUTE")))return 8;
        if(mode==4 && (count!=1||checks!=1))return 9;
        free(seen.first);
    }
    puts("00d773e0_TEST PASS");return 0;
}
