#ifndef FABLE_PERCEPTION_MODEL_ONLY
#define FABLE_TEST_LINK_SUBJECT
#define FABLE_RETAIL_PERCEPTION_AWARENESS_SIZE_COPY

#define FABLE_RETAIL_CENGINEPRIMITIVELINE_INLINE_CTOR
// Linked target: ?DrawPreparePrimitivesForRendering@CTCPerceiveThing@@UAEXABVCEnginePrimitivePrepareInfo@@@Z
// Flags: /Gr
#define FABLE_RETAIL_CCLASSFACTORY
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CTHINGAICREATURE_SAVE
#define FABLE_RETAIL_CTHINGAICREATURE_DEBUGRENDER
#define FABLE_RETAIL_CTHINGAICREATURE_HOMEBUILDING
#define FABLE_RETAIL_CIENGINE
#define FABLE_RETAIL_STLP_LIST
#ifdef FABLE_TEST_WITH_PERCEPTION_OWNERS
#define FABLE_RETAIL_CTHING_MANAGERACCESS
#endif
#define FABLE_RETAIL_STLP_LIST_INSERT_DEFAULT
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_PERCEIVE_DEBUG_PASS32
#define FABLE_RETAIL_HEARING
#define FABLE_RETAIL_CTCPERCEIVETHING_SMELL
#define FABLE_RETAIL_PLAYER_SIGHT_PAIR_PASS32
#define FABLE_RETAIL_SEEK_ENEMY_UPDATE_PASS29
#define FABLE_RETAIL_STEALTH_DRAW
#define FABLE_RETAIL_CTCBASE_COMPONENT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CRGBCOLOUR
#include "engine/CThing.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingAICreature.h"
#include "engine/CThingManager.h"
#include "engine/CMainGameComponent.h"
#include "engine/CTCPerceiveThing.h"
#include "engine/CEnginePrimitivePrepareInfo.h"
#include "engine/CEnginePrimitiveText.h"
#include "engine/CEnginePrimitiveLine.h"
#include "engine/CIEngine.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <wchar.h>
template<class T> static T& at(void* p,unsigned offset) {return *reinterpret_cast<T*>(static_cast<char*>(p)+offset);}
static unsigned seed,claims,charsUsed,wideUsed,draws,lines,texts;
static unsigned char actor[sizeof(CThingAICreature)], target[sizeof(CThing)], self[sizeof(CTCPerceiveThing)];
static unsigned char game[sizeof(CMainGameComponent)],font[8],manager[sizeof(CThingManager)],info[sizeof(CEnginePrimitivePrepareInfo)];
static void* engineTable[24];
static void** engine=engineTable;
static char pool[24][128];
static wchar_t widePool[8][128],observed[128];
static C3DVector from(0,0,0),to(0,0,0),last(0,0,0),lineFrom(0,0,0),lineTo(0,0,0),textAt(0,0,0);
static unsigned rgb;
static void check(bool condition,int line) {if(!condition){printf("case %u assertion %d\n",seed,line);exit(1);}}
#define VERIFY(x) check((x),__LINE__)
static char* chars() {VERIFY(charsUsed<24);char* s=pool[charsUsed++];s[0]=0;return s;}
static wchar_t* wide() {VERIFY(wideUsed<8);wchar_t* s=widePool[wideUsed++];s[0]=0;return s;}
static char*& narrow(const CCharString& s){return at<char*>(const_cast<CCharString*>(&s),0);}
static wchar_t*& broad(const CWideString& s){return at<wchar_t*>(const_cast<CWideString*>(&s),0);}
#ifndef FABLE_TEST_WITH_PERCEPTION_OWNERS
inline CCharString::CCharString(){narrow(*this)=chars();}
inline CCharString::CCharString(const CCharString& source){narrow(*this)=chars();strcpy(narrow(*this),narrow(source));}
inline CCharString::~CCharString(){}
inline const CCharString& CCharString::operator+=(const char* b){strcat(narrow(*this),b);return *this;}
inline const CCharString& CCharString::operator+=(const CCharString& b){return *this+=narrow(b);}
inline bool CCharString::operator!=(const char* b) const{return strcmp(narrow(*this),b)!=0;}
inline CCharString FABLE_FASTCALL operator+(const char* a,const CCharString& b){CCharString s;s+=a;s+=b;return s;}
inline CCharString FABLE_FASTCALL operator+(const CCharString& a,const char* b){CCharString s;s+=a;s+=b;return s;}
inline CCharString FABLE_FASTCALL GFFloatToCharString(double val,long precision){VERIFY(precision==6);CCharString s;sprintf(narrow(s),"%.6f",val);char* end=narrow(s)+strlen(narrow(s));while(end>narrow(s)+2&&end[-1]=='0'&&end[-2]!='.')*--end=0;return s;}
inline CWideString::CWideString(){broad(*this)=wide();}
inline CWideString::CWideString(const CWideString& other){broad(*this)=wide();wcscpy(broad(*this),broad(other));}
inline CWideString::~CWideString(){}
inline CWideString CCharString::ToWideString() const{CWideString w;const char* s=narrow(*this);unsigned i=0;do{broad(w)[i]=s[i];}while(s[i++]);return w;}
#else
extern "C" bool perceptionIteratorMatches(void*);
extern "C" void* perceptionThingManager(){return manager;}
static unsigned char actorPhysics[64],targetPhysics[64];
static const wchar_t* retailWide(const CWideString& s){void* data=at<void*>(const_cast<CWideString*>(&s),0);return data?at<wchar_t*>(data,0):L"";}
#endif
static bool* debugState;
bool CThingManager::DrawPerceptionDebug=(debugState=&DrawPerceptionDebug,false);

