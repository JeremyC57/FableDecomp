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
// These services belong to the other serializers in the same production object.
#pragma comment(linker,"/alternatename:?GFIntToCharString@@YI?AVCCharString@@J@Z=_outside")
#pragma comment(linker,"/alternatename:?GetInventoryOwner@CTCInventoryItem@@QBEPBVCThing@@XZ=_outside")
#pragma comment(linker,"/alternatename:?IsForceNoSerialise@CThing@@QBE_NXZ=_outside")
#pragma comment(linker,"/alternatename:?IsLevelLess@CThing@@QBE_NXZ=_outside")
#pragma comment(linker,"/alternatename:?SetCurrentMapNumber@CThing@@QAEXJ@Z=_outside")
#pragma comment(linker,"/alternatename:?_M_insert_overflow@?$vector@PAVCThing@@V?$allocator@PAVCThing@@@std@@@std@@IAEXPAPAVCThing@@ABQAV3@ABU__true_type@2@I_N@Z=@grow_hero@28")
#pragma comment(linker,"/alternatename:??1CCharString@@QAE@XZ=@text_destroy@4")
#pragma comment(linker,"/alternatename:?PMainGameComponent@CMainGameComponent@@1PAV1@A=_game_component")
#pragma comment(linker,"/alternatename:?Decompress@CCompressorZlib@@UAEXPBXKPAXKAAVCCompressionInfo@@@Z=_outside")
#pragma comment(linker,"/alternatename:?CompressAsImage@CCompressorZlib@@UAEXPBXKPAXKJJJAAVCCompressionInfo@@@Z=_outside")
#pragma comment(linker,"/alternatename:?Compress@CCompressorZlib@@UAEXPBXKPAXKAAVCCompressionInfo@@@Z=_outside")
#pragma comment(linker,"/alternatename:?SetQuality@CACompressor@@UAEXM@Z=_outside")
#pragma comment(linker,"/alternatename:?Decompress@CACompressor@@UAEXPAXK0KAAVCCompressionInfo@@@Z=_outside")
#pragma comment(linker,"/alternatename:?Compress@CACompressor@@UAEXPAXK0KAAVCCompressionInfo@@@Z=_outside")
#pragma comment(linker,"/alternatename:?CompressAsImage@CACompressor@@UAEXPAXK0KJJJAAVCCompressionInfo@@@Z=_outside")
#pragma comment(linker,"/alternatename:??_GCCompressorZlib@@UAEPAXI@Z=_outside")
#pragma comment(linker,"/alternatename:?Initialise@CCompressorZlib@@AAEXXZ=_outside")
#pragma comment(linker,"/alternatename:??0CACompressor@@QAE@J@Z=_outside")
#pragma comment(linker,"/alternatename:?GetRequiredWorkspaceSize@CCompressorZlib@@SIKXZ=_outside")
#pragma comment(linker,"/alternatename:??1CCompressorZlib@@UAE@XZ=_outside")
#pragma comment(linker,"/alternatename:?PeekData@CMemoryDataOutputStream@@QBEPBXXZ=@stream_data@4")
#pragma comment(linker,"/alternatename:?WriteULONG@CDataOutputStream@@QAEXK@Z=@write_word@12")
#pragma comment(linker,"/alternatename:?GetLength@CMemoryDataOutputStream@@QBEKXZ=@zero_length@4")
#pragma comment(linker,"/alternatename:?_M_erase@?$_Rb_tree@VCCharString@@V1@U?$_Identity@VCCharString@@@std@@U?$less@VCCharString@@@3@V?$allocator@VCCharString@@@3@@std@@AAEXPAU?$_Rb_tree_node@VCCharString@@@2@@Z=@erase_tree@12")
#pragma comment(linker,"/alternatename:??4CCharString@@QAEABV0@ABV0@@Z=@text_copy@12")
#pragma comment(linker,"/alternatename:??0CCharString@@QAE@ABV0@@Z=@text_copy@12")
#pragma comment(linker,"/alternatename:?insert_unique@?$_Rb_tree@VCCharString@@V1@U?$_Identity@VCCharString@@@std@@U?$less@VCCharString@@@3@V?$allocator@VCCharString@@@3@@std@@QAE?AU?$pair@U?$_Rb_tree_iterator@VCCharString@@U?$_Nonconst_traits@VCCharString@@@std@@@std@@_N@2@ABVCCharString@@@Z=@insert_node@16")
#pragma comment(linker,"/alternatename:?InternalCompress@CCompressorZlib@@QAEKPBXKAAV?$CArray@E@@@Z=_outside")
#pragma comment(linker,"/alternatename:?resize@?$vector@VCEntityScriptInfo@CEntityRuntimePersistence@NThingManager@@V?$allocator@VCEntityScriptInfo@CEntityRuntimePersistence@NThingManager@@@std@@@std@@QAEXI@Z=@resize_slot@12")
#pragma comment(linker,"/alternatename:??1CMemoryDataOutputStream@@UAE@XZ=@drop_stream@4")
#pragma comment(linker,"/alternatename:?Write@CMemoryDataOutputStream@@UAEXPBXJ@Z=@write_bytes@16")
#pragma comment(linker,"/alternatename:?SaveBinary@CThing@@QAEXAAVCDataOutputStream@@@Z=@save_binary@12")
#pragma comment(linker,"/alternatename:?GetTypeName@CThing@@QBEABVCCharString@@XZ=@type_name@4")
#pragma comment(linker,"/alternatename:??0CMemoryDataOutputStream@@QAE@XZ=@new_stream@4")
#pragma comment(linker,"/alternatename:?WriteNullTerminatedString@CDataOutputStream@@QAEXABVCCharString@@@Z=@write_string@12")
#pragma comment(linker,"/alternatename:??YCCharString@@QAEABV0@PBD@Z=@append_char@12")
#pragma comment(linker,"/alternatename:?SetUseFastExtend@CCharString@@QAEX_N@Z=@fast_text@12")
#pragma comment(linker,"/alternatename:?Reserve@CCharString@@QAEXJ@Z=@reserve_script@12")
#pragma comment(linker,"/alternatename:??0CCharString@@QAE@XZ=@text_empty@4")
#pragma comment(linker,"/alternatename:??YCCharString@@QAEABV0@ABV0@@Z=@append_text@12")
#pragma comment(linker,"/alternatename:??H@YI?AVCCharString@@ABV0@PBD@Z=@concat_right@12")
#pragma comment(linker,"/alternatename:??H@YI?AVCCharString@@PBDABV0@@Z=@concat_left@12")
#pragma comment(linker,"/alternatename:?SetGamePersistentScript@CEntityRuntimePersistence@NThingManager@@QAEXJABVCCharString@@@Z=@save_slot@16")
#pragma comment(linker,"/alternatename:??0CCharString@@QAE@PBDJ@Z=@from_chars@16")
#pragma comment(linker,"/alternatename:?ReserveSize@CMemoryDataOutputStream@@QAEXK@Z=@reserve_stream@12")
#pragma comment(linker,"/alternatename:?IsGameStatePersisted@CThing@@QBE_NXZ=_outside")
#pragma comment(linker,"/alternatename:?GetPControlledCreature@CPlayer@@QBEPAVCThingPlayerCreature@@XZ=@get_hero@4")
#pragma comment(linker,"/alternatename:?GetMainPlayer@CPlayerManager@@QAEAAVCPlayer@@XZ=@get_player@4")
#pragma comment(linker,"/alternatename:@run_hero@12=?RuntimeSaveGameHero@CThingManager@@AAEX_N@Z")
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Data { const char* chars; unsigned length; unsigned room; };
struct Text { const Data* data; };
struct Node { unsigned color; Node* parent; Node* left; Node* right; Text value; };
struct Tree { Node* head; unsigned count; };
struct InsertResult { Node* it; bool inserted; };
struct Range { void* first;void* end;void* limit; };
struct Stream { void** methods; unsigned used; unsigned char* bytes; unsigned char padding[12]; };
static unsigned allocated, saves, erased;
static char arena[256][1600];
static Data values[256];
static void* stream_methods[5],*thing_methods[4];
static unsigned char things[4][160],manager[256];
static const char* names_by_thing[]={"Oak","Ash","Oak","Elm"};
static const char* types_by_thing[]={"Hero","Child","Guard","Dog"};
static void require(bool ok){if(!ok)exit(19);}
static const char* chars(const Text& t){return t.data?t.data->chars:"";}
static const Data* store(const char* a,const char* b=""){
    unsigned n=(unsigned)strlen(a),m=(unsigned)strlen(b);require(allocated<256&&n+m<1600);
    char* p=arena[allocated];Data* d=values+allocated++;memcpy(p,a,n);memcpy(p+n,b,m+1);
    d->chars=p;d->length=d->room=n+m;return d;
}
extern "C" Text* __fastcall text_empty(Text* s){s->data=0;return s;}
extern "C" Text* __fastcall text_copy(Text* s,void*,const Text* o){s->data=o->data;return s;}
extern "C" void __fastcall text_destroy(Text*){}
extern "C" Text* __fastcall append_char(Text* s,void*,const char* n){s->data=store(chars(*s),n);return s;}
extern "C" Text* __fastcall append_text(Text* s,void*,const Text* n){return append_char(s,0,chars(*n));}
extern "C" Text* __fastcall concat_left(Text* result,const char* a,const Text* b){result->data=store(a,chars(*b));return result;}
extern "C" Text* __fastcall concat_right(Text* result,const Text* a,const char* b){result->data=store(chars(*a),b);return result;}
extern "C" void __fastcall reserve_text(Text*,void*,long n){require(n==0x4000);}
extern "C" void __fastcall fast_text(Text*,void*,bool on){require(on);}
extern "C" InsertResult* __fastcall insert_node(Tree* tree,void*,InsertResult* out,const Text* key){
    Node* head=tree->head;Node* parent=head;Node** link=&head->parent;
    while(*link){parent=*link;int cmp=strcmp(chars(*key),chars(parent->value));if(!cmp){out->it=parent;out->inserted=false;return out;}link=cmp<0?&parent->left:&parent->right;}
    Node* n=(Node*)calloc(1,sizeof(Node));require(n!=0);n->value=*key;n->parent=parent;n->color=1;*link=n;
    if(tree->count==0||strcmp(chars(*key),chars(head->left->value))<0)head->left=n;
    if(tree->count==0||strcmp(chars(*key),chars(head->right->value))>0)head->right=n;
    ++tree->count;out->it=n;out->inserted=true;return out;
}
static void release(Node* n){if(n){release(n->left);release(n->right);++erased;free(n);}}
extern "C" void __fastcall erase_tree(Tree*,void*,Node* n){release(n);}
extern "C" Text* __fastcall type_name(unsigned char* thing){return (Text*)(thing+0x54);}
extern "C" void __fastcall save_text(unsigned char* thing,void*,Text* script){++saves;append_char(script,0,"!");require(type_name(thing)->data!=0);}
extern "C" void __fastcall write_bytes(Stream* st,void*,const void* src,long n){
    require(n>=0 && st->used+(unsigned)n<2048);if(n)memcpy(st->bytes+st->used,src,n);st->used+=n;
}
extern "C" void __fastcall write_word(Stream* st,void*,unsigned n){write_bytes(st,0,&n,4);}
extern "C" void __fastcall write_string(Stream* st,void*,const Text* name){
    const char* s=chars(*name);write_bytes(st,0,s,(long)strlen(s)+1);
}
extern "C" Stream* __fastcall new_stream(Stream* s){s->methods=stream_methods;s->used=0;s->bytes=(unsigned char*)malloc(2048);require(s->bytes!=0);return s;}
extern "C" void __fastcall drop_stream(Stream* s){free(s->bytes);}
extern "C" unsigned __fastcall stream_length(Stream* s){return s->used;}
extern "C" const void* __fastcall stream_data(Stream* s){return s->bytes;}
extern "C" void __fastcall save_binary(unsigned char* thing,void*,Stream* s){
    ++saves;char ch=chars(*type_name(thing))[0]; write_bytes(s,0,&ch,1);
}
extern "C" void __cdecl outside(){exit(51);}
extern "C" void __fastcall save_entities(void*,void*,void*,long,const Range*,Range*);
struct Slot {unsigned char script[16];unsigned size;bool valid;unsigned char pad[3];};
static Slot slots[4];
static unsigned mode,seen,lookups;
static unsigned char game[64],players[4];
extern "C" { void* game_component=game; }
extern "C" void* __fastcall get_player(void* p){require(p==players);++lookups;return p;}
extern "C" unsigned char* __fastcall get_hero(void* p){require(p==players);return mode?things[0]:0;}
extern "C" void __fastcall save_slot(void* self,void*,long n,const Text* src){require(self==manager+0xa0 && n==1 && manager[0x9a]);++seen;if(!chars(*src)[0])return;require(!strcmp(chars(*src),"\r\nXXXSectionStart Oak;\r\n\r\nNewThing Hero;\r\n!EndThing;\r\n\r\nXXXSectionEnd;\r\n\r\n"));}
extern "C" void __fastcall resize_slot(Range* r,void*,unsigned n){require(r==(Range*)(manager+0xac)&&n==4);}
extern "C" Text* __fastcall from_chars(Text* out,void*,const char* text,long len){require(!*text&&len==-1);out->data=0;return out;}
extern "C" void __fastcall reserve_stream(Stream*,void*,unsigned n){require(n==0x2000);}
extern "C" void __fastcall reserve_script(Text*,void*,long n){require(n==0x4000||n==0x8000);}
extern "C" unsigned __fastcall zero_length(Stream*){return 0;}
extern "C" void __fastcall run_hero(void*,void*,bool);
int main(){
    thing_methods[2]=(void*)save_text;stream_methods[4]=(void*)write_bytes;
    *(void**)(game+0x1c)=players;
    for(mode=0;mode<3;++mode)for(unsigned binary=0;binary<2;++binary){
        memset(manager,0,sizeof manager);memset(slots,0,sizeof slots);allocated=saves=erased=seen=lookups=0;
        *(void***)(things[0])=thing_methods;things[0][0x91]=mode==1;
        ((Text*)(things[0]+0x54))->data=store("Hero");((Text*)(things[0]+0x58))->data=store("Oak");
        Range& r=*(Range*)(manager+0xac);r.first=slots;r.end=r.limit=slots+4;
        run_hero(manager,0,binary!=0);unsigned active=mode==2;require(lookups==1 && seen==active && saves==active && slots[1].valid==bool(active) && !manager[0x9a]);require(!slots[1].size);
    }
    puts("00523b40_TEST PASS six hero and serializer branches");return 0;
}

extern "C" void __fastcall grow_hero(Range* range, void*, void** position, void* const* value,
                                     const void*, unsigned count, bool at_end) {
    require(!range->first && !range->end && !position && count==1 && at_end);
    void** item=(void**)malloc(sizeof(void*)); require(item!=0);
    *item=*value; range->first=item; range->end=range->limit=item+1;
}
