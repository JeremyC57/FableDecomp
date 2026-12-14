#ifdef FABLE_TEST_WITH_BAR_OWNERS
#define FABLE_TEST_LINK_SUBJECT
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cmath>
#include <cassert>
#include <memory>

#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_C2DBOXF
#define FABLE_RETAIL_C2DBOXF_COPY
#define FABLE_RETAIL_CENGINEPRIMITIVE_ID_CTOR
#define FABLE_RETAIL_CENGINEPRIMITIVE2DSPRITE_ENUM_CTORS
#define FABLE_RETAIL_CRGBCOLOUR
class CDataInputStream;
#include "engine/CEnginePrimitive2DSprite.h"

class CPlayerGuiDef { public: unsigned char data[0x900]; };
static CPlayerGuiDef guiDefinition;
class CDefClassBase {};
template<class T> class CDefPointer {public:
    T* ptr;
    CDefPointer():ptr(0){}
    CDefPointer(const CDefPointer& rhs):ptr(rhs.ptr){if(ptr)++reinterpret_cast<unsigned*>(const_cast<void*>(static_cast<const void*>(ptr)))[1];}
    ~CDefPointer(){if(ptr)--reinterpret_cast<unsigned*>(const_cast<void*>(static_cast<const void*>(ptr)))[1];}
};
class CPlayerGui {
public:
    unsigned char data[0x320];
    static CDefPointer<const CPlayerGuiDef> PGuiDef;
};
CDefPointer<const CPlayerGuiDef> CPlayerGui::PGuiDef;
static CPlayerGui gui;
template<class T> class CCountedPointer { public: T* data; void* count; };
static unsigned strings,lookups;
CPlayerGuiDef* g_playerGuiDef=&guiDefinition;
struct InitGuard { void* slot; InitGuard(int*,int); ~InitGuard(); };
InitGuard::InitGuard(int* p,int n):slot(p){assert(n==-1&&!strcmp(reinterpret_cast<const char*>(p),"PLAYER_GUI_PC"));++strings;}
InitGuard::~InitGuard(){assert(strings==1);--strings;}
struct Builder {Builder* Build();};
static Builder builder;
Builder* Builder::Build(){assert(this==&builder);return this;}
Builder* __stdcall AcquireBuilder(InitGuard* guard,CPlayerGuiDef** out) {
    assert(strings==1 && guard->slot!=0 && out==&g_playerGuiDef);++lookups;
    *out=&guiDefinition;++reinterpret_cast<unsigned*>(&guiDefinition)[1];return &builder;
}
template<class T> class CTBaseSingletonNoDefaultAlloc {
    static CCountedPointer<T> PClass;
};
template<> CCountedPointer<CPlayerGui> CTBaseSingletonNoDefaultAlloc<CPlayerGui>::PClass={&gui,0};
extern const float DELTA_NOTIONAL_ZERO=0.0001f;

class CBaseClass {public:CBaseClass();virtual ~CBaseClass();};
CBaseClass::CBaseClass(){}
CBaseClass::~CBaseClass(){}
class CEnginePrimitiveHandle:public CBaseClass {public: long value;virtual ~CEnginePrimitiveHandle();};

static CEnginePrimitiveHandle handles[9];
static unsigned grew,shrank;
namespace std {
template<class T,class Allocator> class vector {
public:
    T* first;T* last;T* end;
    T* erase(T*,T*);
    void _M_fill_insert(T*,unsigned,const T&);
};
template<> void vector<CEnginePrimitiveHandle,allocator<CEnginePrimitiveHandle> >::_M_fill_insert(CEnginePrimitiveHandle* p,unsigned count,const CEnginePrimitiveHandle& proto){
    assert(first==handles&&p==last&&unsigned(last-first)+count==6&&proto.value==0);grew++;
    while(count--)last++->value=0;
}
template<> CEnginePrimitiveHandle* vector<CEnginePrimitiveHandle,allocator<CEnginePrimitiveHandle> >::erase(CEnginePrimitiveHandle* at,CEnginePrimitiveHandle* until){
    assert(first==handles&&until==last&&at==handles+6);shrank++;last=at;return at;
}
}