CTCPerceiveThing* subject(){return reinterpret_cast<CTCPerceiveThing*>(self);}
#ifndef FABLE_TEST_WITH_PERCEPTION_OWNERS
inline CThingManager& CTCBase::GetThingManager(){VERIFY(this==subject());++claims;return *reinterpret_cast<CThingManager*>(manager);}
inline const CMainGameComponent& CTCBase::PeekComponent()const{VERIFY(this==subject());return *reinterpret_cast<CMainGameComponent*>(game);}
inline const C3DVector& CThing::GetPos() const{if(this==reinterpret_cast<CThing*>(actor))return from;VERIFY(this==reinterpret_cast<CThing*>(target));return to;}
#endif
struct PointerRecord{void* item;unsigned refs;};
struct Node{Node* next;Node* prev;unsigned char value[64];};
static Node head,nodes[2];
typedef std::list<CEnginePrimitiveHandle> Handles;
#ifndef FABLE_TEST_WITH_PERCEPTION_OWNERS
template<> inline Handles::iterator Handles::insert(Handles::iterator where){
    VERIFY(this==reinterpret_cast<Handles*>(actor+0x194) && at<Node*>(&where,0)==&head && draws<2);
    Node* n=nodes+draws;n->next=&head;n->prev=head.prev;head.prev->next=n;head.prev=n;
    Handles::iterator iter;at<Node*>(&iter,0)=n;return iter;
}
#endif
static void __fastcall draw(void* selfEngine,void*,CEnginePrimitiveHandle& handle,const CEnginePrimitive& primitive,unsigned long flags){
    VERIFY(selfEngine==&engine && !flags && draws<2 && &handle==reinterpret_cast<CEnginePrimitiveHandle*>(head.prev->value));
    int type=at<int>(const_cast<CEnginePrimitive*>(&primitive),0);
    if(type==6) {
        const CEnginePrimitiveLine& l=static_cast<const CEnginePrimitiveLine&>(primitive);
        VERIFY(!draws && l.Width==.05f && l.UseZBuffer && l.BlendMode==0 && l.BlendOp==0 && l.BankIndex==0);
        lineFrom=l.Start;lineTo=l.End;rgb=(l.Colour.R<<16)|(l.Colour.G<<8)|l.Colour.B;++lines;
    } else {
        VERIFY(type==5); const CEnginePrimitiveText& t=static_cast<const CEnginePrimitiveText&>(primitive);
        VERIFY(t.Scale==1 && !t.ScaleIn3D && t.Colour.R==123 && t.Colour.G==123 && t.Colour.B==123 && t.PFont==reinterpret_cast<const CFontBank*>(font));
        textAt=t.Pos;
#ifdef FABLE_TEST_WITH_PERCEPTION_OWNERS
wcscpy(observed,retailWide(t.Text));
#else
wcscpy(observed,broad(t.Text));
#endif
++texts;
    }
    ++draws;
}
#ifndef FABLE_TEST_WITH_PERCEPTION_OWNERS
class PerceptionFixtureAccess:public CTCPerceiveThing {
public:
    void checkManagers(){VERIFY(&GetThingManager()==reinterpret_cast<CThingManager*>(manager));VERIFY(&PeekComponent()==reinterpret_cast<CMainGameComponent*>(game));}
};
static void checkFixtureBoundaries(){
    CCharString n; n+="abc"; CCharString copy(n);copy+=n; VERIFY(copy!="abc");
    CCharString lead="L"+n,tail=n+"R";VERIFY(!strcmp(narrow(lead),"Labc")&&!strcmp(narrow(tail),"abcR"));
    CCharString decimal=GFFloatToCharString(1.75,6);VERIFY(!strcmp(narrow(decimal),"1.75"));
    CWideString w=copy.ToWideString(),dupe(w),blank;VERIFY(!wcscmp(broad(dupe),L"abcabc")&&!*broad(blank));
    reinterpret_cast<PerceptionFixtureAccess*>(self)->checkManagers();
    VERIFY(&reinterpret_cast<CThing*>(actor)->GetPos()==&from);
    head.next=head.prev=&head;Handles::iterator where;at<Node*>(&where,0)=&head;
    Handles::iterator inserted=reinterpret_cast<Handles*>(actor+0x194)->insert(where);
    VERIFY(at<Node*>(&inserted,0)==nodes);
}
#endif
static bool equal(const C3DVector& actual,const C3DVector& expected,float lift){return actual.X==expected.X && actual.Y==expected.Y && actual.Z==expected.Z+lift;}
int main(){
#ifndef FABLE_TEST_WITH_PERCEPTION_OWNERS
    checkFixtureBoundaries();
#else
    CCharString source;source+="P";CCharString copied(source);CWideString blank;VERIFY(copied!="" && !*retailWide(blank) && perceptionIteratorMatches(&head));
#endif
    engineTable[23]=reinterpret_cast<void*>(&draw);at<void*>(info,0x34)=&engine;at<void*>(game,0x16144)=font;
    at<void*>(self,4)=actor;at<void*>(actor,0x194)=&head;
    for(seed=0;seed<4096;++seed){
        charsUsed=wideUsed=draws=lines=texts=claims=rgb=0;observed[0]=0;
        const bool present=(seed&1)!=0, enabled=(seed&2)!=0, los=(seed&4)!=0, aware=(seed&8)!=0, ext=(seed&16)!=0, smell=(seed&32)!=0, direct=(seed&64)!=0;
        float timer=aware?((seed&128)?-2.25f:1.75f):0.0f;
        long v=long(seed>>8)-8;from=C3DVector(float(v),float(-v),float(2*v));to=C3DVector(float(9-v),4,float(v-1));last=C3DVector(7,float(2*v+1),float(-v));
#ifdef FABLE_TEST_WITH_PERCEPTION_OWNERS
        at<void*>(actor,0x60)=actorPhysics;at<void*>(target,0x60)=targetPhysics;at<C3DVector>(actorPhysics,0xc)=from;at<C3DVector>(targetPhysics,0xc)=to;at<void*>(manager,0x1c)=game;
#endif
        head.next=head.prev=&head;
        PointerRecord record={target,4};at<PointerRecord*>(self,0x10)=present?&record:0;
        *debugState=enabled;
        at<float>(self,0x18)=timer;at<C3DVector>(self,0x20)=last;at<bool>(self,0x2d)=los;at<bool>(self,0x2e)=ext;at<bool>(self,0x30)=direct;at<bool>(self,0x31)=smell;
        subject()->CTCPerceiveThing::DrawPreparePrimitivesForRendering(*reinterpret_cast<CEnginePrimitivePrepareInfo*>(info));
        const bool on=present&&enabled, line=on&&(los||aware||ext);
#ifndef FABLE_TEST_WITH_PERCEPTION_OWNERS
VERIFY(claims==unsigned(present));
#endif

        VERIFY(lines==unsigned(line));
        if(line){VERIFY(equal(lineFrom,from,1.5f)&&equal(lineTo,(!los&&aware)?last:to,1.5f));VERIFY(rgb==(los?0xff3232:aware?0x0aff32:0));}
        char expected[128]="";
        if(on){if(smell)strcat(expected,"S ");if(los)strcat(expected,"L ");if(ext)strcat(expected,"E ");if(direct)strcat(expected,"D ");else if(aware)strcat(expected,"iD ");if(!los&&!smell&&aware)strcat(expected,timer<0?"R-2.25s ":"R1.75s ");}
        VERIFY(texts==unsigned(expected[0]!=0));
        if(texts){VERIFY(equal(textAt,from,4.5f));for(unsigned i=0;i<=strlen(expected);++i)VERIFY(observed[i]==expected[i]);}
        VERIFY(record.refs==4 && draws==lines+texts);
#ifdef FABLE_TEST_WITH_PERCEPTION_OWNERS
        unsigned nodesSeen=0;
        while(head.next!=&head){Node* node=head.next;head.next=node->next;reinterpret_cast<CEnginePrimitiveHandle*>(node->value)->~CEnginePrimitiveHandle();free(node);++nodesSeen;}
        VERIFY(nodesSeen==draws);
#else
        VERIFY(draws?head.prev==nodes+draws-1:head.prev==&head);
#endif
    }
    puts("4096 optimized perception rendering cases\n00745840_TEST PASS");return 0;
}

