#define FABLE_FREQUENCY_VTABLES_MARK
#ifdef FABLE_TEST_WITH_FREQUENCY_VTABLES
#define FABLE_RETAIL_OPINION_STRENGTH_PASS26
#define FABLE_TEST_WITH_FREQUENCY_SERVICES
#endif
#define FABLE_FREQUENCY_SERVICES_MARK
#ifdef FABLE_TEST_WITH_FREQUENCY_SERVICES
#define FABLE_TEST_WITH_FREQUENCY_PARSER
#endif
#define FABLE_FREQUENCY_REAL_PARSER_MARK
#ifdef FABLE_TEST_WITH_FREQUENCY_PARSER
#define FABLE_TEST_WITH_FREQUENCY_STRINGS
#endif
#define FABLE_FREQUENCY_STRINGS_MARK
#ifdef FABLE_TEST_WITH_FREQUENCY_STRINGS
#define FABLE_TEST_WITH_FREQUENCY_CTORS
#endif
#ifndef FABLE_FREQUENCY_MODEL_ONLY
#define FABLE_TEST_LINK_SUBJECT
#define FABLE_RETAIL_CPERSISTTRAITS
#define FABLE_RETAIL_CPERSISTTRAITS_EMPTY_DTOR
#define FABLE_RETAIL_CBASICSTRING_TEXT_EQ_NOINLINE_COMPARE_ZERO
#define FABLE_RETAIL_CBASICSTRING_COMPARE_BODY

#define FABLE_RETAIL_OPINION_FILTER_PASS27
#define FABLE_RETAIL_CPARSEDITEM
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_FORCEINLINE_TEXT_EQ
#define FABLE_RETAIL_CSTRINGPARSER
#define FABLE_RETAIL_CPERSISTCONTEXT
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_REACTIONFREQUENCYTRAITS_CLASS_CHAIN_PASS24
#define FABLE_RETAIL_CPERSISTCONTEXT_PEEKPSYMBOLMAP
#define FABLE_RETAIL_CSYMBOLMAP
#define FABLE_RETAIL_CSYMBOLMAP_FINDSYMBOL
#define FABLE_RETAIL_CPERSISTTRAITS_FLOAT_TRANSFERIN_BODY
#include <string.h>
#include "engine/CStringParser.h"
#include "engine/CPersistContext.h"
#include "engine/CDataOutputStream.h"
#include "engine/CPersistTraits.h"

