// Exercise the checked row through its shared classes and real CPersistContext template dispatch.
#define FABLE_RETAIL_SHOP_STRING_DATA_CTORS26
#define FABLE_RETAIL_SHOVE_STRING_CLEANUP_PASS23
#define FABLE_RETAIL_CCHARSTRINGDATA_FRIEND
// Leaf: ?DatabaseSerialise@CPSCSingleSprite@NParticleEngine@@UAEXAAVCPersistContext@@ABVCEmitterDatabaseSerialiseInfo@2@@Z
// Flags: none
#define FABLE_RETAIL_CPSCSINGLESPRITE_MEMBERS
#define FABLE_RETAIL_CPSCSPLINEBASE_MEMBERS
#define FABLE_RETAIL_CPSCSPLINEBASE_PASS23
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CRGBCOLOUR
#define FABLE_RETAIL_CPARTICLEEMITTERMANAGER_BULLETTIME_PASS23
#define FABLE_RETAIL_CPARTICLEEMITTERMANAGER_DEFAULTBLEND
#define FABLE_RETAIL_CSYMBOLMAP
#define FABLE_RETAIL_SPRITE_DATABASE_UPDATE_PARAM_PASS31

#define FABLE_RETAIL_CPERSISTCONTEXT
#define FABLE_RETAIL_CPERSISTCONTEXT_NAMED_DEFAULTS
#define FABLE_RETAIL_CPERSISTCONTEXT_GETDEFAULTVAL_BODY
#define FABLE_RETAIL_CPERSISTTRAITS
#define FABLE_RETAIL_CPERSISTTRAITS_BINARYIN_BODY
#include "fable_string.h"
#include "stlport/fable_containers.h"
#define FABLE_RETAIL_CRGBCOLOUR_CTOR4_INITIALISE
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#include "engine/CMemoryDataInputStream.h"
#include "engine/CDataOutputStream.h"
#define FABLE_RETAIL_PASS22_CPSCLIGHT_DATABASE_SERIALISE
#include "engine/CPersistTraits.h"
#define FABLE_RETAIL_CPERSISTCONTEXT_TRANSFER_BODY
#include "engine/CPersistContext.h"
#undef FABLE_RETAIL_PASS22_CPSCLIGHT_DATABASE_SERIALISE
#include "engine/CPSCSingleSprite.h"
#include "engine/CParticleUpdateParameters.h"
#include "engine/CSymbolMap.h"
#include "engine/CParticleEmitterManager.h"
#include "engine/NParticleEngine_CEmitterDatabaseSerialiseInfo.h"
namespace NParticleEngine {
void CPSCSingleSprite::DatabaseSerialise(CPersistContext& context, const CEmitterDatabaseSerialiseInfo& info)
{
    CPSCSplineBase::DatabaseSerialise(context, info);
    if (context.IsSaving()) {
        CCharString sprite_name;
        const CSymbolMap::CSymbolInfo* psprite_symbol_info =
            info.GraphicSymbols.FindFirstSymbolWithVal("EEngineGraphic", SpriteBankIndex);
        if (psprite_symbol_info)
            sprite_name = psprite_symbol_info->EntryName;
        context.Transfer("SpriteName", sprite_name);
        CCharString trail_name;
        const CSymbolMap::CSymbolInfo* ptrail_symbol_info =
            info.GraphicSymbols.FindFirstSymbolWithVal("EEngineGraphic", TrailBankIndex);
        if (ptrail_symbol_info)
            trail_name = ptrail_symbol_info->EntryName;
        context.Transfer("TrailName", trail_name);
        context.Transfer("PositionParam", PositionParam);
    } else {
        CCharString sprite_name;
        context.Transfer("SpriteName", sprite_name);
        if (info.GraphicSymbols.SymbolExists(sprite_name))
            SpriteBankIndex = info.GraphicSymbols.GetSymbolSLONG(sprite_name);
        else
            SpriteBankIndex = 0;
        CCharString trail_name;
        context.Transfer("TrailName", trail_name);
        if (info.GraphicSymbols.SymbolExists(trail_name))
            TrailBankIndex = info.GraphicSymbols.GetSymbolSLONG(trail_name);
        else
            TrailBankIndex = 0;
        CCharString temp;
        context.Transfer("PositionParam", temp);
        PositionParam = MAKE_UPDATE_PARAM_FROM_BASE(0, temp);
    }
    {
        bool temp = ForceAnimationTime;
        context.Transfer("ForceAnimationTime", temp, false);
        ForceAnimationTime = temp;
    }
    context.Transfer("AnimationTimeSecs", AnimationTimeSecs);
    context.Transfer("StartRenderSize", StartRenderSize);
    context.Transfer("EndRenderSize", EndRenderSize);
    context.Transfer("StartColour", StartColour, CRGBColour(0xff, 0xff, 0xff, 0xff));
    context.Transfer("MidColour", MidColour, CRGBColour(0xff, 0xff, 0xff, 0xff));
    context.Transfer("EndColour", EndColour, CRGBColour(0xff, 0xff, 0xff, 0xff));
    context.Transfer("UseStartColour", UseStartColour, true);
    context.Transfer("UseMidColour", UseMidColour, false);
    context.Transfer("UseEndColour", UseEndColour, true);
    context.Transfer("BlendMode", BlendMode, GetParticleEmitterManager().GetDefaultBlendMode());
    context.Transfer("BlendOp", BlendOp, GetParticleEmitterManager().GetDefaultBlendOp());
    context.Transfer("TrailBlendMode", TrailBlendMode, 4L);
    context.Transfer("TrailBlendOp", TrailBlendOp, GetParticleEmitterManager().GetDefaultBlendOp());
    {
        bool temp = FaceMe2D;
        context.Transfer("FaceMe2D", temp, false);
        FaceMe2D = temp;
    }
    {
        bool temp = FaceMe3D;
        context.Transfer("FaceMe3D", temp, false);
        FaceMe3D = temp;
    }
    {
        bool temp = CrossedSprites;
        context.Transfer("CrossedSprites", temp, false);
        CrossedSprites = temp;
    }
    context.Transfer("InitialAngle", InitialAngle);
    context.Transfer("SpriteAlignment", SpriteAlignment);
    {
        bool temp = RotateAroundCentre;
        context.Transfer("RotateAroundCentre", temp, false);
        RotateAroundCentre = temp;
    }
    context.Transfer("NoCrossedSprites", NoCrossedSprites);
    context.Transfer("FadeInEndInteger", FadeInEndInteger);
    context.Transfer("FadeOutBeginInteger", FadeOutBeginInteger);
    {
        bool temp = AlphaFadeEnable;
        context.Transfer("AlphaFadeEnable", temp, false);
        AlphaFadeEnable = temp;
    }
    context.Transfer("AlphaFadeMinimum", AlphaFadeMinimum);
    {
        bool temp = SizeFadeEnable;
        context.Transfer("SizeFadeEnable", temp, false);
        SizeFadeEnable = temp;
    }
    context.Transfer("SizeFadeMinimum", SizeFadeMinimum);
    {
        bool temp = SelfIlluminating;
        context.Transfer("SelfIlluminating", temp, false);
        SelfIlluminating = temp;
    }
    context.Transfer("TrailWidth", TrailWidth);
    context.Transfer("MaxTrailLength", MaxTrailLength);
    {
        bool temp = StayWithEmitter;
        context.Transfer("StayWithEmitter", temp, false);
        StayWithEmitter = temp;
    }
    context.Transfer("UsePosition", UsePosition, true);
    context.Transfer("UseSplinePoints", UseSplinePoints, false);
}
}

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define CHECK(expr) do { if(!(expr)) { printf("failed at line %d, key %d, case %d\n",__LINE__,slot,scenario); exit(1); } } while(0)
static int slot,scenario;
static int lookup_count,exists_count,read_count,crc_count,manager_count,base_calls;
using namespace NParticleEngine;
CBaseClass::CBaseClass() {}
CBaseClass::~CBaseClass() {}
CBaseClassNonCopyable::CBaseClassNonCopyable() {}
CBaseClassNonCopyable::~CBaseClassNonCopyable() {}
const char CCharString::NullChar=0;
template<class T> void CBasicString<T>::SetString(const T* src,unsigned long n){
 PData=new T[n+1];memcpy(PData,src,n*sizeof(T));PData[n]=0;StringLength=n;DataLength=n+1;
}
CCharString::CCharString():PStringData(0) {}
CCharString::CCharString(const char* text,long len):PStringData(0){
 if(len<0)len=strlen(text);if(len)PStringData=new CCharStringData(text,len);
}
CCharString::CCharString(const CCharString& s):PStringData(s.PStringData){if(PStringData)++PStringData->NoRefs;}
CCharString::~CCharString(){if(PStringData && --PStringData->NoRefs==0)delete PStringData;}
const CCharString& CCharString::operator=(const CCharString& v){
 if(v.PStringData)++v.PStringData->NoRefs;
 if(PStringData && --PStringData->NoRefs==0)delete PStringData;
 PStringData=v.PStringData;return *this;
}
static unsigned long crc(const unsigned char* data,unsigned long n) {
 unsigned long v=0;
 for(unsigned long k=0;k<n;++k){v^=data[k]; for(int j=0;j<8;++j)v=(v>>1)^((v&1)?0xedb88320UL:0);}
 return v;
}
unsigned long FABLE_FASTCALL CCRC::Calc(unsigned long seed,const void* data,unsigned long n) {
 ++crc_count;CHECK(seed==0 && data && strlen((const char*)data)==n);return crc((const unsigned char*)data,n);
}
CSymbolMap::CSymbolMap() {}
CSymbolMap::~CSymbolMap() {}
static const CSymbolMap* graphics;
static CSymbolMap::CSymbolInfo sprite_info,trail_info;
static bool have_sprite,have_trail;
const CSymbolMap::CSymbolInfo* CSymbolMap::FindFirstSymbolWithVal(const CCharString& group,long v)const{
 CHECK(this==graphics && strcmp(group.GetAsCharArray(),"EEngineGraphic")==0);
 ++lookup_count;if(v==73)return have_sprite?&sprite_info:0;CHECK(v==42);return have_trail?&trail_info:0;
}
bool CSymbolMap::SymbolExists(const CCharString& name)const {
 CHECK(this==graphics);++exists_count;
 if(!strcmp(name.GetAsCharArray(),"sprite"))return have_sprite;
 if(!strcmp(name.GetAsCharArray(),"trail"))return have_trail;
 CHECK(!name.GetLength());return false;
}
long CSymbolMap::GetSymbolSLONG(const CCharString& name)const {
 CHECK(this==graphics);++read_count;
 if(!strcmp(name.GetAsCharArray(),"sprite"))return 73;
 CHECK(!strcmp(name.GetAsCharArray(),"trail"));return 42;
}
CParticleEmitterManager& FABLE_FASTCALL NParticleEngine::GetParticleEmitterManager(){
 ++manager_count;static CParticleEmitterManager manager;return manager;
}
CPSCSplineBase::CPSCSplineBase() {}
CPSCSplineBase::~CPSCSplineBase() {}
CPSCSingleSprite::CPSCSingleSprite() {}
CPSCSingleSprite::~CPSCSingleSprite() {}
CEnginePrimitiveSpriteTrail::CEnginePrimitiveSpriteTrail():CEnginePrimitive((EEnginePrimitiveType)0,(EEngineInterpolationSet)0) {}
class TestContext:public CPersistContext {
public:void Streams(CMemoryDataInputStream& in,CDataOutputStream& out){PLoadStream=&in;PSaveStream=&out;}
 void Set(EMode m,bool defaults){Mode=m;UseDefaults=defaults;}
};
static const CEmitterDatabaseSerialiseInfo* expected_info;
static CPersistContext* expected_context;
static CPSCSplineBase* expected_sprite;
void CPSCSplineBase::DatabaseSerialise(CPersistContext& ctx,const CEmitterDatabaseSerialiseInfo& info){
 CHECK(!slot && !base_calls && this==expected_sprite && &ctx==expected_context && &info==expected_info);++base_calls;
}
struct Field {const char* name;char kind;long def;};
static const Field fields[]={
 {"SpriteName",'s',0},
 {"TrailName",'s',0},
 {"PositionParam",'u',0},
 {"ForceAnimationTime",'b',0},
 {"AnimationTimeSecs",'f',0},
 {"StartRenderSize",'f',0},
 {"EndRenderSize",'f',0},
 {"StartColour",'c',0},
 {"MidColour",'c',0},
 {"EndColour",'c',0},
 {"UseStartColour",'b',1},
 {"UseMidColour",'b',0},
 {"UseEndColour",'b',1},
 {"BlendMode",'j',2},
 {"BlendOp",'j',0},
 {"TrailBlendMode",'j',4},
 {"TrailBlendOp",'j',0},
 {"FaceMe2D",'b',0},
 {"FaceMe3D",'b',0},
 {"CrossedSprites",'b',0},
 {"InitialAngle",'f',0},
 {"SpriteAlignment",'j',0},
 {"RotateAroundCentre",'b',0},
 {"NoCrossedSprites",'j',0},
 {"FadeInEndInteger",'j',0},
 {"FadeOutBeginInteger",'j',0},
 {"AlphaFadeEnable",'b',0},
 {"AlphaFadeMinimum",'f',0},
 {"SizeFadeEnable",'b',0},
 {"SizeFadeMinimum",'f',0},
 {"SelfIlluminating",'b',0},
 {"TrailWidth",'f',0},
 {"MaxTrailLength",'j',0},
 {"StayWithEmitter",'b',0},
 {"UsePosition",'b',1},
 {"UseSplinePoints",'b',0},
};

