// Behaviour test for 0x0054E6F0 NUISystem::CViewport::Draw (C32X port of Codex pass 32 test). It links the row object and calls Draw
// directly (a qualified, non-virtual call). The port replaces the Codex linker symbol aliases with plain definitions: the
// CUIScreenUnitConverter statics, host models of SetIsUsingRelativeCoords 0x004299A8 and CManager::GetInstance 0x0041E5F2 (returns
// the fixture manager). The 4,096 scenarios and their checks are Codex's.
#define FABLE_TEST_LINK_SUBJECT
#define FABLE_RETAIL_VIEWPORT_DRAW_PASS32
#define FABLE_RETAIL_CUISCREENUNITCONVERTER_SETISUSINGRELATIVECOORDS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_C2DBOXF
#define FABLE_RETAIL_C2DBOXF_CORNERS
#define FABLE_RETAIL_C2DBOXF_EXTENTS
#define FABLE_RETAIL_C2DBOXF_COPY
#define FABLE_RETAIL_CUIDEF
#define FABLE_RETAIL_CMANAGER
#define FABLE_RETAIL_CRGBCOLOUR
#define FABLE_RETAIL_CIENGINE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CENGINEPRIMITIVE_ID_CTOR
#define FABLE_RETAIL_CUISCREENUNITCONVERTER_ORIGINAL_DIMENSIONS
#define FABLE_RETAIL_CCOUNTEDPOINTER_CGRAPHICDATABANK_RELEASEDATA_SIZE_BODY
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#include "engine/CCountedPointer.h"
class CGraphicDataBank;
#ifdef _MSC_VER
#pragma optimize("s",on)
#endif
template<> inline CCountedPointer<CGraphicDataBank>::~CCountedPointer() { ReleaseData(); }
#include "engine/NUISystem_CUIScreenUnitConverter.h"
#ifdef _MSC_VER
#pragma optimize("",on)
#endif
#include "engine/CDefPointer.h"
#include "engine/NUISystem_CUIDef.h"
#include "engine/NUISystem_CViewport.h"
#include "engine/NUISystem_CManager.h"
#include "engine/NUISystem_CUIScreenUnitConverter.h"
#include "engine/CIEngine.h"
#include "engine/EEnginePrimitiveType.h"
#include "engine/EEngineInterpolationSet.h"
#include "engine/CEnginePrimitive2DViewport.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
// Fixtures (C32X port: plain definitions in place of Codex's linker symbol aliases).
static unsigned manager[160];
static void* fixtureManager=manager;
static bool fixtureRelative;
static float fixtureWidth,fixtureHeight,fixtureDefaultWidth,fixtureDefaultHeight;
bool NUISystem::CUIScreenUnitConverter::IsUsingRelativeCoords;
float NUISystem::CUIScreenUnitConverter::BackBufferWidth=1366.f;
float NUISystem::CUIScreenUnitConverter::BackBufferHeight=768.f;
float NUISystem::CUIScreenUnitConverter::DefaultBackBufferWidth=1024.f;
float NUISystem::CUIScreenUnitConverter::DefaultBackBufferHeight=600.f;
// Host model of 0x004299A8 SetIsUsingRelativeCoords (stores the flag).
void __fastcall NUISystem::CUIScreenUnitConverter::SetIsUsingRelativeCoords(bool relative) {IsUsingRelativeCoords=relative;}
// Host model of 0x0041E5F2 CManager::GetInstance: the fixture manager (the singleton already exists).
NUISystem::CManager* __fastcall NUISystem::CManager::GetInstance() {return reinterpret_cast<NUISystem::CManager*>(manager);}
template<class T> static T& field(void* base,unsigned offset) {
    return *reinterpret_cast<T*>(static_cast<char*>(base)+offset);
}
static void* view;static void* engine;static void* bank;static void* incoming;static void* children[6];
static unsigned flags,id,normalCount,fakeCount,drawn,eligible,deletes,primitives;
static unsigned tableCalls,traceCount;static char trace[24],expected[24];
static long suppliedLayer;static unsigned graphicIndex;static long* childIndex;
static C2DVector pos,zoom,size;
static void require(bool ok,unsigned step) {
    if(!ok){printf("case %u, step %u, trace %s\n",id,step,trace);exit(1);}
}
static void event(char ch) {trace[traceCount++]=ch;trace[traceCount]=0;}
static bool __fastcall Independent(void* self,void*) {require(self==view,1);event('I');return (flags&1)!=0;}
static bool __fastcall IndependentLayer(void* self,void*) {require(self==view,2);event('L');return (flags&2)!=0;}
static long __fastcall Layer(void* self,void*,long layer) {
    require(self==fixtureManager && layer==(-3+((flags&3)?0:suppliedLayer)),3);
    event('G');++tableCalls;return 9;
}
static void __fastcall Deleted(void* item){require(item==bank,4);++deletes;}
static void primitive(void* self,void* handle,const CEnginePrimitive2DViewport& p,unsigned mode) {
    require(self==engine && mode==0x40 && static_cast<int>(p.Type)==33 && static_cast<int>(p.InterpolationSet)==0,5);
    require(static_cast<int>(p.Layer)==9 && p.Viewport.TLX==0 && p.Viewport.TLY==0,6);
    require(p.Viewport.BRX==(fixtureRelative?fixtureWidth:fixtureDefaultWidth) &&
            p.Viewport.BRY==(fixtureRelative?fixtureHeight:fixtureDefaultHeight),7);
    require(p.AlphaMaskClipBox.TLX==pos.X && p.AlphaMaskClipBox.TLY==pos.Y &&
            p.AlphaMaskClipBox.BRX==pos.X+size.X*zoom.X && p.AlphaMaskClipBox.BRY==pos.Y+size.Y*zoom.Y,8);
    require(p.AlphaMaskBank==(flags&16?bank:0) && p.AlphaMaskBankIndex==graphicIndex,9);
    require(p.HorizontalFOV==.125f && !p.Use2DFOV && p.VerticalFOV==0 && p.FilterMask && !p.MaskObjectsOutsideAlphaMask,10);
    require(!p.ThemeChannelDesc.ChannelIndex0 && !p.ThemeChannelDesc.ChannelIndex1 && !p.ThemeChannelDesc.ChannelBlendFactor,11);
    ++primitives;
}
static void __fastcall SetChild(void* self,void*,void* handle,unsigned index,const CEnginePrimitive2DViewport& p,unsigned mode) {
    require(handle==incoming && index==17,12);event('C');primitive(self,handle,p,mode);
}
static void __fastcall SetPersistent(void* self,void*,void* handle,const CEnginePrimitive2DViewport& p,unsigned mode) {
    require(handle==static_cast<char*>(view)+0x15c && !incoming,13);event('P');primitive(self,handle,p,mode);
}
static unsigned indexOf(void* self) {
    unsigned i=0;while(i<6 && children[i]!=self)++i;require(i<6,14);return i;
}
static bool __fastcall IsDrawFromViewport(void* self,void*) {
    unsigned i=indexOf(self);require(i>=3,15);event('x'+char(i-3));++eligible;return (flags&(32u<<(i-3)))!=0;
}
static void __fastcall DrawChild(void* self,void*,void* suppliedEngine,void* handle,long layer,long* index,void* parent) {
    require(suppliedEngine==engine && !parent && !layer && handle==static_cast<char*>(view)+0x15c && *index==long(drawn),16);
    if(childIndex) require(index==childIndex,17);
    childIndex=index;event('a'+char(indexOf(self)));++*index;++drawn;
}
template<class T> static void installVector(void* base,unsigned off,T* first,unsigned n) {
    field<void*>(base,off)=first;field<void*>(base,off+4)=first+n;field<void*>(base,off+8)=first+n;
}
struct Counted {void* child;void* info;};
int main() {
    unsigned state[150]={0}, eng[40]={0}, objs[6][8]={0},dummyBank[2]={0},handle[2]={0};
    void* viewTable[140]={0},*engineTable[32]={0},*managerTable[42]={0},*childTable[110]={0};
    view=state;engine=eng;bank=dummyBank;fixtureManager=manager;
    field<void*>(state,0)=viewTable; field<void*>(eng,0)=engineTable;field<void*>(manager,0)=managerTable;
    viewTable[101]=(void*)Independent;viewTable[104]=(void*)IndependentLayer;
    engineTable[23]=(void*)SetPersistent;engineTable[28]=(void*)SetChild;managerTable[36]=(void*)Layer;
    childTable[2]=(void*)DrawChild;childTable[105]=(void*)IsDrawFromViewport;
    Counted normal[3];void* fake[3];
    for(unsigned j=0;j<6;++j) {
        children[j]=objs[j];field<void*>(objs[j],0)=childTable;
        if(j<3){normal[j].child=children[j];normal[j].info=0;} else fake[j-3]=children[j];
    }
    for(flags=0;flags<256;++flags) for(normalCount=0;normalCount<=3;++normalCount) for(fakeCount=0;fakeCount<=3;++fakeCount) {
        installVector(state,0xb0,normal,normalCount);installVector(state,0x164,fake,fakeCount);
        pos=C2DVector(flags&1?-3.25f:12.5f,flags&2?7.5f:-9.f);
        zoom=C2DVector(flags&1?1.5f:-.5f,flags&2?0.f:2.f);size=C2DVector(6.f,13.5f);
        field<C2DVector>(state,0xf8)=pos;field<C2DVector>(state,0x108)=zoom;field<C2DVector>(state,0xcc)=size;
        field<char>(state,0x12f)=-3;field<unsigned>(state,0x170)=graphicIndex=id+23;
        fixtureRelative=(flags&4)!=0;fixtureWidth=1366;fixtureHeight=768;fixtureDefaultWidth=1024;fixtureDefaultHeight=600;
        NUISystem::CUIScreenUnitConverter::SetIsUsingRelativeCoords(fixtureRelative);
        incoming=(flags&8)?handle:0;suppliedLayer=flags&4?-8:15;
        unsigned initialRef=fakeCount+2;CCPPointerInfo ref(initialRef,Deleted,bank);
        field<void*>(manager,0x10)=flags&16?bank:0;field<void*>(manager,0x14)=flags&16?&ref:0;
        char* cursor=expected;*cursor++='I';*cursor++='L';*cursor++='G';*cursor++=incoming?'C':'P';
        for(unsigned k=0;k<normalCount;++k)*cursor++='a'+char(k);
        for(unsigned k=0;k<fakeCount;++k){*cursor++='x'+char(k);if(flags&(32u<<k))*cursor++='d'+char(k);}
        *cursor=0;traceCount=drawn=eligible=0;trace[0]=0;childIndex=0;long index=17;
        reinterpret_cast<NUISystem::CViewport*>(view)->NUISystem::CViewport::Draw(*reinterpret_cast<CIEngine*>(engine),
            reinterpret_cast<CEnginePrimitiveHandle*>(incoming),suppliedLayer,&index,reinterpret_cast<NUISystem::CComponent*>(flags&4?eng:0));
        require(!strcmp(expected,trace) && eligible==fakeCount && ref.RefCount==initialRef,18);
        require(index==(incoming?18:17),19);++id;
    }
    require(!deletes && primitives==id && tableCalls==id,20);
    printf("%u viewport scenarios, %u primitives\n0054e6f0_TEST PASS\n",id,primitives);return 0;
}