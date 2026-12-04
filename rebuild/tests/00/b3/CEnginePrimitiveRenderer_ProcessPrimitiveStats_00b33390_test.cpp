#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Text { const char* value; };
struct List { Text* first; Text* end; Text* limit; };
struct TreeNode {
    unsigned color; TreeNode* parent; TreeNode* left; TreeNode* right;
    unsigned key; unsigned value;
};
struct Tree { TreeNode* sentinel; };
struct Entry { unsigned pad[3]; Text* filenames; };
struct Bank { unsigned char prefix[0x2c]; Entry** entries; };
struct Manager { unsigned char prefix[0x954]; Bank* graphic; };
struct Mesh { unsigned pad; Bank* bank; unsigned index; };
static Manager resource_manager;
static Bank bank;
static char buffers[64][80];
static unsigned buffers_used, copies, destroys, symbols, formats;
static const char* mesh_names[] = { "ash", "oak", "elm" };
static int fixture_error;
static Text* copy_text(Text* dest,const Text* src) { ++copies; *dest=*src; return dest; }
static Text* destroy_text(Text* dest) { ++destroys; dest->value=0; return dest; }
static char* buffer() { return buffers[buffers_used++%64]; }

#ifdef _MSC_VER
extern "C" void __fastcall run_stats(void*,void*,const Tree*,int,unsigned*,List*);
#ifdef FABLE_VERIFY_STAT_FORWARD
#pragma comment(linker,"/alternatename:@run_stats@24=?ProcessPrimitiveStats@CEngine@@UBEXABV?$map@KKU?$less@K@std@@V?$allocator@U?$pair@$$CBKK@std@@@2@@std@@W4EEnginePrimitiveStatIndex@@AAKAAV?$CArray@VCCharString@@@@@Z")
extern "C" void* fixture_renderer=&resource_manager;
#pragma comment(linker,"/alternatename:?GPPrimitiveRenderer@NEngineInternal@@3PAVCEnginePrimitiveRenderer@@A=_fixture_renderer")
#else
#pragma comment(linker,"/alternatename:@run_stats@24=?ProcessPrimitiveStats@CEnginePrimitiveRenderer@@QBEXABV?$map@KKU?$less@K@std@@V?$allocator@U?$pair@$$CBKK@std@@@2@@std@@W4EEnginePrimitiveStatIndex@@AAKAAV?$CArray@VCCharString@@@@@Z")
#endif
extern "C" Manager* fixture_manager=&resource_manager;
#pragma comment(linker,"/alternatename:?GPResourceManager@NEngineInternal@@3PAVCEngineResourceManager@@A=_fixture_manager")
#pragma comment(linker,"/alternatename:??0CCharString@@QAE@ABV0@@Z=@fixture_copy@12")
#pragma comment(linker,"/alternatename:??4CCharString@@QAEABV0@ABV0@@Z=@fixture_copy@12")
#pragma comment(linker,"/alternatename:??1CCharString@@QAE@XZ=@fixture_destroy@8")
#pragma comment(linker,"/alternatename:??$_Destroy@PAVCCharString@@@std@@YIXPAVCCharString@@0@Z=@fixture_destroy_range@8")
#pragma comment(linker,"/alternatename:?GetEntrySymbol@CBankFile@@QBE?AVCCharString@@K@Z=@fixture_symbol@16")
#pragma comment(linker,"/alternatename:?GFByteSizeToCharString@@YI?AVCCharString@@KJ@Z=@fixture_format@12")
#pragma comment(linker,"/alternatename:??H@YI?AVCCharString@@PBDABV0@@Z=@fixture_cat@12")
#pragma comment(linker,"/alternatename:??YCCharString@@QAEABV0@ABV0@@Z=@fixture_append@12")
// The stock per-unit verifier links only this selected object. The full caller
// fixture also links the retail-matched historical range-erase implementation.
#pragma comment(linker,"/alternatename:?erase@?$vector@VCCharString@@V?$allocator@VCCharString@@@std@@@std@@QAEPAVCCharString@@PAV3@0@Z=@fixture_erase@16")
extern "C" Text* __fastcall fixture_erase(List* list,void*,Text* first,Text* last) {
    Text* write=first;
    for (Text* read=last;read!=list->end;++read) copy_text(write++,read);
    for (Text* p=write;p!=list->end;++p) destroy_text(p);
    list->end=write;return first;
}
extern "C" Text* __fastcall fixture_copy(Text* dest,void*,const Text* src) { return copy_text(dest,src); }
extern "C" Text* __fastcall fixture_destroy(Text* dest,void*) { return destroy_text(dest); }
extern "C" void __fastcall fixture_destroy_range(Text* first,Text* last) {
    for (;first!=last;++first) destroy_text(first);
}
extern "C" Text* __fastcall fixture_symbol(Bank* obj,void*,Text* dest,unsigned index) {
    if (obj!=&bank || index>=3) { fixture_error=1; return dest; } ++symbols;
    dest->value=mesh_names[index]; return dest;
}
extern "C" Text* __fastcall fixture_format(Text* dest,unsigned size,int decimals) {
    if (decimals!=2) fixture_error=1; ++formats;
    char* out=buffer(); sprintf(out,"%u bytes",size); dest->value=out; return dest;
}
extern "C" Text* __fastcall fixture_cat(Text* dest,const char* prefix,const Text* arg) {
    char* out=buffer(); sprintf(out,"%s%s",prefix,arg->value);dest->value=out;return dest;
}
extern "C" Text* __fastcall fixture_append(Text* dest,void*,const Text* arg) {
    char* out=buffer(); sprintf(out,"%s%s",dest->value,arg->value);dest->value=out;return dest;
}
#else
#define FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE
#define FABLE_RETAIL_STLP_UNINIT_COPY_FORCEINLINE
#define FABLE_RETAIL_PRIMITIVE_STAT_NAMES
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_CARRAY_PUSHBACK
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CENGINECOMPONENT
#define FABLE_RETAIL_CENGINEPRIMITIVERENDERER
#define FABLE_RETAIL_CENGINERESOURCEMANAGER
#define FABLE_RETAIL_CMESHDATABANK
#define FABLE_RETAIL_CMESHDATABANK_BASES
#define FABLE_RETAIL_CMESHDATABANKENTRY
#define FABLE_RETAIL_CBANKFILE
#define FABLE_RETAIL_CBANKFILE_ENTRYQUERY
#define FABLE_RETAIL_CBANKFILE_ENTRYSYMBOL
#define FABLE_RETAIL_CBANKFILE_PEEKENTRYUPDATEDATA
#define FABLE_RETAIL_CBANKFILEENTRYUPDATEDATA_RETAIL
#define FABLE_RETAIL_CBANKFILE_UPDATE_PASS27
#define FABLE_RETAIL_CGRAPHICDATABANK_BANKFILE
#include "fable_string.h"
#include "engine/EIndexBufferPool.h"
#include "engine/EVertexBufferPool.h"
#include "engine/EShaderBankNo.h"
#include "engine/EEnginePrimitiveStatIndex.h"
#include "engine/EGraphicBankNo.h"
#include "stlport/fable_map.h"
#include "engine/CArray.h"
#include "engine/CBankFileEntryUpdateData.h"
#include "engine/CGraphicDataBank.h"
#include "engine/C3DMeshInfo.h"
#include "engine/CEngineResourceManager.h"
#include "engine/NEngineInternal.h"
#include "engine/CEnginePrimitiveRenderer.h"