const int nfields=sizeof(fields)/sizeof(fields[0]);
static bool flag(int i,int variant){return ((unsigned(i)>>(variant%4))&1)!=0 ^ ((variant&4)!=0);}
static float number_f(int i,int v){return 80.5f+i+v*50;}
static long number_j(int i,int v){return 301+i+v*50;}
static CRGBColour colour(int i,int v){return CRGBColour(20+i+v,140-i,201+v,110+i);}
static bool same(const CRGBColour& x,const CRGBColour& y){return x.B==y.B && x.G==y.G && x.R==y.R && x.A==y.A;}
static const char* position_name="socket_position";
class TestSprite:public CPSCSingleSprite {
public:
 void Seed(int v){
   SpriteBankIndex=73;TrailBankIndex=42;PositionParam=0x13579bdf;
   ForceAnimationTime=flag(3,v);
   AnimationTimeSecs=number_f(4,v);
   StartRenderSize=number_f(5,v);
   EndRenderSize=number_f(6,v);
   StartColour=colour(7,v);
   MidColour=colour(8,v);
   EndColour=colour(9,v);
   UseStartColour=flag(10,v);
   UseMidColour=flag(11,v);
   UseEndColour=flag(12,v);
   BlendMode=number_j(13,v);
   BlendOp=number_j(14,v);
   TrailBlendMode=number_j(15,v);
   TrailBlendOp=number_j(16,v);
   FaceMe2D=flag(17,v);
   FaceMe3D=flag(18,v);
   CrossedSprites=flag(19,v);
   InitialAngle=number_f(20,v);
   SpriteAlignment=number_j(21,v);
   RotateAroundCentre=flag(22,v);
   NoCrossedSprites=number_j(23,v);
   FadeInEndInteger=number_j(24,v);
   FadeOutBeginInteger=number_j(25,v);
   AlphaFadeEnable=flag(26,v);
   AlphaFadeMinimum=number_f(27,v);
   SizeFadeEnable=flag(28,v);
   SizeFadeMinimum=number_f(29,v);
   SelfIlluminating=flag(30,v);
   TrailWidth=number_f(31,v);
   MaxTrailLength=number_j(32,v);
   StayWithEmitter=flag(33,v);
   UsePosition=flag(34,v);
   UseSplinePoints=flag(35,v);
   EnteringTimelineEnd=true;StayWithEmitterIntFactor=927;
   // The seven unused bits share the retail byte containing StayWithEmitter.
   unsigned char* bytes=reinterpret_cast<unsigned char*>(this);
   bytes[0x94]=(bytes[0x94]&1)|0xaa;
 }
 void Verify(bool saved,bool clear,int v){
   CHECK((reinterpret_cast<const unsigned char*>(this)[0x94]&0xfe)==0xaa);
   CHECK(EnteringTimelineEnd && StayWithEmitterIntFactor==927);
   CHECK(SpriteBankIndex==(saved||(!clear && have_sprite)?73:0));CHECK(TrailBankIndex==(saved||(!clear && have_trail)?42:0));CHECK(PositionParam==(saved?0x13579bdfUL:clear?0:crc((const unsigned char*)position_name,strlen(position_name))));
   CHECK(ForceAnimationTime==(clear ? 0 : flag(3,v)));
   CHECK(AnimationTimeSecs==(clear ? 0 : number_f(4,v)));
   CHECK(StartRenderSize==(clear ? 0 : number_f(5,v)));
   CHECK(EndRenderSize==(clear ? 0 : number_f(6,v)));
   CHECK(same(StartColour,(clear ? CRGBColour(255,255,255,255) : colour(7,v))));
   CHECK(same(MidColour,(clear ? CRGBColour(255,255,255,255) : colour(8,v))));
   CHECK(same(EndColour,(clear ? CRGBColour(255,255,255,255) : colour(9,v))));
   CHECK(UseStartColour==(clear ? 1 : flag(10,v)));
   CHECK(UseMidColour==(clear ? 0 : flag(11,v)));
   CHECK(UseEndColour==(clear ? 1 : flag(12,v)));
   CHECK(BlendMode==(clear ? 2 : number_j(13,v)));
   CHECK(BlendOp==(clear ? 0 : number_j(14,v)));
   CHECK(TrailBlendMode==(clear ? 4 : number_j(15,v)));
   CHECK(TrailBlendOp==(clear ? 0 : number_j(16,v)));
   CHECK(FaceMe2D==(clear ? 0 : flag(17,v)));
   CHECK(FaceMe3D==(clear ? 0 : flag(18,v)));
   CHECK(CrossedSprites==(clear ? 0 : flag(19,v)));
   CHECK(InitialAngle==(clear ? 0 : number_f(20,v)));
   CHECK(SpriteAlignment==(clear ? 0 : number_j(21,v)));
   CHECK(RotateAroundCentre==(clear ? 0 : flag(22,v)));
   CHECK(NoCrossedSprites==(clear ? 0 : number_j(23,v)));
   CHECK(FadeInEndInteger==(clear ? 0 : number_j(24,v)));
   CHECK(FadeOutBeginInteger==(clear ? 0 : number_j(25,v)));
   CHECK(AlphaFadeEnable==(clear ? 0 : flag(26,v)));
   CHECK(AlphaFadeMinimum==(clear ? 0 : number_f(27,v)));
   CHECK(SizeFadeEnable==(clear ? 0 : flag(28,v)));
   CHECK(SizeFadeMinimum==(clear ? 0 : number_f(29,v)));
   CHECK(SelfIlluminating==(clear ? 0 : flag(30,v)));
   CHECK(TrailWidth==(clear ? 0 : number_f(31,v)));
   CHECK(MaxTrailLength==(clear ? 0 : number_j(32,v)));
   CHECK(StayWithEmitter==(clear ? 0 : flag(33,v)));
   CHECK(UsePosition==(clear ? 1 : flag(34,v)));
   CHECK(UseSplinePoints==(clear ? 0 : flag(35,v)));
 }
};

