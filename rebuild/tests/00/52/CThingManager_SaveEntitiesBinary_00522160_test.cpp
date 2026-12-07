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
#define TEST_BINARY
#pragma comment(linker,"/alternatename:@save_entities@24=?SaveEntitiesBinary@CThingManager@@QAEXAAVCMemoryDataOutputStream@@JABV?$vector@PAVCThing@@V?$allocator@PAVCThing@@@std@@@std@@AAV?$vector@VCCharString@@V?$allocator@VCCharString@@@std@@@4@@Z")
#pragma comment(linker,"/alternatename:??1CCharString@@QAE@XZ=@text_destroy@4")
#pragma comment(linker,"/alternatename:?PMainGameComponent@CMainGameComponent@@1PAV1@A=_outside")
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
#pragma comment(linker,"/alternatename:?GetLength@CMemoryDataOutputStream@@QBEKXZ=@stream_length@4")
#pragma comment(linker,"/alternatename:??4CCharString@@QAEABV0@ABV0@@Z=@text_copy@12")
#pragma comment(linker,"/alternatename:??0CCharString@@QAE@ABV0@@Z=@text_copy@12")
#pragma comment(linker,"/alternatename:?insert_unique@?$_Rb_tree@VCCharString@@V1@U?$_Identity@VCCharString@@@std@@U?$less@VCCharString@@@3@V?$allocator@VCCharString@@@3@@std@@QAE?AU?$pair@U?$_Rb_tree_iterator@VCCharString@@U?$_Nonconst_traits@VCCharString@@@std@@@std@@_N@2@ABVCCharString@@@Z=@insert_node@16")
#pragma comment(linker,"/alternatename:?InternalCompress@CCompressorZlib@@QAEKPBXKAAV?$CArray@E@@@Z=_outside")
#pragma comment(linker,"/alternatename:?resize@?$vector@VCEntityScriptInfo@CEntityRuntimePersistence@NThingManager@@V?$allocator@VCEntityScriptInfo@CEntityRuntimePersistence@NThingManager@@@std@@@std@@QAEXI@Z=_outside")
#pragma comment(linker,"/alternatename:??1CMemoryDataOutputStream@@UAE@XZ=@drop_stream@4")
#pragma comment(linker,"/alternatename:?Write@CMemoryDataOutputStream@@UAEXPBXJ@Z=@write_bytes@16")
#pragma comment(linker,"/alternatename:?SaveBinary@CThing@@QAEXAAVCDataOutputStream@@@Z=@save_binary@12")
#pragma comment(linker,"/alternatename:?GetTypeName@CThing@@QBEABVCCharString@@XZ=@type_name@4")
#pragma comment(linker,"/alternatename:??0CMemoryDataOutputStream@@QAE@XZ=@new_stream@4")
#pragma comment(linker,"/alternatename:?WriteNullTerminatedString@CDataOutputStream@@QAEXABVCCharString@@@Z=@write_string@12")
#pragma comment(linker,"/alternatename:??YCCharString@@QAEABV0@PBD@Z=@append_char@12")
#pragma comment(linker,"/alternatename:?SetUseFastExtend@CCharString@@QAEX_N@Z=@fast_text@12")
#pragma comment(linker,"/alternatename:?Reserve@CCharString@@QAEXJ@Z=@reserve_text@12")
#pragma comment(linker,"/alternatename:??0CCharString@@QAE@XZ=@text_empty@4")
#pragma comment(linker,"/alternatename:??YCCharString@@QAEABV0@ABV0@@Z=@append_text@12")
#pragma comment(linker,"/alternatename:??H@YI?AVCCharString@@ABV0@PBD@Z=@concat_right@12")
#pragma comment(linker,"/alternatename:??H@YI?AVCCharString@@PBDABV0@@Z=@concat_left@12")
#pragma comment(linker,"/alternatename:?SetGamePersistentScript@CEntityRuntimePersistence@NThingManager@@QAEXJABVCCharString@@@Z=_outside")
#pragma comment(linker,"/alternatename:??0CCharString@@QAE@PBDJ@Z=_outside")
#pragma comment(linker,"/alternatename:?ReserveSize@CMemoryDataOutputStream@@QAEXK@Z=_outside")
#pragma comment(linker,"/alternatename:?IsGameStatePersisted@CThing@@QBE_NXZ=_outside")
#pragma comment(linker,"/alternatename:?GetPControlledCreature@CPlayer@@QBEPAVCThingPlayerCreature@@XZ=_outside")
#pragma comment(linker,"/alternatename:?GetMainPlayer@CPlayerManager@@QAEAAVCPlayer@@XZ=_outside")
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
static Text* live_node_keys[4];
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
// The production tree calls the real recursive erase. Observe each stored key at destruction.
extern "C" void __fastcall text_destroy(Text* key) {
    for (unsigned i = 0; i < 4; ++i)
        if (live_node_keys[i] == key) {
            live_node_keys[i] = 0;
            ++erased;
        }
}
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
    require(tree->count < 4); live_node_keys[tree->count] = &n->value;
    ++tree->count;out->it=n;out->inserted=true;return out;
}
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
int main(){
    thing_methods[2]=(void*)save_text;stream_methods[4]=(void*)write_bytes;
    unsigned cases=0;
    for(unsigned n=0;n<=4;++n)for(unsigned rotate=0;rotate<4;++rotate){
        allocated=saves=erased=0;memset(manager,0,sizeof manager);*(long*)(manager+0xd8)=103;
        void* pointers[4];unsigned selected[4];bool present[3]={false,false,false};const char* sorted[]={"Ash","Elm","Oak"};
        for(unsigned i=0;i<4;++i){
            *(void***)(things[i])=thing_methods;((Text*)(things[i]+0x54))->data=store(types_by_thing[i]);
            ((Text*)(things[i]+0x58))->data=store(names_by_thing[i]);
        }
        for(unsigned i=0;i<n;++i){unsigned idx=(i+rotate)%4;selected[i]=idx;pointers[i]=things[idx];for(unsigned j=0;j<3;++j)if(!strcmp(sorted[j],names_by_thing[idx]))present[j]=true;}
        Range collection={pointers,pointers+n,pointers+4};Text* block=(Text*)malloc(5*sizeof(Text));block[0].data=store("earlier");
        Range labels={block,block+1,block+5};unsigned groups=0;for(unsigned j=0;j<3;++j)if(present[j])++groups;
#ifdef TEST_BINARY
        Stream output;new_stream(&output);save_entities(manager,0,&output,81,&collection,&labels);
        Stream expected;new_stream(&expected);if(n)write_word(&expected,0,groups);
        for(unsigned j=0;j<3;++j)if(present[j]){
            Text name={store(sorted[j])};write_string(&expected,0,&name);Stream section;new_stream(&section);
            for(unsigned i=0;i<n;++i){unsigned ix=selected[i];if(strcmp(names_by_thing[ix],sorted[j]))continue;
                unsigned len=(unsigned)strlen(types_by_thing[ix])+2;write_word(&section,0,len);write_bytes(&section,0,types_by_thing[ix],len-1);write_bytes(&section,0,types_by_thing[ix],1);}
            write_word(&section,0,0);write_word(&expected,0,section.used);write_bytes(&expected,0,section.bytes,section.used);drop_stream(&section);
        }
        require(output.used==expected.used && !memcmp(output.bytes,expected.bytes,output.used));drop_stream(&output);drop_stream(&expected);
#else
        Text output={store("prefix")};save_entities(manager,0,&output,81,&collection,&labels);
        char expected[1600]="prefix";for(unsigned j=0;j<3;++j)if(present[j]){
            strcat(expected,"\r\nXXXSectionStart ");strcat(expected,sorted[j]);strcat(expected,";\r\n");
            for(unsigned i=0;i<n;++i){unsigned ix=selected[i];if(strcmp(names_by_thing[ix],sorted[j]))continue;
                strcat(expected,"\r\nNewThing ");strcat(expected,types_by_thing[ix]);strcat(expected,";\r\n!EndThing;\r\n");}
            strcat(expected,"\r\nXXXSectionEnd;\r\n\r\n");
        }
        require(!strcmp(chars(output),expected));
#endif
        require(saves==n && erased==groups && *(long*)(manager+0xd8)==(n?81:103));
        Text* words=(Text*)labels.first;
        if(n){require((Text*)labels.end-words==(int)groups);for(unsigned i=0,j=0;i<3;i++)if(present[i])require(!strcmp(chars(words[j++]),sorted[i]));}
        else require((Text*)labels.end==words+1&&!strcmp(chars(words[0]),"earlier"));
        free(words);++cases;
    }
    printf("00522160_TEST PASS %u section and entity order cases\n",cases);return 0;
}