namespace std {
template<> void FABLE_FASTCALL _Destroy<CCharString*>(CCharString* first,CCharString* end) {
    while(first!=end) { first->~CCharString(); ++first; }
}
}
namespace NEngineInternal {
CEngineResourceManager* GPResourceManager=reinterpret_cast<CEngineResourceManager*>(&resource_manager);
}
CCharString::CCharString(const char* value,long) { reinterpret_cast<Text*>(this)->value=value; }
CCharString::CCharString(const CCharString& src) { copy_text(reinterpret_cast<Text*>(this),reinterpret_cast<const Text*>(&src)); }
CCharString::~CCharString() { destroy_text(reinterpret_cast<Text*>(this)); }
const CCharString& CCharString::operator=(const CCharString& src) {
    copy_text(reinterpret_cast<Text*>(this),reinterpret_cast<const Text*>(&src));return *this;
}
const CCharString& CCharString::operator+=(const CCharString& src) {
    Text* dest=reinterpret_cast<Text*>(this);char* out=buffer();
    sprintf(out,"%s%s",dest->value,reinterpret_cast<const Text*>(&src)->value);dest->value=out;return *this;
}
CCharString FABLE_FASTCALL operator+(const char* prefix,const CCharString& arg) {
    char* out=buffer();sprintf(out,"%s%s",prefix,reinterpret_cast<const Text*>(&arg)->value);
    return CCharString(out);
}
CCharString FABLE_FASTCALL GFByteSizeToCharString(unsigned long size,long decimals) {
    if(decimals!=2)fixture_error=1;++formats;char* out=buffer();sprintf(out,"%lu bytes",size);return CCharString(out);
}
CCharString CBankFile::GetEntrySymbol(unsigned long index) const {
    if (reinterpret_cast<const Bank*>(this)!=&bank || index>=3) {fixture_error=1;return CCharString("");}
    ++symbols;return CCharString(mesh_names[index]);
}
static void run_stats(void*,void*,const Tree* tree,int index,unsigned* sum,List* names) {
    typedef std::map<unsigned long,unsigned long> Map;
    const CEnginePrimitiveRenderer* renderer=reinterpret_cast<const CEnginePrimitiveRenderer*>(&resource_manager);
    renderer->ProcessPrimitiveStats(*reinterpret_cast<const Map*>(tree),static_cast<EEnginePrimitiveStatIndex>(index),
        *reinterpret_cast<unsigned long*>(sum),*reinterpret_cast<CArray<CCharString>*>(names));
}
#endif