static int variant;
void CPersistContext::CheckCRC(const char* name) {
 CHECK(base_calls==1 && slot<nfields && !strcmp(fields[slot].name,name));++slot;
}
// The component passes its actual type through its original virtual slot.
template<class T> static const void* typeToken() { static char token; return &token; }
static const void* seenType;
static void* seenObject;
template<class T> static T& typed(CPersistContext& context, CPersistContext_TransferableComponentGenericType& item) {
 CCharString scratch;
 seenType=0; seenObject=0;
 item.TransferOut(context,scratch);
 CHECK(seenType==typeToken<T>() && seenObject);
 return *static_cast<T*>(seenObject);
}
void CPersistContext::TransferObjectSaveText(const char* name,CPersistContext_TransferableComponentGenericType& item){
 int i=slot-1;CHECK(i>=0 && !strcmp(name,fields[i].name));switch(fields[i].kind){
 case 's':CHECK(!strcmp(typed<CCharString>(*this,item).GetAsCharArray(),i==0?(have_sprite?"sprite":""):(have_trail?"trail":"")));break;
 case 'u':CHECK(typed<unsigned long>(*this,item)==0x13579bdfUL);break;
 case 'f':CHECK(typed<float>(*this,item)==number_f(i,variant));break;
 case 'j':CHECK(typed<long>(*this,item)==number_j(i,variant));break;
 case 'c':CHECK(same(typed<CRGBColour>(*this,item),colour(i,variant)));break;
 case 'b':CHECK(typed<bool>(*this,item)==flag(i,variant));break;
 default:CHECK(false);
 }
}
void CPersistContext::TransferObjectLoadText(const char* name,CPersistContext_TransferableComponentGenericType& item) {
 int i=slot-1;CHECK(i>=0 && !strcmp(name,fields[i].name));bool defaults=UseDefaults;
 switch(fields[i].kind){
 case 's':case 'u': {CCharString& v=typed<CCharString>(*this,item);CHECK(!v.GetLength());
  v=CCharString(i==0?"sprite":i==1?"trail":position_name);break;}
 case 'f':{float& v=typed<float>(*this,item);CHECK(v==(defaults?0:number_f(i,0)));v=number_f(i,variant);break;}
 case 'j':{long& v=typed<long>(*this,item);CHECK(v==(defaults?fields[i].def:number_j(i,0)));v=number_j(i,variant);break;}
 case 'c':{CRGBColour& v=typed<CRGBColour>(*this,item);CHECK(same(v,defaults?CRGBColour(255,255,255,255):colour(i,0)));v=colour(i,variant);break;}
 case 'b':{bool& v=typed<bool>(*this,item);CHECK(v==(defaults?fields[i].def!=0:flag(i,0)));v=flag(i,variant);break;}
 default:CHECK(false);
 }
}
template<class T> void CPersistContext_TransferableComponent<T>::TransferOut(CPersistContext&,CCharString&){seenType=typeToken<T>();seenObject=Object;}
template<class T> void CPersistContext_TransferableComponent<T>::TransferIn(CPersistContext&,CStringParser&){CHECK(false);}

