#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CPLAYERGUI
#define FABLE_RETAIL_CPLAYERGUI_CTOR
#define FABLE_RETAIL_CPLAYERGUI_GRAPHICBANK
#define FABLE_RETAIL_CPLAYERGUI_QUEST_DRAW
#define FABLE_RETAIL_CPLAYERGUI_PEEKGUIDEF
#define FABLE_RETAIL_CGRAPHICDATABANK_GRAPHICSIZE
#define FABLE_RETAIL_CENGINEPRIMITIVE2DSPRITE_ENUM_CTORS
#define FABLE_RETAIL_CIENGINE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CENGINEPRIMITIVE_ID_CTOR
#define FABLE_RETAIL_CDRAWQUESTINFO_CTOR_PASS23
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_EQUAL_RAW_ITEM_FIRST
#ifndef FABLE_QUEST_BAR_LINK_POINTER_OWNER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_EQUAL_RAW_ITEM_FIRST_BODY
#endif
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_C2DBOXF
#define FABLE_RETAIL_C2DBOXF_COPY
#define FABLE_RETAIL_C2DBOXF_EXTENTS
#define FABLE_RETAIL_C2DBOXF_CORNERS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGPLAYERCREATURE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CPLAYERMANAGER
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_PLAYERMANAGER
#define FABLE_RETAIL_CMAINGAMECOMPONENT_GETPLAYERMANAGER
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_BITSET_TEST_DECL
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_ONE_DECL
#include "fable_compiler.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThingPlayerCreature.h"
#include "engine/CTCTargetingBase.h"
#include "engine/NPlayerGui_CDrawQuestInfo.h"
#include "engine/CPlayerGui.h"
#include "engine/CPlayerGuiDef.h"
#include "engine/CGraphicDataBank.h"
#include "engine/CEnginePrimitive2DSprite.h"
#include "engine/CEnginePrimitivePrepareInfo.h"
#include "engine/CIEngine.h"
#include "engine/CMainGameComponent.h"
#include "engine/CPlayerManager.h"
#include "engine/CPlayer.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <new>

