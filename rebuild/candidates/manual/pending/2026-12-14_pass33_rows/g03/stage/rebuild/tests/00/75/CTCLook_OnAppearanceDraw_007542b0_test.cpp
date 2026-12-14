#ifdef FABLE_TEST_WITH_EYE_SERVICES
#define FABLE_TEST_WITH_EYE_RENDER_MESH
#define FABLE_TEST_WITH_EYE_ATTACH
#endif
#ifdef FABLE_TEST_WITH_EYE_RENDER_MESH
#define FABLE_TEST_WITH_EYE_BASICS
#define FABLE_TEST_WITH_EYE_PRIMITIVE
#define FABLE_TEST_WITH_EYE_MORPH
#endif
#ifdef FABLE_TEST_WITH_EYE_BASICS
#define FABLE_TEST_WITH_EYE_GEOMETRY
#define FABLE_TEST_WITH_EYE_STRINGS
#define FABLE_TEST_WITH_EYE_COLOURS
#endif
#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <excpt.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "engine/CEngineGraphic.h"
#define FABLE_RETAIL_CRGBCOLOUR
#include "engine/CRGBColour.h"
#include "engine/C3DVector.h"
class CCharString {
public:
    const char* text;
    CCharString();
#ifdef FABLE_TEST_WITH_EYE_STRINGS
    CCharString(const char* p,long length=-1);
#else
    CCharString(const char* p):text(p){}
#endif
    ~CCharString();
    const CCharString& operator=(const char*);
    const CCharString& operator=(const CCharString&);
};
#ifndef FABLE_TEST_WITH_EYE_STRINGS
inline CCharString::CCharString():text(""){}
inline CCharString::~CCharString(){}
inline const CCharString& CCharString::operator=(const char* p){text=p;return *this;}
inline const CCharString& CCharString::operator=(const CCharString& p){text=p.text;return *this;}
#endif
extern const CCharString EYE_LEFT_DUMMY_OBJECT_NAME("left"),EYE_RIGHT_DUMMY_OBJECT_NAME("right");
static const char* eyeText(const CCharString& value){
#ifdef FABLE_TEST_WITH_EYE_STRINGS
    return value.text ? *reinterpret_cast<const char* const*>(value.text):"";
#else
    return value.text;
#endif
}
class CEngineMeshEffect {};
template<class T>class CIVCountedPointer { public:T* object;CIVCountedPointer():object(0){}CIVCountedPointer(const CIVCountedPointer& b):object(b.object){}~CIVCountedPointer(){} };
class CEngineTextureMorph {};
namespace std {template<class T> class allocator {};template<class T,class A>class vector {public: void* first;void* last;void* limit;vector& operator=(const vector& other);};}
typedef std::vector<CEngineTextureMorph,std::allocator<CEngineTextureMorph> > MorphList;
static MorphList inputs;
class CEnginePrimitive {public: unsigned char raw[76];};
class CEnginePrimitiveMorphedStaticMesh : public CEnginePrimitive {
public:unsigned char tail[24];CEnginePrimitiveMorphedStaticMesh();~CEnginePrimitiveMorphedStaticMesh();
};
class CEnginePrimitiveAttachmentInfo {public:unsigned flags;CCharString parent;long pIndex;CCharString child;long cIndex;};
class CMatrix3x4 {public:float e[4][3];void SetFromVectorAndAngle(const C3DVector&,float);};
class CThingCreatureBase {public:unsigned char storage[300];const CEngineGraphic& GetEyeGraphic()const;};
namespace NGraphicAppearance {
enum EPrimitiveType { EYE_PRIMITIVE_MESH=1 };
class CPrimitive {public:CPrimitive(EPrimitiveType,long);int type;unsigned handle[2];long bank;~CPrimitive();};
class CGraphicAppearanceDrawInfo{public:unsigned char bytes[36];};
class CTCGraphicAppearance {public:
    unsigned char bytes[200];
    const CPrimitive* GetFirstPrimitiveWithDummyObject(const CCharString&)const;
    float GetFadeDistance()const;const CRGBColour GetTintColour()const;
    CIVCountedPointer<CEngineMeshEffect> GetPMeshEffect();
    CPrimitive* AddPersistentPrimitive(const CPrimitive&);
    void SetAttachedPrimitiveGraphics(CPrimitive*,const CEnginePrimitive&,CEnginePrimitiveAttachmentInfo&,const CPrimitive*);
}; }
using namespace NGraphicAppearance;
class CTCLook{public:unsigned char bytes[180];virtual bool OnAppearanceDraw(CTCGraphicAppearance&,const CGraphicAppearanceDrawInfo&);};
template<class T>static T& field(void* p,unsigned off) {return *reinterpret_cast<T*>(static_cast<char*>(p)+off);}
static unsigned seed,found,created,added,attached,morphed,meshes,ctors,dtors;
static float expectedFade=48.25f;
#ifdef FABLE_TEST_WITH_EYE_SERVICES
namespace NGlobalConsole { bool ForcePrimitiveFadeDistance; long PrimitiveFadeDistance; }
static unsigned long eyeFadeDefinition[24];
static unsigned forcedEyeDistances,definedEyeDistances;
#endif
static int ownerSide;static unsigned expectedTint=0xff2180ea;
#ifdef FABLE_TEST_WITH_EYE_COLOURS
static unsigned long eyeColourRoot[6],eyeColourNode[6],eyeEffectRoot[8],eyeEffectNode[8];
#endif
static bool doMorph;
static CThingCreatureBase creature;
#ifdef FABLE_TEST_WITH_EYE_GEOMETRY
static unsigned long creatureDef[180];static CEngineGraphic& graphic=*reinterpret_cast<CEngineGraphic*>(reinterpret_cast<char*>(creatureDef)+0x10e);
#else
static CEngineGraphic graphic;
#endif
static CTCGraphicAppearance appearance;
static unsigned char def[256],subject[192],dummy[2][16],retained[2][16];static CGraphicAppearanceDrawInfo info;
static float angleXY,angleYZ,scale;
static void check(bool yes,int l){if(!yes){printf("case %u assertion %d\n",seed,l);exit(1);}}
#define TEST(x) check((x),__LINE__)
#ifdef FABLE_TEST_WITH_EYE_MORPH
static unsigned long morphSourceWords[2][5],blendSourceWords[2][4];
static unsigned morphCopies, nestedCopies;
static void setupEyeMorph(){
    inputs.first=morphSourceWords;inputs.last=inputs.limit=morphSourceWords+2;
    for(unsigned k=0;k<2;++k) {
        morphSourceWords[k][0]=seed+k;morphSourceWords[k][1]=seed+17+k;
        for(unsigned j=0;j<4;++j)blendSourceWords[k][j]=seed+31*k+j;
        morphSourceWords[k][2]=reinterpret_cast<unsigned long>(blendSourceWords[k]);morphSourceWords[k][3]=morphSourceWords[k][4]=reinterpret_cast<unsigned long>(blendSourceWords[k]+4);
    }
}
static void checkEyeMorph(void* object) {
    if(!doMorph)return;
    unsigned long (*items)[5]=field<unsigned long(*)[5]>(object,0x4c);
    TEST(items && items!=morphSourceWords && field<void*>(object,0x50)==items+2);
    for(unsigned k=0;k<2;++k){
        TEST(items[k][0]==morphSourceWords[k][0] && items[k][1]==morphSourceWords[k][1]);
        unsigned long* blend=reinterpret_cast<unsigned long*>(items[k][2]);
        TEST(blend && blend!=blendSourceWords[k] && !memcmp(blend,blendSourceWords[k],16));++nestedCopies;
    }
    ++morphCopies;
}
#endif
static bool near(float x,double y){return fabs(x-y)<.00002;}
#ifndef FABLE_TEST_WITH_EYE_GEOMETRY
inline const CEngineGraphic& CThingCreatureBase::GetEyeGraphic() const{TEST(this==&creature);return graphic;}
#endif
#ifndef FABLE_TEST_WITH_EYE_PRIMITIVE
inline CPrimitive::CPrimitive(EPrimitiveType t,long b):type(t),bank(b){handle[0]=0;handle[1]=0;}
#endif
#ifndef FABLE_TEST_WITH_EYE_PRIMITIVE
inline CPrimitive::~CPrimitive(){}
#endif
#ifndef FABLE_TEST_WITH_EYE_MORPH
inline CEnginePrimitiveMorphedStaticMesh::CEnginePrimitiveMorphedStaticMesh(){memset(this,0,100);field<unsigned>(this,0)=10;++ctors;}
inline CEnginePrimitiveMorphedStaticMesh::~CEnginePrimitiveMorphedStaticMesh(){++dtors;}
template<> inline MorphList& MorphList::operator=(const MorphList& other){TEST(&other==&inputs);first=other.first;last=other.last;limit=other.limit;++morphed;return *this;}
#endif
#ifndef FABLE_TEST_WITH_EYE_ATTACH
inline const CPrimitive* CTCGraphicAppearance::GetFirstPrimitiveWithDummyObject(const CCharString& name)const{
    TEST(this==&appearance && found<2 && &name==(found?&EYE_RIGHT_DUMMY_OBJECT_NAME:&EYE_LEFT_DUMMY_OBJECT_NAME));
    ownerSide=found++;return (seed&(ownerSide?32:16))?reinterpret_cast<CPrimitive*>(dummy[ownerSide]):0;
}
#endif
#ifndef FABLE_TEST_WITH_EYE_SERVICES
inline float CTCGraphicAppearance::GetFadeDistance()const{TEST(this==&appearance);return expectedFade;}
#else
static void setupEyeFade(){
    field<void*>(&creature,0x70)=eyeFadeDefinition;
    field<float>(eyeFadeDefinition,0x48)=(int(seed%33)-16)*0.3125f;
    NGlobalConsole::ForcePrimitiveFadeDistance=(seed&4096)!=0;
    NGlobalConsole::PrimitiveFadeDistance=int(seed%101)-50;
    expectedFade=NGlobalConsole::ForcePrimitiveFadeDistance?float(NGlobalConsole::PrimitiveFadeDistance):field<float>(eyeFadeDefinition,0x48);
}
#endif
#ifndef FABLE_TEST_WITH_EYE_COLOURS
inline const CRGBColour CTCGraphicAppearance::GetTintColour() const{TEST(this==&appearance);return CRGBColour(33,128,234);}
inline CIVCountedPointer<CEngineMeshEffect> CTCGraphicAppearance::GetPMeshEffect(){TEST(this==&appearance);++meshes;return CIVCountedPointer<CEngineMeshEffect>();}
#endif
#ifndef FABLE_TEST_WITH_EYE_ATTACH
inline CPrimitive* CTCGraphicAppearance::AddPersistentPrimitive(const CPrimitive& p){
    TEST(this==&appearance && p.type==1 && p.bank==int(graphic.BankIndex) && !p.handle[1] && !(added&(1u<<ownerSide)));
    added|=1u<<ownerSide;return reinterpret_cast<CPrimitive*>(retained[ownerSide]);
}
#endif
#ifndef FABLE_TEST_WITH_EYE_GEOMETRY
inline void CMatrix3x4::SetFromVectorAndAngle(const C3DVector& n,float turns){
    const double a=turns*6.2831854820251465,c=cos(a),s=sin(a);const double v[]={n.X,n.Y,n.Z};
    for(int r=0;r<3;++r)for(int k=0;k<3;++k)e[r][k]=float((r==k?c:0)+(1-c)*v[r]*v[k]);
    e[1][0]+=float(s*v[2]);e[0][1]-=float(s*v[2]);e[2][0]-=float(s*v[1]);e[0][2]+=float(s*v[1]);e[2][1]+=float(s*v[0]);e[1][2]-=float(s*v[0]);
    e[3][0]=e[3][1]=e[3][2]=0;
}
#endif
static void checkEyeAttachment(CPrimitive*,const CEnginePrimitive&,const CEnginePrimitiveAttachmentInfo&,const CPrimitive*);
#ifdef FABLE_TEST_WITH_EYE_ATTACH
struct EyePrimitiveNode{EyePrimitiveNode* next;EyePrimitiveNode* prev;unsigned words[4];};
static EyePrimitiveNode eyeHead,eyeNodes[2];
static unsigned eyeBank[240],eyeStats[3][40],eyeEntry[3][14],eyeCounts[3][3],eyePrep[48];
static void* eyeBankRows[32],*eyeInfoHandles[3][2],*eyeEngineSlots[33],*eyeEngine[1];
static CPrimitive* expectedRetained[2];
static unsigned long eyeKeys[2],previousKey;static unsigned engineAttachments,newPrimitives;
static unsigned long eyeCrc(const char* s){unsigned long v=0;for(;*s;++s){v^=static_cast<unsigned char>(*s);for(unsigned j=0;j<8;++j)v=(v&1)?(v>>1)^0xedb88320u:v>>1;}return v;}
extern "C" void* eyePhysicalBank(){return eyeBank;}
extern "C" void* eyePhysicalPrepareInfo(){return eyePrep;}
extern "C" const void* eyeStatsHandle(const void* p){
    for(unsigned i=0;i<3;++i)if(p==eyeStats[i])return eyeInfoHandles[i];
    TEST(false);return 0;
}
extern "C" void eyeLookedUp(const void* m,unsigned long key){
    TEST(m==eyeStats[0]+18||m==eyeStats[1]+18||m==eyeStats[2]+18);
    TEST(key==eyeKeys[0]||key==eyeKeys[1]);if(key!=previousKey){TEST(found<2 && key==eyeKeys[found]);ownerSide=found++;previousKey=key;}
}
static void __fastcall eyeEngineAttach(void* engine,void*,char* handle,const CEnginePrimitive& mesh,
                                    const CEnginePrimitiveAttachmentInfo& info,const char* parentHandle,long bone,unsigned flags){
    TEST(engine==eyeEngine && bone==-1 && flags==unsigned(((seed&2048)?8:0)|((seed&4096)?0x800:0)));
    TEST(ownerSide==0 || ownerSide==1);
    CPrimitive* p=reinterpret_cast<CPrimitive*>(handle-4);
    CPrimitive* parent=reinterpret_cast<CPrimitive*>(const_cast<char*>(parentHandle)-4);
    if(!expectedRetained[ownerSide]){
        expectedRetained[ownerSide]=p;added|=1u<<ownerSide;++newPrimitives;
        TEST(p==reinterpret_cast<CPrimitive*>(eyeHead.prev->words));TEST(p->type==1 && p->bank==long(graphic.BankIndex) && !p->handle[1]);
    }
    checkEyeAttachment(p,mesh,info,parent);++engineAttachments;
}
static void setupEyeAttach(bool leftOld,bool rightOld){
    eyeKeys[0]=eyeCrc("left");eyeKeys[1]=eyeCrc("right");previousKey=0;
    eyeHead.next=eyeNodes;eyeHead.prev=eyeNodes+1;
    for(unsigned i=0;i<3;++i){
        if(i<2){eyeNodes[i].next=i?&eyeHead:eyeNodes+1;eyeNodes[i].prev=i?eyeNodes:&eyeHead;eyeNodes[i].words[0]=1;eyeNodes[i].words[3]=i+1;}
        eyeCounts[i][0]=15;eyeInfoHandles[i][0]=eyeStats[i];eyeInfoHandles[i][1]=eyeCounts[i];eyeEntry[i][0]=i<2?eyeKeys[i]:0;
        field<void*>(eyeStats[i],0x4c)=eyeEntry[i];field<unsigned>(eyeStats[i],0x50)=i<2 && (seed&(i?32:16));
    }
    for(unsigned b=0;b<32;++b)eyeBankRows[b]=(b==1?eyeStats[0]:b==2?eyeStats[1]:eyeStats[2]);
    field<void*>(eyeBank,0x380)=eyeBankRows;field<void*>(&appearance,0x38)=&eyeHead;field<void*>(&appearance,4)=&creature;
    field<unsigned char>(&appearance,0x59)=(seed&2048)?16:0;field<unsigned char>(&appearance,0x5b)=(seed&4096)?1:0;
    eyeEngine[0]=eyeEngineSlots;eyeEngineSlots[32]=reinterpret_cast<void*>(&eyeEngineAttach);field<void*>(eyePrep,0x34)=eyeEngine;
    expectedRetained[0]=leftOld?reinterpret_cast<CPrimitive*>(retained[0]):0;expectedRetained[1]=rightOld?reinterpret_cast<CPrimitive*>(retained[1]):0;
}
static CPrimitive* eyeDummyPtr(int i){return reinterpret_cast<CPrimitive*>(eyeNodes[i].words);}
static void finishEyeAttach(){
    for(unsigned i=0;i<3;++i)TEST(eyeCounts[i][0]==15);
    EyePrimitiveNode* node=eyeNodes[1].next;
    while(node!=&eyeHead){EyePrimitiveNode* next=node->next;reinterpret_cast<CPrimitive*>(node->words)->~CPrimitive();free(node);node=next;}
}
#else
static CPrimitive* eyeDummyPtr(int i){return reinterpret_cast<CPrimitive*>(dummy[i]);}
#endif
static void checkEyeAttachment(CPrimitive* p,const CEnginePrimitive& mesh,const CEnginePrimitiveAttachmentInfo& attachment,const CPrimitive* d){
#ifdef FABLE_TEST_WITH_EYE_ATTACH
    TEST(p==expectedRetained[ownerSide] && d==eyeDummyPtr(ownerSide));
#else
    TEST(p==reinterpret_cast<CPrimitive*>(retained[ownerSide]) && d==eyeDummyPtr(ownerSide));
#endif
    TEST(!(attached&(1u<<ownerSide)) && attachment.flags==4 && !attachment.pIndex && !attachment.cIndex && !*eyeText(attachment.child) && !strcmp(eyeText(attachment.parent),ownerSide?"right":"left"));
    void* m=const_cast<CEnginePrimitive*>(&mesh);
#ifdef FABLE_TEST_WITH_EYE_MORPH
    checkEyeMorph(m);
#endif
    TEST(field<unsigned>(m,0)==(doMorph?10u:8u) && field<unsigned>(m,12)==graphic.BankIndex);
#ifdef FABLE_TEST_WITH_EYE_SERVICES
    if(NGlobalConsole::ForcePrimitiveFadeDistance)++forcedEyeDistances;else ++definedEyeDistances;
#endif
    TEST(!field<float>(m,0x10)&&!field<float>(m,0x14)&&!field<float>(m,0x18)&&near(field<float>(m,0x1c),graphic.RenderSizeX*scale)&&field<float>(m,0x20)==expectedFade);
    TEST(!field<void*>(m,0x3c)&&field<unsigned>(m,0x40)==0x26170603 && field<unsigned>(m,0x44)==expectedTint && field<unsigned char>(m,0x48)==127 && (field<unsigned char>(m,0x49)&1));
    const double a=angleXY*6.2831854820251465,b=angleYZ*6.2831854820251465;
    const C3DVector& up=field<C3DVector>(m,0x24);const C3DVector& forward=field<C3DVector>(m,0x30);
    TEST(near(up.X,sin(a)*sin(b))&&near(up.Y,cos(a)*sin(b))&&near(up.Z,cos(b)));
    TEST(near(forward.X,sin(a)*cos(b))&&near(forward.Y,cos(a)*cos(b))&&near(forward.Z,-sin(b)));
    attached|=1u<<ownerSide;
}
#ifndef FABLE_TEST_WITH_EYE_ATTACH
inline void CTCGraphicAppearance::SetAttachedPrimitiveGraphics(CPrimitive* p,const CEnginePrimitive& mesh,CEnginePrimitiveAttachmentInfo& attachment,const CPrimitive* d){TEST(this==&appearance);checkEyeAttachment(p,mesh,attachment,d);}
#endif
static bool invoke(){return reinterpret_cast<CTCLook*>(subject)->CTCLook::OnAppearanceDraw(appearance,info);}
struct NativeFault {unsigned code,flags;void* nested;void* instruction;unsigned count;unsigned parameters[15];};
struct ExceptionInfo {NativeFault* record;void* context;};
static unsigned rightOnlyFaults,normalCases;
static int expectedWrite(const ExceptionInfo* info) {
    const NativeFault& fault=*info->record;
    return fault.code==0xc0000005u && fault.count>=2 && fault.parameters[0]==1 && fault.parameters[1]>=0x24 && fault.parameters[1]<0x3c;
}
static bool invokeRightOnly(){__try {invoke();return false;}__except(expectedWrite(reinterpret_cast<const ExceptionInfo*>(GetExceptionInformation()))){++rightOnlyFaults;return true;}}
static void sanityEyeOwners(){
#ifndef FABLE_TEST_WITH_EYE_SERVICES
    TEST(appearance.GetFadeDistance()==48.25f);
#endif
    seed=16;ownerSide=0;angleXY=angleYZ=0;scale=1;graphic.RenderSizeX=2.5f;graphic.BankIndex=1;doMorph=false;
#ifndef FABLE_TEST_WITH_EYE_STRINGS
    CCharString name,copy;name="left";copy=name;TEST(!strcmp(copy.text,"left"));
#endif
#ifndef FABLE_TEST_WITH_EYE_GEOMETRY
    TEST(&creature.GetEyeGraphic()==&graphic);
    C3DVector axis(0,0,1);CMatrix3x4 rotation;rotation.SetFromVectorAndAngle(axis,0.25f);
    TEST(near(rotation.e[0][0],0)&&near(rotation.e[1][0],1));
#endif
#ifndef FABLE_TEST_WITH_EYE_COLOURS
    TEST(appearance.GetTintColour().IntValue==0xff2180ea && !appearance.GetPMeshEffect().object);
#endif
#ifndef FABLE_TEST_WITH_EYE_MORPH
    {CEnginePrimitiveMorphedStaticMesh morph;TEST(field<unsigned>(&morph,0)==10);}
    {MorphList morph;morph=inputs;TEST(morph.first==inputs.first);}
#endif
#ifndef FABLE_TEST_WITH_EYE_ATTACH
    found=0;added=0;attached=0;
    TEST(appearance.GetFirstPrimitiveWithDummyObject(EYE_LEFT_DUMMY_OBJECT_NAME)==reinterpret_cast<CPrimitive*>(dummy[0]));
    CPrimitive p(EYE_PRIMITIVE_MESH,1);TEST(appearance.AddPersistentPrimitive(p)==reinterpret_cast<CPrimitive*>(retained[0]));
    CEnginePrimitive mesh;memset(&mesh,0,sizeof(mesh));field<unsigned>(&mesh,0)=8;field<unsigned>(&mesh,12)=1;
    field<float>(&mesh,0x1c)=2.5f;field<float>(&mesh,0x20)=48.25f;field<float>(&mesh,0x2c)=1;field<float>(&mesh,0x34)=1;
    field<unsigned>(&mesh,0x40)=0x26170603;field<unsigned>(&mesh,0x44)=0xff2180ea;field<unsigned char>(&mesh,0x48)=127;field<unsigned char>(&mesh,0x49)=1;
    CEnginePrimitiveAttachmentInfo attach;attach.flags=4;attach.parent=EYE_LEFT_DUMMY_OBJECT_NAME;attach.pIndex=attach.cIndex=0;
    appearance.SetAttachedPrimitiveGraphics(reinterpret_cast<CPrimitive*>(retained[0]),mesh,attach,reinterpret_cast<CPrimitive*>(dummy[0]));
    TEST(attached==1);
#endif
}
int main(int argc,char**){
#ifdef FABLE_TEST_WITH_EYE_GEOMETRY
    field<void*>(&creature,0xe0)=creatureDef;
#endif
    sanityEyeOwners();
    const bool faults=argc>1;
    for(seed=0;seed<16384;++seed){
        bool draw=(seed&1)!=0,present=(seed&2)!=0,dead=(seed&4)!=0,bank=(seed&8)!=0,left=(seed&16)!=0,right=(seed&32)!=0,leftOld=(seed&64)!=0,rightOld=(seed&128)!=0;
        bool active=draw&&present&&!dead&&bank;
        if((active&&!left&&right)!=faults)continue;
#ifdef FABLE_TEST_WITH_EYE_COLOURS
        const bool coloured=(seed&1024)!=0;
        field<void*>(&appearance,0x18)=eyeColourRoot;field<unsigned>(&appearance,0x1c)=coloured;
        eyeColourRoot[1]=coloured?reinterpret_cast<unsigned long>(eyeColourNode):0;
        eyeColourRoot[2]=eyeColourRoot[3]=reinterpret_cast<unsigned long>(coloured?eyeColourNode:eyeColourRoot);
        eyeColourNode[1]=reinterpret_cast<unsigned long>(eyeColourRoot);eyeColourNode[5]=0xff2180ea;expectedTint=coloured?0xff2180ea:0xffffffff;
        field<void*>(&appearance,0xc)=eyeEffectRoot;field<unsigned>(&appearance,0x10)=0;
        eyeEffectRoot[2]=eyeEffectRoot[3]=reinterpret_cast<unsigned long>(eyeEffectRoot);
#endif
        found=created=added=attached=meshes=morphed=ctors=dtors=0;ownerSide=-1;
        graphic.BankIndex=bank?17+((seed>>11)&3):0;graphic.RenderSizeX=1.5f+float((seed>>12)&3);
        scale=2.0f+float(seed%3);field<float>(&creature,0x9c)=scale;field<unsigned char>(&creature,0x91)=dead;
        field<void*>(subject,4)=present?&creature:0;field<void*>(subject,8)=def;field<bool>(def,0x4f)=draw;
        angleXY=(int(seed%15)-7)/16.0f;angleYZ=(int((seed>>6)%11)-5)/16.0f;field<float>(subject,0x28)=angleXY;field<float>(subject,0x2c)=angleYZ;
        field<void*>(subject,0x78)=leftOld?retained[0]:0;field<void*>(subject,0x7c)=rightOld?retained[1]:0;
        field<unsigned>(&appearance,0x40)=0x26170603;field<unsigned char>(&appearance,0x5a)=127;
        field<unsigned>(&info,0x1c)=seed>>8;field<bool>(&info,0x21)=(seed&256)!=0;field<void*>(&info,0x10)=(seed&512)?&inputs:0;doMorph=(seed&768)==768;
#ifdef FABLE_TEST_WITH_EYE_ATTACH
#ifdef FABLE_TEST_WITH_EYE_SERVICES
        setupEyeFade();
#endif
        setupEyeAttach(leftOld,rightOld);
#endif
        if(faults){TEST(invokeRightOnly());continue;}
#ifdef FABLE_TEST_WITH_EYE_MORPH
        setupEyeMorph();
#endif
        bool result=invoke();
        TEST(result==(!draw||((active?left:leftOld)||(active?right:rightOld))));
        #ifndef FABLE_TEST_WITH_EYE_COLOURS
        TEST(meshes==unsigned(active&&left));
#endif
        TEST(found==(active?2u:0u));
#ifndef FABLE_TEST_WITH_EYE_MORPH
        TEST(ctors==unsigned(active)&&dtors==ctors&&morphed==unsigned(active&&left&&doMorph));
#endif
        TEST(attached==(active?unsigned(left)+(unsigned(right)<<1):0u) && added==(active?unsigned(left&&!leftOld)+(unsigned(right&&!rightOld)<<1):0u));
#ifdef FABLE_TEST_WITH_EYE_ATTACH
        TEST(field<void*>(subject,0x78)==((active?left:leftOld)?expectedRetained[0]:0)&&field<void*>(subject,0x7c)==((active?right:rightOld)?expectedRetained[1]:0));finishEyeAttach();
#else
        TEST(field<void*>(subject,0x78)==((active?left:leftOld)?retained[0]:0)&&field<void*>(subject,0x7c)==((active?right:rightOld)?retained[1]:0));
#endif
        ++normalCases;
    }
#ifdef FABLE_TEST_WITH_EYE_MORPH
    if(!faults){TEST(morphCopies && nestedCopies==2*morphCopies);printf("%u copied morph vectors, %u deep-copied blends\n",morphCopies,nestedCopies);}
#endif
#ifdef FABLE_TEST_WITH_EYE_ATTACH
    if(!faults){TEST(engineAttachments && newPrimitives);printf("%u virtual engine attachments, %u persistent list insertions\n",engineAttachments,newPrimitives);}
#endif
#ifdef FABLE_TEST_WITH_EYE_SERVICES
    if(!faults){TEST(forcedEyeDistances && definedEyeDistances);printf("%u forced and %u definition eye distances\n",forcedEyeDistances,definedEyeDistances);}
#endif
    if(faults){TEST(rightOnlyFaults==256);printf("%u right-only dummy writes to the null mesh orientation captured\n",rightOnlyFaults);}
    else {TEST(normalCases==16128);printf("%u optimized eye-appearance cases\n007542b0_TEST PASS\n",normalCases);}
    return 0;
}