struct Buffer { unsigned char bytes[512];long size;Buffer():size(0){}
 void Add(const void* v,long n){ CHECK(n>=0 && size+n<=sizeof(bytes));memcpy(bytes+size,v,n);size+=n; }
 void Str(const char* v){Add(v,strlen(v)+1);}
};
static Buffer binary;
static void MakeExpected(bool save){
 binary.size=0;
 for(int i=0;i<nfields;++i)switch(fields[i].kind){
  case 's':binary.Str(i==0?(save&&!have_sprite?"":"sprite"):(save&&!have_trail?"":"trail"));break;
  case 'u':if(save){unsigned long p=0x13579bdfUL;binary.Add(&p,4);}else binary.Str(position_name);break;
  case 'c':{CRGBColour c=colour(i,variant);binary.Add(&c,4);break;}
  case 'f':{float f=number_f(i,variant);binary.Add(&f,4);break;}
  case 'j':{long j=number_j(i,variant);binary.Add(&j,4);break;}
  case 'b':{unsigned char b=flag(i,variant)?1:0;binary.Add(&b,1);break;}
  default:CHECK(false);
 }
}
class TestOutput:public CDataOutputStream {
public:Buffer collected;
 void SetPosition(unsigned long){abort();} unsigned long GetPosition()const{return collected.size;}
 void Close(){abort();} void Write(const void* p,long n){collected.Add(p,n);}
};
CDataStream::~CDataStream(){}
CDataOutputStream::~CDataOutputStream(){}
CDataInputStream::CDataInputStream():StreamPos(0),StreamSize(binary.size),CurrentSourcePtr(binary.bytes),SourceChunkStreamPos(0),SourceChunkBytesRemaining(binary.size){}
CCharString CMemoryDataInputStream::ReadNullTerminatedString(){
 char chars[90];long count=0;
 do {CHECK(count<sizeof(chars));Read(chars+count,1);}while(chars[count++]);
 return CCharString(chars,count-1);
}
void CDataInputStream::Close(){abort();}
void CDataInputStream::SetPosition(unsigned long){abort();}
void CDataInputStream::ReadCompressed(void*,long){abort();}
void CDataInputStream::ReadZlibCompressed(void*,long){abort();}
CCharString CDataInputStream::ReadNullTerminatedString(){abort();}
CWideString CDataInputStream::ReadNullTerminatedWString(){abort();}
void CDataInputStream::InternalReadNextSourceChunk(const unsigned char*&,long&){abort();}
bool CDataInputStream::NeedsBufferedRead(long){abort();}
void CDataInputStream::InternalReadUnbuffered(unsigned char*,long){abort();}
void CMemoryDataInputStream::ReadCompressed(void*,long){abort();}
CWideString CMemoryDataInputStream::ReadNullTerminatedWString(){abort();}
int main() {
 CSymbolMap graphics_map,mesh_map;graphics=&graphics_map;
 CEmitterDatabaseSerialiseInfo info(graphics_map,mesh_map);expected_info=&info;
 TestSprite sprite; TestContext context;expected_sprite=&sprite;expected_context=&context;
 sprite_info.EntryName=CCharString("sprite");trail_info.EntryName=CCharString("trail");
 for(scenario=0;scenario!=27;++scenario){
  bool save=scenario<8,clear=scenario==26;variant=(scenario%8)+1;
  have_sprite=(scenario&1)!=0;have_trail=(scenario&2)!=0;
  slot=lookup_count=exists_count=read_count=crc_count=manager_count=base_calls=0;
  sprite.Seed(save?variant:0);
  context.Set(save?CPersistContext::MODE_SAVE_TEXT:clear?CPersistContext::MODE_CLEAR:CPersistContext::MODE_LOAD_TEXT,(scenario&4)!=0);
  sprite.DatabaseSerialise(context,info);sprite.Verify(save,clear,variant);
  CHECK(slot==nfields && base_calls==1 && manager_count==3 && crc_count==int(!save));
  CHECK(lookup_count==(save?2:0) && exists_count==(save?0:2));
  CHECK(read_count==(save||clear?0:int(have_sprite)+int(have_trail)));
 }

 for(scenario=27;scenario<43;++scenario){
  bool save=scenario<35;variant=(scenario%8)+1;
  have_sprite=(scenario&1)!=0;have_trail=(scenario&2)!=0;
  slot=lookup_count=exists_count=read_count=crc_count=manager_count=base_calls=0;
  MakeExpected(save);CMemoryDataInputStream in;TestOutput out;
  sprite.Seed(save?variant:0);context.Set(save?CPersistContext::MODE_SAVE_BINARY:CPersistContext::MODE_LOAD_BINARY,false);
  context.Streams(in,out);sprite.DatabaseSerialise(context,info);sprite.Verify(save,false,variant);
  CHECK(slot==nfields && base_calls==1 && manager_count==3 && crc_count==int(!save));
  CHECK(lookup_count==(save?2:0) && exists_count==(save?0:2) && read_count==(save?0:int(have_sprite)+int(have_trail)));
  if(save)CHECK(binary.size==out.collected.size && memcmp(binary.bytes,out.collected.bytes,binary.size)==0);
  else CHECK(in.GetPosition()==(unsigned long)binary.size);
 }
 puts("00b079b0_TEST PASS");return 0;
}