namespace {
void Validate(bool ok,int line) { if (!ok) { printf("Quest bar check at %d\n",line); exit(1); } }
#define CHECK(x) Validate((x),__LINE__)
template<class T> union Storage {
    double align;
    unsigned char bytes[sizeof(T)];
    T& get() { return *reinterpret_cast<T*>(bytes); }
};
Storage<CPlayerGui> gui; Storage<CPlayerGuiDef> definition; Storage<CMainGameComponent> game;
Storage<CThingPlayerCreature> hero; Storage<CThingPhysical> watched;
Storage<CIEngine> engine; Storage<CGraphicDataBank> bank; Storage<CTCTargetingBase> targeting;
unsigned long player[16],manager[16],primitive[12];
void* engineTable[24]; void* bankTable[25]; void* targetTable[34];
std::pair<ETCInterfaceType,CTCBase*> entry;
template<class M> void Bind(void** address,M method) { CHECK(sizeof method==sizeof(void*)); memcpy(address,&method,sizeof method); }
void Store(unsigned char* dst,unsigned offset,const void* pointer) { memcpy(dst+offset,&pointer,sizeof pointer); }
void* Read(const void* src,unsigned offset) { void* p; memcpy(&p,static_cast<const unsigned char*>(src)+offset,sizeof p); return p; }
struct Record { unsigned slot,graphic,layer; float x,y,width,height; CRGBColour colour; };
Record records[6];
unsigned int sprites, queries, bankOrder[6];
CEnginePrimitiveHandle* handles;
bool target;
int invalid;
struct Calls {
    unsigned long Width(unsigned long id) const {
        CHECK(this==(const void*)bank.bytes && queries<6); bankOrder[queries++]=id*10+1; return id==5?12:id==6?16:8;
    }
    unsigned long Height(unsigned long id) const {
        CHECK(this==(const void*)bank.bytes && queries<6); bankOrder[queries++]=id*10+2; return id==5?24:id==6?40:4;
    }
    CThing* Target() const {
        CHECK(this==(const void*)targeting.bytes);
        return target?reinterpret_cast<CThing*>(watched.bytes):0;
    }
    void Submit(CEnginePrimitiveHandle& handle,const CEnginePrimitive& primitive,unsigned long flags) {
        CHECK(this==(const void*)engine.bytes && flags==0xc0 && sprites<6);
        const CEnginePrimitive2DSprite& sprite=static_cast<const CEnginePrimitive2DSprite&>(primitive);
        Record& rec=records[sprites++];
        rec.slot=&handle-handles; rec.graphic=sprite.BankIndex; rec.layer=sprite.Layer; rec.colour=sprite.Colour;
        rec.x=sprite.ClipBox.TLX; rec.y=sprite.ClipBox.TLY;
        rec.width=sprite.ClipBox.BRX-rec.x; rec.height=sprite.ClipBox.BRY-rec.y;
    }
};
CCountedPointer<CPlayerGui> GuiSlot() {
    CCountedPointer<CPlayerGui> slot; slot.Data=&gui.get(); return slot;
}
}
template<> CCountedPointer<CPlayerGui> CTBaseSingletonNoDefaultAlloc<CPlayerGui>::PClass=GuiSlot();
CMainGameComponent* CMainGameComponent::PMainGameComponent=&game.get();
const float DELTA_NOTIONAL_ZERO=0.0001f;
CBaseClass::CBaseClass() {}
CBaseClass::~CBaseClass() {}
CBaseIntelligentPointer::CBaseIntelligentPointer():PData(0) {}
CBaseIntelligentPointer::~CBaseIntelligentPointer() {}
CBaseObject* CBaseIntelligentPointer::GetPItem() const { return reinterpret_cast<CBaseObject*>(PData); }
void CBaseIntelligentPointer::SetPItem(CBaseObject* p) { PData=reinterpret_cast<CBaseObjectPointer*>(p); }
const CPlayerGuiDef& __fastcall CPlayerGui::PeekGuiDef() { return definition.get(); }
CPlayer& CPlayerManager::GetMainPlayer() { CHECK(this==(const void*)manager); return *reinterpret_cast<CPlayer*>(player); }
CThingPlayerCreature* CPlayer::GetPControlledCreature() const { CHECK(this==(const void*)player); return invalid==4 ? 0 : &hero.get(); }
template<class T> bool FABLE_FASTCALL IS_THING_ALIVE(const T& thing);
template<> bool FABLE_FASTCALL IS_THING_ALIVE(const CIntelligentPointer<const CThingPhysical>& thing) {
    const CThingPhysical* p=thing.Get(); return p && !p->IsDead();
}
#ifndef FABLE_QUEST_BAR_LINK_POINTER_OWNER
template bool FABLE_FASTCALL operator==(const CBaseObject*,const CIntelligentPointer<const CThingPhysical>&);
#endif
template<size_t N> bool std::bitset<N>::test(size_t bit) const
{
    CHECK(N==274 && bit==TCI_TARGETING && this==(const void*)(hero.bytes+0x20));
    return true;
}
template bool std::bitset<274>::test(size_t) const;
template<> void std::vector<CEnginePrimitiveHandle>::resize(size_type count) {
    CHECK(count==6);
    if(size()==count) return;
    CHECK(empty());
    _M_start=_M_end_of_storage.allocate(count);_M_end_of_storage._M_data=_M_start+count;
    for(_M_finish=_M_start;_M_finish!=_M_end_of_storage._M_data;++_M_finish) new (_M_finish) CEnginePrimitiveHandle();
}
typedef NPlayerGui::CDrawQuestInfo Quest;
Quest::CQuestInfoElement::CQuestInfoElement(float scale):ID(0),ScriptID(0),Scale(scale) {}
bool Quest::CQuestInfoElement::Update() { abort(); }
void Quest::CQuestInfoElement::Clear() { abort(); }
Quest::CQuestInfoElementBar::CQuestInfoElementBar(float minValue,float maxValue,const CRGBColour& colour,const CRGBColour& fade,long g1,long g2,float scale)
 : CQuestInfoElement(scale), Value(0), MaxValue(maxValue), MinValue(minValue),Colour(colour),FadeColour(fade),Graphic1(g1),Graphic2(g2),ThingValid(false) {}