#include "engine/CReactionFrequencyTraitsArray.h"
#include "engine/CMainGameComponent.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>
#ifdef FABLE_TEST_WITH_FREQUENCY_CTORS
#include "engine/CReactionFrequencyTraits_LinearTime.h"
#include "engine/CReactionFrequencyTraits_PeriodicFrequency.h"
#include "engine/CReactionFrequencyTraits_ControlledCount.h"
#include <float.h>
#else
class CReactionFrequencyTraits_LinearTime {public:CReactionFrequencyTraits_LinearTime(float,float);};
class CReactionFrequencyTraits_PeriodicFrequency {public:CReactionFrequencyTraits_PeriodicFrequency(float,float,float,float);};
class CReactionFrequencyTraits_ControlledCount {public:CReactionFrequencyTraits_ControlledCount(unsigned long,float,float,bool);};
#endif
struct Trace {void* object;unsigned kind;float value[4];bool repeats;};
static Trace calls[2];static unsigned errors,ncalls,cases,liveStrings,symbolQueries;static char script[256];static const char* cursor;
static unsigned long parserMem[256],contextMem[64],symbolMem[64];
static void verify(bool ok,int line){if(!ok){printf("case %u line %d input %s at '%s'\n",cases,line,script,cursor);exit(1);}}
#define CHECK(x) verify((x),__LINE__)
template<class T> static T& at(void* obj,unsigned off){return *reinterpret_cast<T*>(static_cast<char*>(obj)+off);}
static void track(void* obj,unsigned type,float a,float b,float c,float d,bool repeats){CHECK(ncalls<2);Trace& r=calls[ncalls++];r.object=obj;r.kind=type;r.value[0]=a;r.value[1]=b;r.value[2]=c;r.value[3]=d;r.repeats=repeats;}
#ifndef FABLE_TEST_WITH_FREQUENCY_CTORS
inline CReactionFrequencyTraits_LinearTime::CReactionFrequencyTraits_LinearTime(float a,float b){track(this,0,a,b,0,0,false);}
inline CReactionFrequencyTraits_PeriodicFrequency::CReactionFrequencyTraits_PeriodicFrequency(float a,float b,float c,float d){track(this,1,a,b,c,d,false);}
inline CReactionFrequencyTraits_ControlledCount::CReactionFrequencyTraits_ControlledCount(unsigned long a,float b,float c,bool r){track(this,2,float(a),b,c,0,r);}
#endif
long CMainGameComponent::ConstantFPS=30;
const char CCharString::NullChar=0;
#ifndef FABLE_TEST_WITH_FREQUENCY_STRINGS
inline CCharString::CCharString(const char* s,long size){
    unsigned n=size<0?strlen(s):unsigned(size);char* copy=static_cast<char*>(malloc(n+1));memcpy(copy,s,n);copy[n]=0;
    PStringData=reinterpret_cast<CCharStringData*>(calloc(1,sizeof(CCharStringData)));at<char*>(PStringData,0)=copy;at<unsigned>(PStringData,4)=n;++liveStrings;
}
inline CCharString::~CCharString(){if(PStringData){free(at<char*>(PStringData,0));free(PStringData);--liveStrings;}}
#endif
#if !defined(FABLE_TEST_WITH_FREQUENCY_STRINGS) || defined(FABLE_FREQUENCY_FIXTURE_JOIN)
inline CCharString FABLE_FASTCALL operator+(const char* a,const CCharString& b){char buf[160];_snprintf(buf,159,"%s%s",a,b.GetAsCharArray());buf[159]=0;return CCharString(buf,-1);}
#endif
#ifdef FABLE_TEST_WITH_FREQUENCY_STRINGS
long CCharString::NoStrings=0;
int g_CCharStringInstanceCount_013BD800=0;
#endif
#ifdef FABLE_TEST_WITH_FREQUENCY_PARSER
static unsigned parserErrors;
static void FABLE_FASTCALL captureParserError(const CCharString&) { ++parserErrors; }
static void loadInput(const char* text) {
    cursor=text;
    at<const char*>(parserMem,4)=text;
    at<void*>(parserMem,0x18)=reinterpret_cast<void*>(&captureParserError);
    at<unsigned>(parserMem,0x1c)=0;
    at<unsigned>(parserMem,0x20)=0;
    at<unsigned>(parserMem,0x24)=0;
    parserErrors=0;
}
static long inputInteger() {
    return reinterpret_cast<CStringParser*>(parserMem)->ReadAsInteger();
}
#else
static void loadInput(const char* text) { cursor=text; }
static void whitespace(){while(*cursor && isspace(static_cast<unsigned char>(*cursor)))++cursor;}
static long inputInteger(){whitespace();char* end=0;long n=strtol(cursor,&end,10);CHECK(end!=cursor);cursor=end;return n;}
inline long CStringParser::SkipWhitespace(){CHECK(this==reinterpret_cast<CStringParser*>(parserMem));const char* pos=cursor;whitespace();return long(cursor-pos);}
inline bool CStringParser::SkipPastNextItemIfIs(const CCharString& token){SkipWhitespace();const char* s=token.GetAsCharArray();size_t n=strlen(s);bool found=!strncmp(cursor,s,n);if(found)cursor+=n;return found;}
inline CCharString CStringParser::ReadAsSymbol(){SkipWhitespace();const char* s=cursor;if(*cursor)++cursor;return CCharString(s,long(cursor-s));}
inline CCharString CStringParser::ReadAsStringUntilString(const CCharString& delim){SkipWhitespace();const char* s=cursor;const char* end=strstr(s,delim.GetAsCharArray());cursor=end?end:s+strlen(s);return CCharString(s,long(cursor-s));}
inline EParsedItemType CStringParser::PeekNextItemType(){SkipWhitespace();return isalpha(static_cast<unsigned char>(*cursor))?PARSED_ITEM_STRING:PARSED_ITEM_FLOAT;}
inline float CStringParser::ReadAsFloat(){SkipWhitespace();char* end=0;float f=static_cast<float>(strtod(cursor,&end));CHECK(end!=cursor);cursor=end;return f;}
inline CCharString CStringParser::ReadAsString(){SkipWhitespace();const char* s=cursor;while(isalpha(static_cast<unsigned char>(*cursor)))++cursor;return CCharString(s,long(cursor-s));}
#endif
#ifdef FABLE_TEST_WITH_FREQUENCY_SERVICES
static void FABLE_FASTCALL capturePersistError(const CCharString& msg) {
    CHECK(!strcmp(msg.GetAsCharArray(), "(1) : error : Unknown command for TOpinionTransientOffsetList"));
    ++errors;
}
struct TestSymbolRecord {
    CCharString key;
    unsigned long groupName, entryName;
    long value;
    TestSymbolRecord() : key("GAP"),groupName(0),entryName(0),value(9) {}
};
#else
inline bool CSymbolMap::FindSymbol(const CCharString& name,long& out)const{CHECK(this==reinterpret_cast<CSymbolMap*>(symbolMem));CHECK(!strcmp(name.GetAsCharArray(),"GAP"));out=9;++symbolQueries;return true;}
inline void CPersistContext::PersistError(const CStringParser& p,const CCharString& s)const{CHECK(this==reinterpret_cast<CPersistContext*>(contextMem)&&&p==reinterpret_cast<CStringParser*>(parserMem));CHECK(!strcmp(s.GetAsCharArray(),"Unknown command for TOpinionTransientOffsetList"));++errors;}
inline void FABLE_FASTCALL CPersistTraitsSLONG::TransferIn(CPersistContext& ctx,CStringParser& p,long& out){CHECK(&ctx==reinterpret_cast<CPersistContext*>(contextMem)&&&p==reinterpret_cast<CStringParser*>(parserMem));out=inputInteger();}
#endif
#ifdef FABLE_TEST_WITH_FREQUENCY_CTORS
#ifdef FABLE_TEST_WITH_FREQUENCY_VTABLES
static unsigned virtualCases[3];
struct TestOutputStream { void** vtable; unsigned used; unsigned char bytes[32]; };
static void FABLE_FASTCALL captureWrite(TestOutputStream* self,void*,const void* data,long size) {
    CHECK(size>0 && self->used+size<=sizeof(self->bytes));
    memcpy(self->bytes+self->used,data,size); self->used+=size;
}
static void exerciseVirtuals(unsigned kind,CReactionFrequencyTraits* subject) {
    ++virtualCases[kind];
    CHECK(subject->GetType()==kind+1);
    unsigned char expected[32];
    unsigned length=0;
    if(kind==0) {
        CReactionFrequencyTraits_LinearTime* p=static_cast<CReactionFrequencyTraits_LinearTime*>(subject);
        memcpy(expected,&p->MinWait,4);memcpy(expected+4,&p->WaitRange,4);length=8;
    } else if(kind==1) {
        CReactionFrequencyTraits_PeriodicFrequency* p=static_cast<CReactionFrequencyTraits_PeriodicFrequency*>(subject);
        memcpy(expected,&p->LowFreqPerMin,4);memcpy(expected+4,&p->HighLowFreqInterval,4);
        memcpy(expected+8,&p->FramesPerMinute,4);memcpy(expected+12,&p->RampUpTimeFrames,4);
        memcpy(expected+16,&p->CutoffIntervalFrames,4);length=20;
    } else {
        CReactionFrequencyTraits_ControlledCount* p=static_cast<CReactionFrequencyTraits_ControlledCount*>(subject);
        expected[0]=p->AllowIndividualRepeats?1:0;
        memcpy(expected+1,&p->MinGapFrames,4);memcpy(expected+5,&p->CountRechargePerFrame,4);
        memcpy(expected+9,&p->CurrentAvailableCount,4);memcpy(expected+13,&p->MaxCount,4);
        memcpy(expected+17,&p->InvMaxCount,4);length=21;
    }
    void* entries[5]={0,0,0,0,reinterpret_cast<void*>(&captureWrite)};
    TestOutputStream out={entries,0,{0}};
    subject->TransferBinaryOut(*reinterpret_cast<CDataOutputStream*>(&out));
    CHECK(out.used==length && !memcmp(out.bytes,expected,length));
    unsigned long input[6]={0,0,length,reinterpret_cast<unsigned long>(out.bytes),0,length};
    unsigned size=kind==0?16u:kind==1?32u:44u;
    memset(reinterpret_cast<char*>(subject)+4,0,size-4);
    subject->TransferBinaryIn(*reinterpret_cast<CMemoryDataInputStream*>(input));
    CHECK(input[1]==length && input[5]==0);
    out.used=0;memset(out.bytes,0xcc,sizeof(out.bytes));
    subject->TransferBinaryOut(*reinterpret_cast<CDataOutputStream*>(&out));
    CHECK(out.used==length && !memcmp(out.bytes,expected,length));
    unsigned long actor[4]={1,2,3,4};
    const CThingAICreature& creature=*reinterpret_cast<const CThingAICreature*>(actor);
    if(kind==0) {
        CReactionFrequencyTraits_LinearTime* p=static_cast<CReactionFrequencyTraits_LinearTime*>(subject);
        p->FrameHappened=970;p->MinWait=10;p->WaitRange=40;
        CHECK(subject->CalculateWeight(&creature)==.5f);
        subject->LogReaction(creature,true);CHECK(p->FrameHappened==1000);
    } else if(kind==1) {
        CReactionFrequencyTraits_PeriodicFrequency* p=static_cast<CReactionFrequencyTraits_PeriodicFrequency*>(subject);
        p->LastCutoffFrame=970;p->CutoffIntervalFrames=400;p->RampUpTimeFrames=30;
        p->FramesPerMinute=6000;p->LastHappenedFrame=500;p->LowFreqPerMin=5;p->HighLowFreqInterval=15;
        CHECK(fabs(double(subject->CalculateWeight(&creature))-8.0/15.0)<.00001);
        subject->LogReaction(creature,true);CHECK(p->LastHappenedFrame==1000);
    } else {
        CReactionFrequencyTraits_ControlledCount* p=static_cast<CReactionFrequencyTraits_ControlledCount*>(subject);
        p->CurrentAvailableCount=4;p->MaxCount=8;p->InvMaxCount=.125f;p->FrameLastStarted=970;p->MinGapFrames=2;
        p->InRisingPhase=false;p->PLastReactionCreature=0;
        CHECK(subject->CalculateWeight(&creature)==.5f);
        subject->LogReaction(creature,true);
        CHECK(p->CurrentAvailableCount==3 && p->PLastReactionCreature==&creature && p->FrameLastStarted==1000);
    }
}
#endif
static void checkConstructed(unsigned type, unsigned slot, void* pointer,
                             float a, float b, float c, float d, bool repeats) {
    const long fps = CMainGameComponent::GetConstantFPS();
    if (type == 0) {
        CReactionFrequencyTraits_LinearTime& value = *static_cast<CReactionFrequencyTraits_LinearTime*>(pointer);
        CHECK(value.MinWait == a && value.WaitRange == float(double(b) - a));
    } else if (type == 1) {
        CReactionFrequencyTraits_PeriodicFrequency& value = *static_cast<CReactionFrequencyTraits_PeriodicFrequency*>(pointer);
        CHECK(value.LowFreqPerMin == c && value.HighLowFreqInterval == float(double(d) - c));
        CHECK(value.FramesPerMinute == fps * 60 && value.LastCutoffFrame == 0);
        CHECK(value.RampUpTimeFrames == (unsigned long)(double(a) * fps));
        CHECK(value.CutoffIntervalFrames == (unsigned long)((double(a) + b) * fps));
    } else {
        CReactionFrequencyTraits_ControlledCount& value = *static_cast<CReactionFrequencyTraits_ControlledCount*>(pointer);
        CHECK(value.AllowIndividualRepeats == repeats && !value.InRisingPhase && !value.PLastReactionCreature);
        CHECK(value.CurrentAvailableCount == a && value.MaxCount == a);
        CHECK(value.MinGapFrames == (unsigned long)(double(b) * fps));
        const float expectedRecharge = float(double(a)/(double(c)*fps));
        CHECK(value.CountRechargePerFrame == expectedRecharge);
        if (a) { float inverse = float(1.0/double(a)); CHECK(value.InvMaxCount == inverse); }
        else CHECK(!_finite(value.InvMaxCount) && value.InvMaxCount > 0);
        CHECK(!value.FrameLastStarted && !value.FrameLastRecharged);
    }
}
#endif
static void exerciseParser() {
    CStringParser& parser = *reinterpret_cast<CStringParser*>(parserMem);
    CPersistContext& context = *reinterpret_cast<CPersistContext*>(contextMem);
    loadInput("  .set( abc 2.5 GAP 12");
    CHECK(parser.SkipWhitespace() == 2);
    CHECK(parser.SkipPastNextItemIfIs(CCharString(".set")));
    CHECK(!strcmp(parser.ReadAsSymbol().GetAsCharArray(), "("));
    parser.SkipWhitespace();
    CHECK(!strcmp(parser.ReadAsStringUntilString(CCharString(" ")).GetAsCharArray(), "abc"));
    CHECK(parser.PeekNextItemType() == PARSED_ITEM_FLOAT && parser.ReadAsFloat() == 2.5f);
    CCharString word = parser.ReadAsString();
    CHECK(!strcmp(word.GetAsCharArray(), "GAP"));
    CCharString joined = "key=" + word;
    CHECK(!strcmp(joined.GetAsCharArray(), "key=GAP"));
    long result = 0;
    const CSymbolMap& symbols = *reinterpret_cast<const CSymbolMap*>(symbolMem);
    CHECK(symbols.FindSymbol(word,result) && result == 9);
    CPersistTraitsSLONG::TransferIn(context,parser,result);
    CHECK(result == 12);
#ifdef FABLE_TEST_WITH_FREQUENCY_SERVICES
    result=68;
    CHECK(!symbols.FindSymbol(CCharString("Missing"),result) && result==68);
    loadInput("GAP + 3");
    at<bool>(symbolMem,17)=true;
    CPersistTraitsSLONG::TransferIn(context,parser,result);
    CHECK(result==12 && !at<bool>(symbolMem,17));
#endif
    context.PersistError(parser,CCharString("Unknown command for TOpinionTransientOffsetList"));
#ifndef FABLE_TEST_WITH_FREQUENCY_CTORS
    CReactionFrequencyTraits_LinearTime linear(1,2);
    CReactionFrequencyTraits_PeriodicFrequency periodic(1,2,3,4);
    CHECK(ncalls == 2 && calls[0].object == &linear && calls[1].object == &periodic);
    ncalls=0;
    CReactionFrequencyTraits_ControlledCount controlled(12,2,3,false);
    CHECK(ncalls == 1 && calls[0].object == &controlled);
#endif
}