float NParticleEngine::CPSCSplineBase::GetApproximateSplineLength() { abort(); }
bool NParticleEngine::CPSCBase::GetUserPoint(C3DVector &) const { abort(); }
void NParticleEngine::CPSCBase::ClearAllPrimitives(CIEngine *,CEnginePrimitiveHandle &) { abort(); }
bool NParticleEngine::CPSCSplineBase::Initialise(CIEngine *,NParticleEngine::CParticleSystem &,NParticleEngine::CParticleUpdateParameters<unsigned long,unsigned long> const &,CEnginePrimitiveHandle &) { abort(); }
long NParticleEngine::CPSCBase::GetDecalCount() { abort(); }
long NParticleEngine::CPSCBase::GetParticleCount() { abort(); }
void NParticleEngine::CPSCBase::EnterTimelineEnd() { abort(); }
bool NParticleEngine::CPSCBase::GetNumberOfDecals(float &,float) { abort(); }
bool NParticleEngine::CPSCBase::GetDecalLifeSecs(float &) { abort(); }
bool NParticleEngine::CPSCBase::GetNumberOfParticles(float &,float) { abort(); }
bool NParticleEngine::CPSCBase::GetParticleLifeSecs(float &) { abort(); }
void NParticleEngine::CPSCSplineBase::GetComponentCost(NParticleEngine::CParticleSystemCost &,NParticleEngine::CParticleSystem const &,float,float) { abort(); }
bool NParticleEngine::CPSCBase::AddToBoundingSphere(C3DBoundingSphere &,float,NParticleEngine::CParticleSystem &,NParticleEngine::CParticleUpdateParameters<unsigned long,unsigned long> const &) { abort(); }
void NParticleEngine::CPSCSplineBase::DatabaseCopy(NParticleEngine::CPSCBase const &) { abort(); }
void NParticleEngine::CPSCSplineBase::WriteBinary(CDataOutputStream &) const { abort(); }
void NParticleEngine::CPSCSplineBase::ReadBinary(CDataInputStream &) { abort(); }
void NParticleEngine::CPSCSplineBase::InterpolateTo(NParticleEngine::CPSCBase const &,float) { abort(); }
void NParticleEngine::CPSCBase::PreparePrimitives(float,CEnginePrimitivePrepareInfo const &,NParticleEngine::CParticleSystem &,NParticleEngine::CParticleUpdateParameters<unsigned long,unsigned long> const &,CEnginePrimitiveHandle &) { abort(); }
void NParticleEngine::CPSCBase::UpdateAddParticle(NParticleEngine::CParticleSystem &,NParticleEngine::CParticleUpdateParameters<unsigned long,unsigned long> const &,C3DVector,C3DVector,float) { abort(); }
void NParticleEngine::CPSCBase::TransferUpdateParametersToDialog(CSymbolMap const &) { abort(); }
void NParticleEngine::CPSCBase::CollectUpdateParameters(NParticleEngine::CParticleUpdateParameters<unsigned long,unsigned long> &,unsigned long const &) { abort(); }
void NParticleEngine::CPSCBase::Update(NParticleEngine::CParticleSystem &,NParticleEngine::CParticleUpdateParameters<unsigned long,unsigned long> const &,bool &) { abort(); }
void NParticleEngine::CPSCSplineBase::StartUpdate(NParticleEngine::CParticleUpdateParameters<unsigned long,unsigned long> const &) { abort(); }
void NParticleEngine::CPSCBase::OnCreate() { abort(); }
template<class K,class V> bool NParticleEngine::CParticleUpdateParamCallback<K,V>::GetUpdateParam(C3DVector &,V,float,bool,NParticleEngine::CParticleUpdateParameters<K,V> const &,unsigned long) { abort(); }
float NParticleEngine::CPSCBase::GetApproximateSplineLength() { abort(); }
bool NParticleEngine::CPSCBase::Initialise(CIEngine *,NParticleEngine::CParticleSystem &,NParticleEngine::CParticleUpdateParameters<unsigned long,unsigned long> const &,CEnginePrimitiveHandle &) { abort(); }
void NParticleEngine::CPSCBase::DatabaseSerialise(CPersistContext &,NParticleEngine::CEmitterDatabaseSerialiseInfo const &) { abort(); }
void NParticleEngine::CPSCBase::StartUpdate(NParticleEngine::CParticleUpdateParameters<unsigned long,unsigned long> const &) { abort(); }
NParticleEngine::CPSCBase::~CPSCBase() {}
template<class K,class V> NParticleEngine::CParticleUpdateParamCallback<K,V>::~CParticleUpdateParamCallback() {}
void NParticleEngine::CPSCSingleSprite::ClearAllPrimitives(CIEngine *,CEnginePrimitiveHandle &) { abort(); }
bool NParticleEngine::CPSCSingleSprite::Initialise(CIEngine *,NParticleEngine::CParticleSystem &,NParticleEngine::CParticleUpdateParameters<unsigned long,unsigned long> const &,CEnginePrimitiveHandle &) { abort(); }
void NParticleEngine::CPSCSingleSprite::EnterTimelineEnd() { abort(); }
void NParticleEngine::CPSCSingleSprite::GetComponentCost(NParticleEngine::CParticleSystemCost &,NParticleEngine::CParticleSystem const &,float,float) { abort(); }
bool NParticleEngine::CPSCSingleSprite::AddToBoundingSphere(C3DBoundingSphere &,float,NParticleEngine::CParticleSystem &,NParticleEngine::CParticleUpdateParameters<unsigned long,unsigned long> const &) { abort(); }
void NParticleEngine::CPSCSingleSprite::DatabaseCopy(NParticleEngine::CPSCBase const &) { abort(); }
void NParticleEngine::CPSCSingleSprite::WriteBinary(CDataOutputStream &) const { abort(); }
void NParticleEngine::CPSCSingleSprite::ReadBinary(CDataInputStream &) { abort(); }
void NParticleEngine::CPSCSingleSprite::InterpolateTo(NParticleEngine::CPSCBase const &,float) { abort(); }
void NParticleEngine::CPSCSingleSprite::PreparePrimitives(float,CEnginePrimitivePrepareInfo const &,NParticleEngine::CParticleSystem &,NParticleEngine::CParticleUpdateParameters<unsigned long,unsigned long> const &,CEnginePrimitiveHandle &) { abort(); }
void NParticleEngine::CPSCSingleSprite::Update(NParticleEngine::CParticleSystem &,NParticleEngine::CParticleUpdateParameters<unsigned long,unsigned long> const &,bool &) { abort(); }
CCharString NParticleEngine::CPSCSingleSprite::GetGUIName() const { abort(); }
NParticleEngine::EPSCSubType NParticleEngine::CPSCSingleSprite::GetComponentSubType() const { abort(); }
NParticleEngine::EPSCType NParticleEngine::CPSCSingleSprite::GetComponentType() const { abort(); }
CCharString NParticleEngine::CPSCSingleSprite::GetClassTypeName() const { abort(); }
NParticleEngine::CPSCBase * NParticleEngine::CPSCSingleSprite::DatabaseClone() const { abort(); }
void CDataOutputStream::WriteEBOOL(bool b) { unsigned char n=b?1:0;Write(&n,1); }
void CDataInputStream::ReadWithSrcChunkOverflow(unsigned char *,long) { abort(); }
CRGBColour CDataInputStream::ReadColour() { CRGBColour out;Read(&out,4);return out; }
void CDataOutputStream::WriteColour(CRGBColour const &v) { Write(&v,4); }
void CDataOutputStream::WriteSLONG(long v) { Write(&v,4); }
void CDataOutputStream::WriteNullTerminatedString(CCharString const &v) { Write(v.GetAsCharArray(),v.GetLength()+1); }
void CDataOutputStream::WriteFloat(float v) { Write(&v,4); }