struct Service { void** table; };
class CEnginePrimitivePrepareInfo {public:char interpolation[0x34];Service* engine;};
namespace NPlayerGui { class CDrawQuestInfo {public: class CQuestInfoElementMiniGameBar {
public:
    virtual float DrawAt(const C2DVector&,const CEnginePrimitivePrepareInfo&);
    long ID,script;float scale;
    std::vector<CEnginePrimitiveHandle,std::allocator<CEnginePrimitiveHandle> > handles;
    int type; float fraction; CRGBColour colour,fade; bool updatable; long graphic; void* extra[3];
}; }; }
typedef NPlayerGui::CDrawQuestInfo::CQuestInfoElementMiniGameBar Bar;
static unsigned long objectWords[sizeof(Bar)/4];
static unsigned long quest[32];
static void* bankTable[23];static Service bank={bankTable};
static void* engineTable[24];static Service engine={engineTable};
static int query[8];static unsigned queries, draws;
struct Observation {long handle,graphic,layer,flags;bool pos;float x,y,right,bottom;unsigned char r,g,b,a;};
static Observation observed[6];
static unsigned long __fastcall width(Service* self,void*,unsigned long id,unsigned long frame) {
    assert(self==&bank&&frame==0&&queries<8);query[queries++]=id*10+1;return id==5?12:8;
}
static unsigned long __fastcall height(Service* self,void*,unsigned long id,unsigned long frame) {
    assert(self==&bank&&frame==0&&queries<8);query[queries++]=id*10+2;return id>=5?24:4;
}
static void __fastcall draw(Service* self,void*,CEnginePrimitiveHandle& handle,const CEnginePrimitive2DSprite& sprite,unsigned long flags) {
    assert(self==&engine&&flags==0xc0&&draws<6);
    assert(sprite.Frame==0&&sprite.StartAngle==0&&sprite.EndAngle==0&&sprite.BlendMode==2);
    Observation& out=observed[draws++];out.handle=&handle-handles;out.graphic=sprite.BankIndex;out.layer=sprite.Layer;out.flags=sprite.Flags;out.pos=sprite.ClipBoxIsPos;
    out.x=sprite.ClipBox.TLX;out.y=sprite.ClipBox.TLY;out.right=sprite.ClipBox.BRX;out.bottom=sprite.ClipBox.BRY;
    out.r=sprite.Colour.R;out.g=sprite.Colour.G;out.b=sprite.Colour.B;out.a=sprite.Colour.A;
}
template<class T> static T& at(void* base,unsigned offset) {return *reinterpret_cast<T*>(static_cast<unsigned char*>(base)+offset);}
static void near(float x,float y) { assert(std::fabs(double(x-y))<0.0001); }
static void run(int type,float percent,float scale,int icon,int arrowGraphic,float alpha) {
    Bar& bar=*reinterpret_cast<Bar*>(objectWords);
    at<float>(&gui,0x2a0)=alpha;
    at<long>(&guiDefinition,0x46c)=arrowGraphic?6:-1;
    bar.scale=scale;bar.type=type;bar.fraction=percent;bar.graphic=icon?5:0;
    bar.colour=CRGBColour(80,120,160,200);bar.fade=CRGBColour(16,32,48,64);
    queries=draws=0;
    CEnginePrimitivePrepareInfo info;info.engine=&engine;
    C2DVector location(100,200);
    static unsigned serial=0;
    unsigned initial=serial%10;
    bar.handles.first=handles;bar.handles.last=handles+initial;bar.handles.end=handles+9;
    grew=shrank=0;
    bool cold=(serial++&1)==0;
    g_playerGuiDef=cold?0:&guiDefinition;
    at<unsigned>(&guiDefinition,4)=11;
    lookups=strings=0;
    near(bar.Bar::DrawAt(location,info),16*scale);
    assert(bar.handles.last==handles+6 && grew==unsigned(initial<=6) && shrank==unsigned(initial>6));
    assert(g_playerGuiDef==&guiDefinition && !strings && lookups==unsigned(cold) && at<unsigned>(&guiDefinition,4)==11+unsigned(cold));
    bool arrow=type==1&&percent>DELTA_NOTIONAL_ZERO&&arrowGraphic;
    assert(draws==4+icon+arrow&&queries==2+2*(icon+arrow));
    assert(query[0]==11&&query[1]==12);
    unsigned n=0;
    if(icon) {
        const Observation& v=observed[n++];assert(v.handle==4&&v.graphic==5&&v.pos&&v.layer==0x44&&v.flags==0);near(v.x,94);near(v.y,200-long((16*scale<24?16*scale:24)*(1.0f/3.0f)));
        assert(query[2]==51&&query[3]==52);
    }
    const float top=200-scale*12;
    const float left[4]={100,108,156,102},right[4]={108,156,164,102+percent*60};
    for(unsigned i=0;i<4;++i) {
        const Observation& v=observed[n++];assert(v.handle==i&&v.graphic==i+1&&!v.pos&&v.layer==(i==3?0x45:0x46)&&v.flags==2);
        near(v.x,left[i]);near(v.right,right[i]);near(v.y,top+(i==3?2:0));near(v.bottom,top+(i==3?2:0)+4*scale);
        if(i==3){
            bool mix=type==3||type==4||type==5;
            unsigned char r=mix?(unsigned char)(80*percent+16*(1-percent)):80,g=mix?(unsigned char)(120*percent+32*(1-percent)):120;
            unsigned char b=mix?(unsigned char)(160*percent+48*(1-percent)):160,a=mix?(unsigned char)(200*percent+64*(1-percent)):200;
            assert(v.r==r&&v.g==g&&v.b==b&&v.a==(unsigned char)(a*alpha));
        }else assert(v.r==255&&v.g==255&&v.b==255&&v.a==(unsigned char)(255*alpha));
    }
    if(arrow){
        const Observation& v=observed[n++];assert(v.handle==5&&v.graphic==6&&v.pos&&v.layer==0x44&&v.flags==0);near(v.x,float(long(102+60*percent)));near(v.y,200-long((16*scale<24?16*scale:24)*(1.0f/3.0f)));
        assert(query[queries-2]==61&&query[queries-1]==62);
    }
}
int main(){
    bankTable[21]=(void*)&width;bankTable[22]=(void*)&height;engineTable[23]=(void*)&draw;
    at<void*>(&gui,0x1c8)=quest;at<void*>(quest,0x14)=&bank;
    for(int i=0;i<4;++i)at<long>(&guiDefinition,0x848+8*i)=i+1;
    at<float>(&guiDefinition,0x864)=at<float>(&guiDefinition,0x868)=2;
    const float percent[]={0,0.0001f,0.25f,0.5f,1},scale[]={0.5f,1,2},alpha[]={0,0.5f,1};
    unsigned cases=0;
    for(int t=0;t<8;++t)for(int p=0;p<5;++p)for(int s=0;s<3;++s)for(int i=0;i<2;++i)for(int a=0;a<2;++a)for(int g=0;g<3;++g){run(t,percent[p],scale[s],i,a,alpha[g]);++cases;}
    std::printf("%u render cases with linked GUI cache and handle vector owners\n00651273_TEST PASS\n",cases);return 0;
}