static void run(unsigned type,unsigned ix,unsigned a,unsigned b,unsigned c,unsigned d,unsigned option,unsigned fault){
    const char* name[3]={"Linear","PeriodicFrequency","ControlledCount"};const char* booleans[4]={"true","BTRUE","FALSE","bFaLsE"};
    char format[128],extra[32],xs[16];bool symbolic=type!=2&&a==9;
    if(symbolic)strcpy(xs,"GAP");else sprintf(xs,"%u",a);
    if(type==0)sprintf(format,"%s,%u",xs,b);else if(type==1)sprintf(format,"%s,%u,%u,%u",xs,b,c,d);else sprintf(format,"%u,%u,%u",a,b,c);
    extra[0]=0;if(type==2&&option<4)sprintf(extra,",%s",booleans[option]);
    sprintf(script,".Set( %u ,%s(%s%s))",ix,name[type],format,extra);
    if(fault==1)script[0]='!';if(fault==2)script[4]=';';if(fault==3)*strchr(script,',')=';';
    if(fault==4)*strrchr(script,'(')=';';if(fault==5){char* p=strchr(strrchr(script,'('),',');CHECK(p!=0);*p=';';}
    if(fault==6)script[strlen(script)-2]=';';if(fault==7)script[strlen(script)-1]=';';
    loadInput(script);errors=symbolQueries=ncalls=0;CPersistTraits<CReactionFrequencyTraitsArray> traits;CReactionFrequencyTraitsArray dest;memset(&dest,0,sizeof(dest));
    traits.TransferIn(*reinterpret_cast<CPersistContext*>(contextMem),*reinterpret_cast<CStringParser*>(parserMem),dest);
    const bool made=fault==0||fault==7||(fault==6&&(type<2||option<4));
#ifndef FABLE_TEST_WITH_FREQUENCY_CTORS
    CHECK(ncalls==(made?2u:0u));
#endif
    CHECK(errors==(fault==1?1u:0u));CHECK(liveStrings==0);
    #ifndef FABLE_TEST_WITH_FREQUENCY_SERVICES
    CHECK(symbolQueries==(symbolic&&(fault==0||fault>=5)?1u:0u));
    #endif
    for(unsigned lo=0;lo<2;++lo){for(unsigned j=0;j<79;++j) {
            if (made && j == ix) CHECK(dest.LowHigh[lo][j] != 0);
            else CHECK(dest.LowHigh[lo][j] == 0);
        }
        if(!made)continue;
        float ea=float(a),eb=float(b),ec=float(c),ed=float(d);
        if(type==0){ea*=30;eb*=30;ec=ed=0;if(lo){ea*=.2f;eb*=.2f;}}
        else if(type==1){if(lo){ea*=.2f;eb*=.2f;ec*=5;ed*=2;}}
        else{ed=0;if(lo){ea*=5;eb*=.2f;ec*=.2f;}}
#ifdef FABLE_TEST_WITH_FREQUENCY_CTORS
        void* object = dest.LowHigh[lo][ix];
        checkConstructed(type,lo,object,ea,eb,ec,ed,type==2&&(option==4||option<2));
#ifdef FABLE_TEST_WITH_FREQUENCY_VTABLES
        exerciseVirtuals(type,static_cast<CReactionFrequencyTraits*>(object));
#endif
        ::operator delete(object);
#else
        Trace& t=calls[lo]; CHECK(t.object==dest.LowHigh[lo][ix] && t.kind==type);
        const float expected[]={ea,eb,ec,ed};for(unsigned n=0;n<4;++n)CHECK(fabs(double(t.value[n])-expected[n])<.0001);
        CHECK(t.repeats==(type==2&&(option==4||option<2)));::operator delete(t.object);
#endif
    }++cases;
}
int main(){
    at<void*>(contextMem,4)=symbolMem;
#ifdef FABLE_TEST_WITH_FREQUENCY_SERVICES
    TestSymbolRecord record;
    at<TestSymbolRecord*>(symbolMem,4)=&record;
    at<TestSymbolRecord*>(symbolMem,8)=&record+1;
    at<TestSymbolRecord*>(symbolMem,12)=&record+1;
    at<void*>(contextMem,12)=reinterpret_cast<void*>(&capturePersistError);
#endif
    exerciseParser();
    for(unsigned type=0;type<3;++type)for(unsigned ix=0;ix<79;++ix)for(unsigned k=0;k<6;++k)for(unsigned opt=0;opt<(type==2?5u:1u);++opt)for(unsigned fault=0;fault<8;++fault)
        run(type,ix,k==5?9:k,1+(ix+k)%11,2+(ix+2*k)%9,(ix+k)%7,opt,fault);
#ifdef FABLE_TEST_WITH_FREQUENCY_VTABLES
    CHECK(virtualCases[0] && virtualCases[1] && virtualCases[2]);
    printf("%u linear, %u periodic and %u controlled constructors exercised all five virtual slots\n",virtualCases[0],virtualCases[1],virtualCases[2]);
#endif
    printf("%u native frequency persistence cases across all 79 reaction slots\n00677970_TEST PASS\n",cases);return 0;
}