bool Quest::CQuestInfoElementBar::Update() { abort(); }
Quest::EElementType Quest::CQuestInfoElementBar::GetType() const { return Quest::QUEST_INFO_ELEMENT_BAR; }
CEnginePrimitive2DSprite::CEnginePrimitive2DSprite(unsigned __int64 id,const C2DBoxF&b,EEngine2DLayer layer,unsigned long bank,unsigned long frame,EEnginePrimitiveBlendMode blend,EEngineInterpolationSet interp,float sa,float ea,unsigned char a,unsigned char r,unsigned char g,unsigned char blue,unsigned long flags,const C2DVector&u,const C2DVector&v)
 :CEnginePrimitive((EEnginePrimitiveType)34,id,interp),ClipBox(b),Layer(layer),BankIndex(bank),Frame(frame),StartAngle(sa),EndAngle(ea),BlendMode(blend),Colour(r,g,blue,a),ClipBoxIsPos(false),Flags(flags),Texture(0),UVOffsetsStart(u),UVOffsetsEnd(v){CHECK(id==0);}

namespace {
void Near(float a,float b) { CHECK(fabs(a-b)<0.00015f); }
void Box(unsigned int& n,unsigned slot,unsigned graphic,unsigned layer,float x,float y,float w,float h) {
    CHECK(n<sprites);
    const Record& rec=records[n++];
    CHECK(rec.slot==slot && rec.graphic==graphic && rec.layer==layer);
    Near(rec.x,x); Near(rec.y,y); Near(rec.width,w); Near(rec.height,h);
}
void Run(bool first,bool second,float scale,float value,float opacity,bool targeted,int bad,long definitionWidth=80)
{
    invalid=bad; target=targeted; sprites=queries=0;
    memcpy(gui.bytes+0x2a0,&opacity,sizeof opacity);
    definition.get().QuestInfoGraphicWidth=definitionWidth;
    Quest::CQuestInfoElementBar bar(2,6,CRGBColour(80,120,160,200),CRGBColour(16,32,48,64),first?5:0,second?6:0,scale);
    bar.Value=value;
    bar.ThingValid=bad>=1 && bad<=3;
    bar.PThing.SetPItem(bad==1?0:reinterpret_cast<CBaseObject*>(watched.bytes));
    watched.bytes[0x91]=bad==2?1:bad==3?0x20:0;
    hero.bytes[0x91]=bad==5;
    bar.PrimitiveHandles.resize(6); handles=&bar.PrimitiveHandles[0];
    primitive[1]=2; Store(reinterpret_cast<unsigned char*>(handles+5),4,primitive);
    CEnginePrimitivePrepareInfo info; info.Engine=&engine.get();
    const float result=bar.DrawAt(C2DVector(100,200),info);
    if (bad) { CHECK(result==0 && sprites==0 && queries==0); return; }
    const float firstW=first?12.0f:0.0f, firstH=first?24.0f:0.0f;
    Near(result,(second?40.0f:first?24.0f:4.0f)*scale+2.0f);
    const float percent=value/4.0f;
    const float left=100+(float)floor(firstW*scale);
    const float available=definitionWidth-6-(first?(float)floor(firstW*scale):0)-(second?(float)floor(16*scale):0);
    const float middle=available-16;
    unsigned int n=0;
    if(first) {
        const float w=firstW*(target?1.2f:1.0f), h=firstH*(target?1.2f:1.0f);
        Box(n,0,5,target?73:74,100-(target?w*0.1f:0),200-(target?h*0.1f:0),(float)floor(w*scale),(float)floor(h*scale));
    }
    if(second) Box(n,1,6,74,left+available,200,(float)floor(16*scale),(float)floor(firstH*scale));
    const float h=(float)floor(4*scale);
    Box(n,2,1,74,left,200,8,h);
    if(middle>DELTA_NOTIONAL_ZERO) Box(n,3,2,74,left+8,200,middle,h);
    Box(n,4,3,74,left+available-8,200,8,h);
    const bool filled=percent>DELTA_NOTIONAL_ZERO;
    if(filled) {
        Box(n,5,4,73,left+4,200,(available-8)*percent,4*scale);
        const CRGBColour& c=records[n-1].colour;
        CHECK(c.R==(unsigned char)(80*percent+16*(1-percent)) && c.G==(unsigned char)(120*percent+32*(1-percent))
           && c.B==(unsigned char)(160*percent+48*(1-percent)) && c.A==(unsigned char)((unsigned char)(200*percent+64*(1-percent))*opacity));
    }
    CHECK(n==sprites && Read(handles+5,4)==(filled?(void*)primitive:0) && primitive[1]==(filled?2u:1u));
    for(unsigned int i=0;i<sprites-(filled?1u:0u);++i) {
        const CRGBColour& c=records[i].colour;
        CHECK(c.A==(unsigned char)(255*opacity) && c.R==255 && c.G==255 && c.B==255);
    }
    CHECK(queries==2+2*(first?1:0)+2*(second?1:0) && bankOrder[0]==11 && bankOrder[1]==12);
    n=2;
    if(first) { CHECK(bankOrder[n++]==51); CHECK(bankOrder[n++]==52); }
    if(second) { CHECK(bankOrder[n++]==61); CHECK(bankOrder[n++]==62); }
}
}
int main()
{
    Bind(engineTable+23,&Calls::Submit); Bind(bankTable+23,&Calls::Width); Bind(bankTable+24,&Calls::Height); Bind(targetTable+33,&Calls::Target);
    Store(engine.bytes,0,engineTable); Store(bank.bytes,0,bankTable); Store(targeting.bytes,0,targetTable);
    Store(gui.bytes,0x14,bank.bytes); Store(game.bytes,0x1c,manager);
    entry.first=TCI_TARGETING; entry.second=reinterpret_cast<CTCBase*>(targeting.bytes);
    Store(hero.bytes,0x44,&entry); Store(hero.bytes,0x48,&entry+1); Store(hero.bytes,0x4c,&entry+1);
    definition.get().HeroSprintBarLeftGraphic=1; definition.get().HeroSprintBarMiddleGraphic=2;
    definition.get().HeroSprintBarRightGraphic=3; definition.get().HeroSprintBarInnerGraphic=4;
    unsigned int cases=0;
    const float scales[]={0.5f,1.0f,2.0f}, values[]={-2.0f,0.0f,1.0f,4.0f}, alphas[]={0.0f,0.5f,1.0f};
    for(int a=0;a<2;++a) for(int b=0;b<2;++b) for(int c=0;c<3;++c) for(int d=0;d<4;++d)
        for(int e=0;e<3;++e) for(int f=0;f<2;++f) { Run(a!=0,b!=0,scales[c],values[d],alphas[e],f!=0,0); ++cases; }
    for(int invalid=1;invalid<=5;++invalid) { Run(true,true,1,1,1,true,invalid); ++cases; }
    for(int a=0;a<2;++a) for(int b=0;b<2;++b) for(int d=-1;d<=1;++d) for(int e=0;e<2;++e) {
        Run(a!=0,b!=0,1,e?1.0f:0.0f,1,false,0,22+(a?12:0)+(b?16:0)+d); ++cases;
    }
    Run(false,false,1,1,1,false,0,13); ++cases;
    printf("0064fdb4_TEST PASS (%u cases)\n",cases);
    return 0;
}