#else
#ifndef FABLE_BAR_MODEL_ONLY
#define FABLE_TEST_LINK_SUBJECT
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cmath>
#include <cassert>
#include <memory>

#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_C2DBOXF
#define FABLE_RETAIL_C2DBOXF_COPY
#define FABLE_RETAIL_CENGINEPRIMITIVE_ID_CTOR
#define FABLE_RETAIL_CENGINEPRIMITIVE2DSPRITE_ENUM_CTORS
#define FABLE_RETAIL_CRGBCOLOUR
class CDataInputStream;
#include "engine/CEnginePrimitive2DSprite.h"

class CPlayerGuiDef { public: unsigned char data[0x900]; };
static CPlayerGuiDef guiDefinition;
class CPlayerGui {
public:
    unsigned char data[0x320];
    static const CPlayerGuiDef& __fastcall PeekGuiDef();
};
inline const CPlayerGuiDef& __fastcall CPlayerGui::PeekGuiDef() { return guiDefinition; }
static CPlayerGui gui;
template<class T> class CCountedPointer { public: T* data; void* count; };
template<class T> class CTBaseSingletonNoDefaultAlloc {
    static CCountedPointer<T> PClass;
};
template<> CCountedPointer<CPlayerGui> CTBaseSingletonNoDefaultAlloc<CPlayerGui>::PClass={&gui,0};
extern const float DELTA_NOTIONAL_ZERO=0.0001f;

class CEnginePrimitiveHandle { public: void* table; long value; };
static CEnginePrimitiveHandle handles[6];
namespace std {
template<class T,class Allocator> class vector {
public:
    T* first;T* last;T* end;
    void resize(unsigned);
};
template<> inline void vector<CEnginePrimitiveHandle,allocator<CEnginePrimitiveHandle> >::resize(unsigned count) {
    assert(count==6);
    first=handles;last=first+count;end=last;
}
}