#else
// Model-only fixture, adapted from the archived behavior suite.
#include <cassert>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <string>
#include <cstring>
namespace RowModel {






typedef std::string CCharString;
enum EOpinionReactionType { OPINION_REACTION_TYPE_NONE = 0 };

class CStringParser {
    const CCharString source;
    unsigned pos;
public:
    explicit CStringParser(const char* text) : source(text), pos(0) { }
    void SkipWhitespace()
    {
        while (pos<source.size() && (source[pos]==' ' || source[pos]=='\t'))
            ++pos;
    }
    bool SkipPastNextItemIfIs(const char* text)
    {
        SkipWhitespace();
        const CCharString token(text);
        if (source.compare(pos, token.size(), token))
            return false;
        pos += static_cast<unsigned>(token.size());
        return true;
    }
    CCharString ReadAsSymbol()
    {
        SkipWhitespace();
        return pos<source.size() ? source.substr(pos++,1) : CCharString();
    }
    CCharString ReadAsStringUntilString(const char* token)
    {
        const CCharString::size_type start=pos;
        const char* next=std::strstr(source.c_str()+pos,token);
        CCharString::size_type end=next?static_cast<CCharString::size_type>(next-source.c_str()):source.size();
        pos=static_cast<unsigned>(end);
        return source.substr(start,end-start);
    }
    double Number()
    {
        SkipWhitespace();
        char* end=0;
        const char* start=source.c_str()+pos;
        const double value=std::strtod(start,&end);
        assert(end!=start);
        pos+=static_cast<unsigned>(end-start);
        return value;
    }
};

class CPersistContext {
public:
    unsigned errors;
    CPersistContext() : errors(0) { }
    void PersistError(CStringParser&, const CCharString& error)
    {
        assert(error=="Unknown command for TOpinionTransientOffsetList");
        ++errors;
    }
};

template <class T> class CPersistTraits {
public:
    void TransferIn(CPersistContext&, CStringParser& parser, T& val)
    {
        val = static_cast<T>(parser.Number());
    }
};

template <> void CPersistTraits<EOpinionReactionType>::TransferIn(
    CPersistContext&, CStringParser& parser, EOpinionReactionType& val)
{
    val = static_cast<EOpinionReactionType>(static_cast<int>(parser.Number()));
}

template <> void CPersistTraits<bool>::TransferIn(CPersistContext&, CStringParser& parser, bool& val)
{
    val = parser.Number() != 0;
}

class CMainGameComponent {
public:
    static long GetConstantFPS() { return 30; }
};

class CReactionFrequencyTraits {
public:
    int type;
    float a,b,c,d;
    bool repeats;
    explicit CReactionFrequencyTraits(int tag, float A, float B, float C, float D, bool flag)
        : type(tag),a(A),b(B),c(C),d(D),repeats(flag) { }
    virtual ~CReactionFrequencyTraits() { }
};
class CReactionFrequencyTraits_LinearTime : public CReactionFrequencyTraits {
public:
    CReactionFrequencyTraits_LinearTime(float a,float b)
        : CReactionFrequencyTraits(0,a,b,0,0,false) { }
};
class CReactionFrequencyTraits_PeriodicFrequency : public CReactionFrequencyTraits {
public:
    CReactionFrequencyTraits_PeriodicFrequency(float a,float b,float c,float d)
        : CReactionFrequencyTraits(1,a,b,c,d,false) { }
};
class CReactionFrequencyTraits_ControlledCount : public CReactionFrequencyTraits {
public:
    CReactionFrequencyTraits_ControlledCount(unsigned long a,float b,float c,bool repeats)
        : CReactionFrequencyTraits(2,float(a),b,c,0,repeats) { }
};
class CReactionFrequencyTraitsArray {
public:
    CReactionFrequencyTraits* LowHigh[2][79];
    CReactionFrequencyTraitsArray()
    {
        for (unsigned i=0;i<2;++i)
            for (unsigned j=0;j<79;++j)
                LowHigh[i][j]=0;
    }
    ~CReactionFrequencyTraitsArray()
    {
        for (unsigned i=0;i<2;++i)
            for (unsigned j=0;j<79;++j)
                delete LowHigh[i][j];
    }
};
template<> class CPersistTraits<CReactionFrequencyTraitsArray> {
public:
    void TransferIn(CPersistContext&, CStringParser&, CReactionFrequencyTraitsArray&);
};

// Selected TransferIn body.

// The selected implementation is reproduced verbatim for this standalone fixture.
#define FABLE_TEST_MODEL_00677970
#include "00677970.cpp"



static bool Near(float a, float b) { return std::fabs(double(a-b))<0.0002f; }

int runModel()
{
    CPersistTraits<CReactionFrequencyTraitsArray> traits;
    CPersistContext context;
    for (unsigned i=0; i<4; ++i) {
        const char* inputs[4] = {
            ".Set(2,Linear(1.5, 2.0))", ".Set(2,PeriodicFrequency(3.,4.,5.,6.))",
            ".Set(2,ControlledCount(8, 9., 10.))", ".Set(2,ControlledCount(8, 9., 10., 0))"
        };
        CStringParser parser(inputs[i]);
        CReactionFrequencyTraitsArray arrays;
        traits.TransferIn(context, parser, arrays);
        const CReactionFrequencyTraits* low=arrays.LowHigh[0][2];
        const CReactionFrequencyTraits* high=arrays.LowHigh[1][2];
        assert(low && high && low!=high && !context.errors);
        assert(low->type==high->type && low->type==int(i<2 ? i : 2));
        if (i==0) {
            assert(Near(low->a,45) && Near(low->b,60) && Near(high->a,9) && Near(high->b,12));
        } else if (i==1) {
            assert(Near(low->a,3) && Near(low->b,4) && Near(low->c,5) && Near(low->d,6));
            assert(Near(high->a,0.6f) && Near(high->b,0.8f) && Near(high->c,25) && Near(high->d,12));
        } else {
            assert(Near(low->a,8) && Near(low->b,9) && Near(low->c,10));
            assert(Near(high->a,40) && Near(high->b,1.8f) && Near(high->c,2));
            assert(low->repeats==(i==2) && high->repeats==(i==2));
        }
        assert(!arrays.LowHigh[0][0] && !arrays.LowHigh[1][3]);
    }
    const char* invalid[] = {
        ".Wrong(2,Linear(1.5,2))", ".Set{2,Linear(1.5,2))", ".Set(2;Linear(1.5,2))",
        ".Set(2,Unknown(1))", ".Set(2,Linear(1.5;2))", ".Set(2,PeriodicFrequency(1;2,3,4))",
        ".Set(2,PeriodicFrequency(1,2;3,4))", ".Set(2,PeriodicFrequency(1,2,3;4))",
        ".Set(2,ControlledCount(1;2,3))", ".Set(2,ControlledCount(1,2;3))"
    };
    for (unsigned i=0;i<sizeof(invalid)/sizeof(invalid[0]);++i) {
        CReactionFrequencyTraitsArray values;
        CStringParser parser(invalid[i]);
        traits.TransferIn(context,parser,values);
        assert(!values.LowHigh[0][2] && !values.LowHigh[1][2]);
    }
    assert(context.errors==1);
    puts("00677970_TEST PASS");
    return 0;
}

}
int main(){return RowModel::runModel();}

#endif