int main() {
    Text names[3]={{"leaf"},{"sky"},{"stone"}}; Entry entry[3];Entry* entry_ptrs[3];
    Mesh meshes[3]; resource_manager.graphic=&bank; bank.entries=entry_ptrs;
    for (unsigned i=0;i<3;++i) {
        entry[i].filenames=names+i;entry_ptrs[i]=entry+i;meshes[i].bank=&bank;meshes[i].index=i;
    }
    unsigned cases=0;
    for (int index=0; index<=3; ++index) for (int count=0;count<=3;++count) for (int cap=0;cap<=4;cap+=2) {
        TreeNode header={0}, nodes[3]={{0}}; Tree tree={&header};
        header.parent=count?&nodes[0]:0;header.left=count?&nodes[0]:&header;header.right=count?&nodes[count-1]:&header;
        unsigned sum=0,want=0; List out;out.first=cap?(Text*)malloc(cap*sizeof(Text)):0;
        out.limit=cap?out.first+cap:0;out.end=out.first;
        if (cap) {out.first[0].value="old";++out.end;}
        for (int i=0;i<count;++i) {
            nodes[i].parent=i?nodes+i-1:&header;nodes[i].right=(i+1<count)?nodes+i+1:0;
            nodes[i].key=(index<2)?(unsigned)(meshes+i):i;
            nodes[i].value=i==1?0xfffffff0u:(unsigned)(50+i);
            want+=nodes[i].value;
        }
        copies=destroys=symbols=formats=buffers_used=0;fixture_error=0;
        run_stats(0,0,&tree,index,&sum,&out);
        if(fixture_error || sum!=want || (out.first?(out.end-out.first):0)!=(index<3?count:0) ||
           symbols!=(index<2?(unsigned)count:0) || formats!=(index==2?(unsigned)count:0)) {
            printf("case %d/%d/%d error %d sum %x expected %x names %d symbols %u formats %u\n",index,count,cap,fixture_error,sum,want,out.first?(out.end-out.first):0,symbols,formats); return 1; }
        for (int i=0;i<count && index<3;++i) {
            char expected[80];
            if(index==2) sprintf(expected,"%s -> %u bytes",names[i].value,nodes[i].value);
            else strcpy(expected,mesh_names[i]);
            if(strcmp(out.first[i].value,expected)) return 2;
        }
        if(cap && !destroys) return 3;
        free(out.first); ++cases;
    }
    printf("00b33390_TEST PASS (%u map and capacity cases)\n",cases);
    return 0;
}