struct Service { void** table; };
class CEnginePrimitivePrepareInfo {public:char interpolation[0x34];Service* engine;};
namespace NPlayerGui { class CDrawQuestInfo {public: class CQuestInfoElementMiniGameBar {
public:
    virtual float DrawAt(const C2DVector&,const CEnginePrimitivePrepareInfo&);
    long ID,script;float scale;
    std::vector<CEnginePrimitiveHandle,std::allocator<CEnginePrimitiveHandle> > handles;
    int type; float fraction; CRGBColour colour,fade; bool updatable; long graphic; void* extra[3];
}; }; }
typedef NPlayerGui::CDrawQuestInfo::CQuestInfoElementMiniGameBar Bar;
static unsigned long objectWords[sizeof(Bar)/4];
static unsigned long quest[32];
static void* bankTable[23];static Service bank={bankTable};
static void* engineTable[24];static Service engine={engineTable};
static int query[8];static unsigned queries, draws;
struct Observation {long handle,graphic,layer,flags;bool pos;float x,y,right,bottom;unsigned char r,g,b,a;};
static Observation observed[6];
static unsigned long __fastcall width(Service* self,void*,unsigned long id,unsigned long frame) {
    assert(self==&bank&&frame==0&&queries<8);query[queries++]=id*10+1;return id==5?12:8;
}
static unsigned long __fastcall height(Service* self,void*,unsigned long id,unsigned long frame) {
    assert(self==&bank&&frame==0&&queries<8);query[queries++]=id*10+2;return id>=5?24:4;
}
static void __fastcall draw(Service* self,void*,CEnginePrimitiveHandle& handle,const CEnginePrimitive2DSprite& sprite,unsigned long flags) {
    assert(self==&engine&&flags==0xc0&&draws<6);
    assert(sprite.Frame==0&&sprite.StartAngle==0&&sprite.EndAngle==0&&sprite.BlendMode==2);
    Observation& out=observed[draws++];out.handle=&handle-handles;out.graphic=sprite.BankIndex;out.layer=sprite.Layer;out.flags=sprite.Flags;out.pos=sprite.ClipBoxIsPos;
    out.x=sprite.ClipBox.TLX;out.y=sprite.ClipBox.TLY;out.right=sprite.ClipBox.BRX;out.bottom=sprite.ClipBox.BRY;
    out.r=sprite.Colour.R;out.g=sprite.Colour.G;out.b=sprite.Colour.B;out.a=sprite.Colour.A;
}
template<class T> static T& at(void* base,unsigned offset) {return *reinterpret_cast<T*>(static_cast<unsigned char*>(base)+offset);}
static void near(float x,float y) { assert(std::fabs(double(x-y))<0.0001); }
static void run(int type,float percent,float scale,int icon,int arrowGraphic,float alpha) {
    Bar& bar=*reinterpret_cast<Bar*>(objectWords);
    at<float>(&gui,0x2a0)=alpha;
    at<long>(&guiDefinition,0x46c)=arrowGraphic?6:-1;
    bar.scale=scale;bar.type=type;bar.fraction=percent;bar.graphic=icon?5:0;
    bar.colour=CRGBColour(80,120,160,200);bar.fade=CRGBColour(16,32,48,64);
    queries=draws=0;
    CEnginePrimitivePrepareInfo info;info.engine=&engine;
    C2DVector location(100,200);
    near(bar.Bar::DrawAt(location,info),16*scale);
    bool arrow=type==1&&percent>DELTA_NOTIONAL_ZERO&&arrowGraphic;
    assert(draws==4+icon+arrow&&queries==2+2*(icon+arrow));
    assert(query[0]==11&&query[1]==12);
    unsigned n=0;
    if(icon) {
        const Observation& v=observed[n++];assert(v.handle==4&&v.graphic==5&&v.pos&&v.layer==0x44&&v.flags==0);near(v.x,94);near(v.y,200-long((16*scale<24?16*scale:24)*(1.0f/3.0f)));
        assert(query[2]==51&&query[3]==52);
    }
    const float top=200-scale*12;
    const float left[4]={100,108,156,102},right[4]={108,156,164,102+percent*60};
    for(unsigned i=0;i<4;++i) {
        const Observation& v=observed[n++];assert(v.handle==i&&v.graphic==i+1&&!v.pos&&v.layer==(i==3?0x45:0x46)&&v.flags==2);
        near(v.x,left[i]);near(v.right,right[i]);near(v.y,top+(i==3?2:0));near(v.bottom,top+(i==3?2:0)+4*scale);
        if(i==3){
            bool mix=type==3||type==4||type==5;
            unsigned char r=mix?(unsigned char)(80*percent+16*(1-percent)):80,g=mix?(unsigned char)(120*percent+32*(1-percent)):120;
            unsigned char b=mix?(unsigned char)(160*percent+48*(1-percent)):160,a=mix?(unsigned char)(200*percent+64*(1-percent)):200;
            assert(v.r==r&&v.g==g&&v.b==b&&v.a==(unsigned char)(a*alpha));
        }else assert(v.r==255&&v.g==255&&v.b==255&&v.a==(unsigned char)(255*alpha));
    }
    if(arrow){
        const Observation& v=observed[n++];assert(v.handle==5&&v.graphic==6&&v.pos&&v.layer==0x44&&v.flags==0);near(v.x,float(long(102+60*percent)));near(v.y,200-long((16*scale<24?16*scale:24)*(1.0f/3.0f)));
        assert(query[queries-2]==61&&query[queries-1]==62);
    }
}
int main(){
    std::vector<CEnginePrimitiveHandle,std::allocator<CEnginePrimitiveHandle> > validation;
    validation.resize(6);
    assert(validation.first==handles && validation.last==handles+6 && &CPlayerGui::PeekGuiDef()==&guiDefinition);
    bankTable[21]=(void*)&width;bankTable[22]=(void*)&height;engineTable[23]=(void*)&draw;
    at<void*>(&gui,0x1c8)=quest;at<void*>(quest,0x14)=&bank;
    for(int i=0;i<4;++i)at<long>(&guiDefinition,0x848+8*i)=i+1;
    at<float>(&guiDefinition,0x864)=at<float>(&guiDefinition,0x868)=2;
    const float percent[]={0,0.0001f,0.25f,0.5f,1},scale[]={0.5f,1,2},alpha[]={0,0.5f,1};
    unsigned cases=0;
    for(int t=0;t<8;++t)for(int p=0;p<5;++p)for(int s=0;s<3;++s)for(int i=0;i<2;++i)for(int a=0;a<2;++a)for(int g=0;g<3;++g){run(t,percent[p],scale[s],i,a,alpha[g]);++cases;}
    std::printf("%u optimized render cases\n00651273_TEST PASS\n",cases);return 0;
}