#else
// Model-only fixture for the production perception-debug rendering body.
#include <stdio.h>
#include <stdlib.h>
#include <string>
#include <vector>
namespace PerceptionFixture {
void require(bool b){if(!b)abort();}
struct C3DVector {
    float x,y,z;
    C3DVector(float a=0,float b=0,float c=0):x(a),y(b),z(c){}
    C3DVector operator+(const C3DVector& v)const{return C3DVector(x+v.x,y+v.y,z+v.z);}
    C3DVector operator*(float v)const{return C3DVector(x*v,y*v,z*v);}
    bool operator==(const C3DVector& v)const{return x==v.x&&y==v.y&&z==v.z;}
};
struct CRGBColour {int r,g,b;CRGBColour(int x,int y,int z):r(x),g(y),b(z){}};
enum EEnginePrimitiveBlendMode {Blend};enum EEngineInterpolationSet{Set};enum EEnginePrimitiveBlendOp{Op};
struct CCharString:std::string{
    CCharString(){}
    CCharString(const std::string& o):std::string(o){}
    std::wstring ToWideString() const {
        std::wstring result;
        for (size_t i = 0; i < size(); ++i)
            result += static_cast<wchar_t>((*this)[i]);
        return result;
    }
};
CCharString GFFloatToCharString(double v,long places){char buf[30];require(places==6);sprintf(buf,"%.6f",v);return std::string(buf);}
struct CEnginePrimitiveLine {
    C3DVector from,to;CRGBColour color;
    CEnginePrimitiveLine(int id,const C3DVector& a,const C3DVector& b,CRGBColour c,float width,EEnginePrimitiveBlendMode bm,int channel,bool depth,EEngineInterpolationSet set,EEnginePrimitiveBlendOp op):from(a),to(b),color(c){
        require(!id&&width==.05f&&!bm&&!channel&&depth&&!set&&!op);}
};
struct CEnginePrimitiveText {
    C3DVector position;std::wstring text;
    CEnginePrimitiveText(int id,const C3DVector& a,float scale,const std::wstring& t,int font,CRGBColour c,bool flag,EEngineInterpolationSet set):position(a),text(t){
        require(!id&&scale==1.0f&&font==37&&c.r==123&&c.g==123&&c.b==123&&!flag&&!set);}
};
struct Handles:std::vector<int>{void push_back(){std::vector<int>::push_back(size());}};
struct CThing {C3DVector pos;const C3DVector& GetPos() const{return pos;}};
struct CThingAICreature:CThing {Handles handles;Handles& GetDebugRenderHandles(){return handles;}};
struct Renderer{
    std::vector<CEnginePrimitiveLine> lines;std::vector<CEnginePrimitiveText> texts;
    void SetPersistentPrimitive(int h,const CEnginePrimitiveLine& l,int f){require(h==0&&!f);lines.push_back(l);}
    void SetPersistentPrimitive(int h,const CEnginePrimitiveText& t,int f){require(h==int(lines.size())&&!f);texts.push_back(t);}
};
struct CEnginePrimitivePrepareInfo{Renderer& Engine;CEnginePrimitivePrepareInfo(Renderer& e):Engine(e){}};
struct Manager{bool enabled;bool IsDrawingPerceptionDebug()const{return enabled;}};
struct CTCPerceiveThing {
    unsigned flags;CThingAICreature parent;CThing other;Manager mgr;C3DVector LastPerceivedPos;float AwarenessTimer;
    CThing* GetPerceivedThing(){return (flags&1)?&other:0;} Manager& GetThingManager(){return mgr;}
    CThing& GetParentThing(){return parent;}bool IsThingLineOfSight()const{return (flags&4)!=0;}
    bool IsAwareOfThing()const{return (flags&8)!=0;}bool IsThingExtendedLineOfSight()const{return (flags&16)!=0;}
    bool IsThingSmelt()const{return(flags&32)!=0;}bool IsAwarenessOfThingDirect()const{return(flags&64)!=0;}
    bool IsThingPerceived()const{return(flags&128)!=0;}int PeekDebugFont()const{return 37;}
    const CTCPerceiveThing& PeekComponent()const{return *this;}
    void DrawPreparePrimitivesForRendering(const CEnginePrimitivePrepareInfo&);
};
#define FABLE_MODEL_00745840
#include "00745840.cpp"
void run(unsigned f,float timer){
    CTCPerceiveThing p;Renderer e;CEnginePrimitivePrepareInfo info(e);
    p.flags=f;p.mgr.enabled=(f&2)!=0;p.AwarenessTimer=timer;
    p.parent.pos=C3DVector(-1,3,7);p.other.pos=C3DVector(5,9,2);p.LastPerceivedPos=C3DVector(2,3,4);
    p.DrawPreparePrimitivesForRendering(info);
    const bool on=(f&3)==3,line=on&&(f&(4|8|16));
    std::wstring wanted;
    if(on){
        if(f&32)wanted+=L"S ";if(f&4)wanted+=L"L ";if(f&16)wanted+=L"E ";
        if(f&64)wanted+=L"D ";else if(f&8)wanted+=L"iD ";
        if(!(f&128)&&(f&8))wanted+=timer<0?L"R-2.250000s ":L"R1.750000s ";
    }
    require(e.lines.size()==unsigned(line)&&e.texts.size()==unsigned(!wanted.empty())&&p.parent.handles.size()==e.lines.size()+e.texts.size());
    if(line){
        const CEnginePrimitiveLine& l=e.lines[0];const bool direct=(f&4)!=0,aware=(f&8)!=0;
        require(l.from==C3DVector(-1,3,8.5f)&&l.to==(!direct&&aware?C3DVector(2,3,5.5f):C3DVector(5,9,3.5f)));
        require(l.color.r==(direct?255:aware?10:0)&&l.color.g==(direct?50:aware?255:0)&&l.color.b==((direct||aware)?50:0));
    }
    if(!wanted.empty())require(e.texts[0].text==wanted&&e.texts[0].position==C3DVector(-1,3,11.5f));
}
}
int main(){for(unsigned i=0;i<256;++i){PerceptionFixture::run(i,-2.25f);PerceptionFixture::run(i,1.75f);}puts("512 model-only cases\n00745840_TEST PASS");return 0;}

#endif