#else
// Model-only fixture, adapted from the archived behavior suite.
#include <assert.h>
#include <stdio.h>
#include <math.h>
#include <vector>
namespace RowModel {
// Standalone C++03 behavior test: exact row body and real geometry arithmetic, recorded external rendering calls.




class C2DVector {
public:float X,Y;
 C2DVector(){} C2DVector(float x,float y):X(x),Y(y){}
 C2DVector(const C2DVector& p):X(p.X),Y(p.Y){}
 C2DVector operator+(const C2DVector& v)const{return C2DVector(X+v.X,Y+v.Y);}
};
class C2DExtentsF {public: float w,h; C2DExtentsF(float x,float y):w(x),h(y){} };
class C2DBoxF {
public:float TLX,TLY,BRX,BRY;
 C2DVector GetTRPos()const{return C2DVector(BRX,TLY);}
 C2DBoxF(const C2DVector& t,const C2DExtentsF& e):TLX(t.X),TLY(t.Y),BRX(t.X+e.w),BRY(t.Y+e.h){}
 C2DBoxF():TLX(0),TLY(0),BRX(0),BRY(0){}
 C2DBoxF(float a,float b,float c,float d):TLX(a),TLY(b),BRX(c),BRY(d){}
 C2DBoxF(const C2DVector& a,const C2DVector& b):TLX(a.X),TLY(a.Y),BRX(b.X),BRY(b.Y){}
};
static const C2DVector& GFToScreen(const C2DVector& p){return p;}
static const C2DBoxF& GFToScreen(const C2DBoxF& b){return b;}
class CRGBColour {
public:unsigned char B,G,R,A;
 CRGBColour(){R=G=B=A=0;}
 CRGBColour(unsigned char r,unsigned char g,unsigned char b,unsigned char a){R=r;G=g;B=b;A=a;}
 CRGBColour(const CRGBColour& c){R=c.R;G=c.G;B=c.B;A=c.A;}
};
enum EMiniGameType {MINIGAME_NONE=0, MINIGAME_FISHING=1, MINIGAME_DIGGING=2, MINIGAME_PICKPOCKET=3, MINIGAME_PICKLOCK=4, MINIGAME_STEAL=5, MINIGAME_TROPHY=6, MINIGAME_ORACLE=7};
enum EEngineInterpolationSet {ENGINE_INTERPOLATION_SET_0=0,ENGINE_INTERPOLATION_SET_1=1,ENGINE_INTERPOLATION_SET_2=2,ENGINE_INTERPOLATION_SET_NUM=3,ENGINE_INTERPOLATION_SET_ALWAYSUPDATE=0,ENGINE_INTERPOLATION_SET_PAUSED=1,ENGINE_INTERPOLATION_SET_BULLETTIME=2,ENGINE_INTERPOLATION_SET_DEFAULT=0};
enum EEnginePrimitiveBlendMode {ENGINE_PRIMITIVE_BLEND_SOLID=0,ENGINE_PRIMITIVE_BLEND_BOOLEAN_ALPHA=1,ENGINE_PRIMITIVE_BLEND_ALPHA=2,ENGINE_PRIMITIVE_BLEND_ADDITIVE=3,ENGINE_PRIMITIVE_BLEND_ADDSMOOTH=4,ENGINE_PRIMITIVE_BLEND_CONST_COLOUR=5,ENGINE_PRIMITIVE_BLEND_COUNT=6};
enum EEngine2DLayer {ENGINE_2D_RANGE_SIZE=16,ENGINE_2D_RANGE_0_START=0,ENGINE_2D_RANGE_1_START=16,ENGINE_2D_RANGE_2_START=32,ENGINE_2D_RANGE_3_START=48,ENGINE_2D_RANGE_4_START=64,ENGINE_2D_LAYER_M3=64,ENGINE_2D_LAYER_M2=65,ENGINE_2D_LAYER_M1=66,ENGINE_2D_LAYER_0=67,ENGINE_2D_LAYER_1=68,ENGINE_2D_LAYER_2=69,ENGINE_2D_LAYER_3=70,ENGINE_2D_LAYER_4=71,ENGINE_2D_MESH_LAYER=72,ENGINE_2D_LAYER_5=73,ENGINE_2D_LAYER_6=74,ENGINE_2D_LAYER_7=75,ENGINE_2D_LAYER_8=76,ENGINE_2D_LAYER_9=77,ENGINE_2D_LAYER_10=78,ENGINE_2D_LAYER_11=79,ENGINE_2D_LAYER_12=80,ENGINE_2D_LAYER_13=81,ENGINE_2D_LAYER_SPELLS=82,ENGINE_NUM_2D_LAYERS=83,ENGINE_2D_NULL_LAYER=-1,ENGINE_2D_LAYER_FIRST=0};
const float DELTA_NOTIONAL_ZERO=0.0001f;
class CEnginePrimitiveHandle {public:int Index;CEnginePrimitiveHandle():Index(-1){} };
class CEnginePrimitive2DSprite {
public:C2DBoxF Box;C2DVector Pos;bool IsBox;long Graphic;int Layer;CRGBColour Colour;unsigned long Flags;
 CEnginePrimitive2DSprite(int,const C2DVector& p,EEngine2DLayer layer,unsigned long graphic,unsigned long frame,EEnginePrimitiveBlendMode blend,EEngineInterpolationSet interpolation,float a,float b,unsigned char alpha,unsigned char red,unsigned char green,unsigned char blue,unsigned long flags,const C2DVector& u,const C2DVector& v):Pos(p),IsBox(false),Graphic(graphic),Layer(layer),Colour(red,green,blue,alpha),Flags(flags){check(frame,blend,interpolation,a,b,u,v);}
 CEnginePrimitive2DSprite(int,const C2DBoxF& box,EEngine2DLayer layer,unsigned long graphic,unsigned long frame,EEnginePrimitiveBlendMode blend,EEngineInterpolationSet interpolation,float a,float b,unsigned char alpha,unsigned char red,unsigned char green,unsigned char blue,unsigned long flags,const C2DVector& u,const C2DVector& v):Box(box),Pos(0,0),IsBox(true),Graphic(graphic),Layer(layer),Colour(red,green,blue,alpha),Flags(flags){check(frame,blend,interpolation,a,b,u,v);}
 static void check(unsigned long f,EEnginePrimitiveBlendMode b,EEngineInterpolationSet i,float x,float y,const C2DVector& u,const C2DVector& v){assert(f==0&&b==2&&i==0&&x==0&&y==0&&u.X==0&&u.Y==0&&v.X==0&&v.Y==0);}
};
static void (*renderHook)(int)=0;
class CIEngine {
public:std::vector<CEnginePrimitive2DSprite> Sprites;std::vector<int> Handles;
 void SetPersistentPrimitive(CEnginePrimitiveHandle& h,const CEnginePrimitive2DSprite& p,unsigned long f){assert(f==0xc0);Sprites.push_back(p);Handles.push_back(h.Index);if(renderHook)renderHook(h.Index);}
};
class CEnginePrimitivePrepareInfo {public:CIEngine& Engine;explicit CEnginePrimitivePrepareInfo(CIEngine& e):Engine(e){} };
class CGraphicDataBank {
public:mutable std::vector<int> Queries;
 unsigned long GetGraphicFrameWidth(unsigned long graphic,unsigned long frame)const{assert(frame==0);Queries.push_back(graphic*10+1);return graphic==5?12:8;}
 unsigned long GetGraphicFrameHeight(unsigned long graphic,unsigned long frame)const{assert(frame==0);Queries.push_back(graphic*10+2);return graphic>=5?24:4;}
};
class CPlayerGuiDef {
public:long HeroSprintBarLeftGraphic,HeroSprintBarMiddleGraphic,HeroSprintBarRightGraphic,HeroSprintBarInnerGraphic,MiniGameFishingRightGraphic;C2DVector HeroSprintBarInnerGraphicOffset;
};
namespace NPlayerGui {
class CDrawQuestInfo {
public:enum EElementType {QUEST_INFO_ELEMENT_NONE=0, QUEST_INFO_ELEMENT_BAR=1, QUEST_INFO_ELEMENT_TIMER=2, QUEST_INFO_ELEMENT_COUNTER=3, QUEST_INFO_ELEMENT_COUNTER_LIST=4, QUEST_INFO_ELEMENT_COUNTER_TICK=5, QUEST_INFO_ELEMENT_MINIGAME_BAR=6};
 struct BankFixture { CGraphicDataBank* p;void operator=(CGraphicDataBank* b){p=b;} operator const CGraphicDataBank&()const{return *p;} } Bank;
 class CQuestInfoElementMiniGameBar {
 public:std::vector<CEnginePrimitiveHandle> PrimitiveHandles;float Scale,Percentage;long Graphic;EMiniGameType Type;CRGBColour Colour,FadeColour;
 float DrawAt(const C2DVector&,const CEnginePrimitivePrepareInfo&);
 };
};
}
static CPlayerGuiDef guiDef;
class CPlayerGui {
public:float Alpha;NPlayerGui::CDrawQuestInfo Quest;
 static CPlayerGui& Get();static const CPlayerGuiDef& PeekGuiDef(){return guiDef;}
 NPlayerGui::CDrawQuestInfo& GetQuestInfo(){return Quest;}
 unsigned char GetAlpha()const{return(unsigned char)(255.0f*Alpha);}
 unsigned char ScaleAlpha(unsigned char a)const{return(unsigned char)(a*Alpha);}
};
static CPlayerGui playerGui;CPlayerGui& CPlayerGui::Get(){return playerGui;}
#define FABLE_TEST_MODEL_00651273
#include "00651273.cpp"


static void closeEnough(float a,float b){assert(fabs((double)a-b)<0.00001f);}
static void box(const CEnginePrimitive2DSprite& p,int graphic,int layer,float left,float top,float right,float bottom){assert(p.IsBox&&p.Graphic==graphic&&p.Layer==layer&&p.Flags==2);closeEnough(p.Box.TLX,left);closeEnough(p.Box.TLY,top);closeEnough(p.Box.BRX,right);closeEnough(p.Box.BRY,bottom);}
static void run(int type,float percent,float scale,bool icon,bool arrowGraphic,float alpha){
 CGraphicDataBank bank;CIEngine engine;CEnginePrimitivePrepareInfo info(engine);
 playerGui.Alpha=alpha;playerGui.Quest.Bank=&bank;
 guiDef.HeroSprintBarLeftGraphic=1;guiDef.HeroSprintBarMiddleGraphic=2;guiDef.HeroSprintBarRightGraphic=3;guiDef.HeroSprintBarInnerGraphic=4;guiDef.MiniGameFishingRightGraphic=arrowGraphic?6:0;guiDef.HeroSprintBarInnerGraphicOffset=C2DVector(2,2);
 NPlayerGui::CDrawQuestInfo::CQuestInfoElementMiniGameBar bar;
 bar.Scale=scale;bar.Percentage=percent;bar.Graphic=icon?5:0;bar.Type=(EMiniGameType)type;bar.Colour=CRGBColour(80,120,160,200);bar.FadeColour=CRGBColour(16,32,48,64);
 bar.PrimitiveHandles.resize(6);for(int i=0;i<6;++i)bar.PrimitiveHandles[i].Index=i;
 float answer=bar.DrawAt(C2DVector(100,200),info);closeEnough(answer,16*scale);
 bool arrow=type==1&&percent>DELTA_NOTIONAL_ZERO&&arrowGraphic;
 assert(engine.Sprites.size()==(unsigned int)(4+(icon?1:0)+(arrow?1:0)));
 unsigned int k=0;
 if(icon){const CEnginePrimitive2DSprite& p=engine.Sprites[k];assert(engine.Handles[k++]==4&&!p.IsBox&&p.Graphic==5&&p.Layer==0x44&&p.Flags==0);float h=24;if(h>16*scale)h=16*scale;closeEnough(p.Pos.X,94);closeEnough(p.Pos.Y,200-(long)(h*(1.0f/3.0f)));assert(p.Colour.A==(unsigned char)(255*alpha)&&p.Colour.R==255&&p.Colour.G==255&&p.Colour.B==255);}
 float top=200-12*scale;
 box(engine.Sprites[k],1,0x46,100,top,108,top+4*scale);assert(engine.Handles[k++]==0);
 box(engine.Sprites[k],2,0x46,108,top,156,top+4*scale);assert(engine.Handles[k++]==1);
 box(engine.Sprites[k],3,0x46,156,top,164,top+4*scale);assert(engine.Handles[k++]==2);
 const CEnginePrimitive2DSprite& fill=engine.Sprites[k];box(fill,4,0x45,102,top+2,102+60*percent,top+2+4*scale);assert(engine.Handles[k++]==3);
 bool fade=type==3||type==4||type==5;
 unsigned char red=fade?(unsigned char)(80*percent+16*(1-percent)):80;
 unsigned char green=fade?(unsigned char)(120*percent+32*(1-percent)):120;
 unsigned char blue=fade?(unsigned char)(160*percent+48*(1-percent)):160;
 unsigned char opacity=fade?(unsigned char)(200*percent+64*(1-percent)):200;
 assert(fill.Colour.R==red&&fill.Colour.G==green&&fill.Colour.B==blue&&fill.Colour.A==(unsigned char)(opacity*alpha));
 if(arrow){const CEnginePrimitive2DSprite& p=engine.Sprites[k];assert(engine.Handles[k++]==5&&!p.IsBox&&p.Graphic==6&&p.Layer==0x44&&p.Flags==0);float h=24;if(h>16*scale)h=16*scale;closeEnough(p.Pos.X,(float)(long)(102+60*percent));closeEnough(p.Pos.Y,200-(long)(h*(1.0f/3.0f)));assert(p.Colour.A==(unsigned char)(255*alpha));}
 assert(bank.Queries.size()==(unsigned int)(2+(icon?2:0)+(arrow?2:0)));assert(bank.Queries[0]==11&&bank.Queries[1]==12);unsigned int q=2;if(icon){assert(bank.Queries[q++]==51);assert(bank.Queries[q++]==52);}if(arrow){assert(bank.Queries[q++]==61);assert(bank.Queries[q++]==62);}
 assert(bar.Scale==scale&&bar.Percentage==percent&&bar.Type==type&&bar.Graphic==(icon?5:0));
}

static NPlayerGui::CDrawQuestInfo::CQuestInfoElementMiniGameBar* changingBar;
static C2DVector* changingPosition;
static void changeDuringRender(int handle) {
 if(handle==4)changingBar->Scale=2;
 if(handle==0){changingBar->Scale=3;*changingPosition=C2DVector(900,999);playerGui.Alpha=0.75f;}
 if(handle==2){changingBar->Percentage=0.25f;guiDef.HeroSprintBarInnerGraphicOffset=C2DVector(4,6);playerGui.Alpha=0.5f;}
 if(handle==3){changingBar->Percentage=0.75f;changingBar->Scale=4;guiDef.HeroSprintBarInnerGraphicOffset=C2DVector(9,9);playerGui.Alpha=0.25f;}
}
static void mutationCase() {
 CGraphicDataBank bank;CIEngine engine;CEnginePrimitivePrepareInfo info(engine);
 playerGui.Alpha=1;playerGui.Quest.Bank=&bank;
 guiDef.HeroSprintBarLeftGraphic=1;guiDef.HeroSprintBarMiddleGraphic=2;guiDef.HeroSprintBarRightGraphic=3;guiDef.HeroSprintBarInnerGraphic=4;guiDef.MiniGameFishingRightGraphic=6;guiDef.HeroSprintBarInnerGraphicOffset=C2DVector(2,2);
 NPlayerGui::CDrawQuestInfo::CQuestInfoElementMiniGameBar bar;
 bar.Scale=1;bar.Percentage=0.5f;bar.Graphic=5;bar.Type=MINIGAME_FISHING;bar.Colour=CRGBColour(80,120,160,200);bar.FadeColour=CRGBColour(16,32,48,64);
 bar.PrimitiveHandles.resize(6);for(int i=0;i!=6;++i)bar.PrimitiveHandles[i].Index=i;
 C2DVector position(100,200);changingPosition=&position;changingBar=&bar;renderHook=&changeDuringRender;
 float answer=bar.DrawAt(position,info);renderHook=0;
 closeEnough(answer,16);assert(engine.Sprites.size()==6);
 assert(engine.Handles[0]==4&&engine.Handles[1]==0&&engine.Handles[2]==1&&engine.Handles[3]==2&&engine.Handles[4]==3&&engine.Handles[5]==5);
 closeEnough(engine.Sprites[0].Pos.X,94);closeEnough(engine.Sprites[0].Pos.Y,195);
 box(engine.Sprites[1],1,0x46,100,176,108,184);
 box(engine.Sprites[2],2,0x46,108,176,156,188);
 box(engine.Sprites[3],3,0x46,156,176,164,188);
 box(engine.Sprites[4],4,0x45,104,182,118,194);
 closeEnough(engine.Sprites[5].Pos.X,118);closeEnough(engine.Sprites[5].Pos.Y,195);
 assert(engine.Sprites[0].Colour.A==255&&engine.Sprites[1].Colour.A==255&&engine.Sprites[2].Colour.A==191&&engine.Sprites[3].Colour.A==191&&engine.Sprites[4].Colour.A==100&&engine.Sprites[5].Colour.A==63);
 assert(bank.Queries.size()==6&&bank.Queries[0]==11&&bank.Queries[1]==12&&bank.Queries[2]==51&&bank.Queries[3]==52&&bank.Queries[4]==61&&bank.Queries[5]==62);
}

int runModel(){mutationCase();const int types[]={0,1,2,3,4,5,6,7};const float percentages[]={0,0.25f,0.5f,1};const float scales[]={0.5f,1,2};const float alphas[]={0,0.5f,1};for(int a=0;a<8;++a)for(int b=0;b<4;++b)for(int c=0;c<3;++c)for(int d=0;d<2;++d)for(int e=0;e<2;++e)for(int f=0;f<3;++f)run(types[a],percentages[b],scales[c],d!=0,e!=0,alphas[f]);puts("00651273_TEST PASS");return 0;}

}
int main(){return RowModel::runModel();}

#endif

#endif
