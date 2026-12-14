#define FABLE_TEST_LINK_SUBJECT
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_ANIMCOMPONENT
#define FABLE_RETAIL_CCHARSTRING_FORCEINLINE_EQUALSCI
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

#include "engine/CAnimComponentCombatMisc.h"
static CStringParser* current;
static const char* words[2];
static unsigned resets, separators;
static bool comma;
static CPersistContext activeContext;
static unsigned created, freed, errors, reads;
static const char* input;
template<class T> static T& at(void* obj,unsigned off) {
    return *reinterpret_cast<T*>(static_cast<char*>(obj)+off);
}
const char CCharString::NullChar=0;
inline CCharString::CCharString(const char* s,long size){
    unsigned n=size<0?strlen(s):unsigned(size);char* copy=static_cast<char*>(malloc(n+1));memcpy(copy,s,n);copy[n]=0;
    PStringData=reinterpret_cast<CCharStringData*>(calloc(1,sizeof(CCharStringData)));at<char*>(PStringData,0)=copy;at<unsigned>(PStringData,4)=n;++created;
}
inline CCharString::~CCharString(){if(PStringData){free(at<char*>(PStringData,0));free(PStringData);++freed;}}
inline CCharString FABLE_FASTCALL operator+(const char* a,const CCharString& b){char buf[160];_snprintf(buf,159,"%s%s",a,b.GetAsCharArray());buf[159]=0;return CCharString(buf,-1);}

inline CCharString CStringParser::ReadAsString() {
    assert(this == current);
    assert(reads<2);
    input=words[reads++];
    return CCharString(input, -1);
}
inline void CPersistContext::PersistError(const CStringParser& parser,const CCharString& message) const {
    assert(this == &activeContext);
    assert(&parser == current);
    char expected[160];
    sprintf(expected, "Unknown boolean value entry %s", input);
    assert(!strcmp(expected, message.GetAsCharArray()));
    ++errors;
}

inline void CIVCountedPointeeBase::Delete() const { abort(); }
inline EAnimComponent CAnimComponentCombatMisc::GetType() const { abort(); return ANIM_COMPONENT_COMBAT_MISC; }
inline CAnimComponentBase* CAnimComponentCombatMisc::Alloc() const { abort(); return 0; }
inline CAnimComponentBase* CAnimComponentCombatMisc::Clone() const { abort(); return 0; }
inline void CAnimComponentCombatMisc::TransferBinaryIn(CMemoryDataInputStream&) { abort(); }
inline void CAnimComponentCombatMisc::TransferBinaryOut(CDataOutputStream&) const { abort(); }
inline void CAnimComponentCombatMisc::SetDefaultValue()
{
    assert(!reads && !resets++);
    MeleeFlourish=false;
    MeleeKnockdown=false;
}
inline CBaseClass::CBaseClass() {}
inline CBaseClass::~CBaseClass() {}
inline CCharString::CCharString() { PStringData=0; }
inline CStringParser::CStringParser(const CCharString& token,void (__fastcall* cb)(const CCharString&),const CCharString& filename,long line)
{
    assert(resets==1 && !reads && !cb && !line);
    assert(!strcmp("pair",token.GetAsCharArray()) && !*filename.GetAsCharArray());
    current=this;
}
inline bool CStringParser::SkipPastNextItemIfIs(const CCharString& marker)
{
    assert(this==current && reads==1 && !separators++);
    assert(!strcmp(marker.GetAsCharArray(),","));
    return comma;
}
#ifndef FABLE_TEST_PERSIST_BOOL
template<> inline void CPersistTraits<bool>::TransferIn(CPersistContext& context,CStringParser& parser,bool& result)
{
    CCharString word=parser.ReadAsString();
    if (!_stricmp(input,"TRUE") || !_stricmp(input,"BTRUE")) result=true;
    else if (!_stricmp(input,"FALSE") || !_stricmp(input,"BFALSE")) result=false;
    else context.PersistError(parser,"Unknown boolean value entry " + word);
}
void (CPersistTraits<bool>::*parseFixture)(CPersistContext&,CStringParser&,bool&)=&CPersistTraits<bool>::TransferIn;
#endif
int main()
{
    const char* tokens[]={"TRUE","bTrue","FALSE","Bfalse","", "not_bool"};
    CPersistContext& context=activeContext;
    {
        resets=1;
        comma=true;
        words[0]="TRUE";
        CCharString pair("pair",-1);
        CStringParser parser(pair,0,CCharString("",-1),0);
        CCharString value=parser.ReadAsString();
        assert(parser.SkipPastNextItemIfIs(CCharString(",",-1)));
        CCharString message="Unknown boolean value entry " + value;
        context.PersistError(parser,message);
        assert(reads==1 && errors==1);
    }
    assert(created==freed);
    unsigned cases=0;
    for (unsigned i=0;i<6;++i)
    for (unsigned j=0;j<6;++j)
    for (unsigned flags=0;flags<8;++flags) {
        words[0]=tokens[i];
        words[1]=tokens[j];
        comma=(flags&1)!=0;
        reads=errors=resets=separators=created=freed=0;
        {
            CAnimComponentCombatMisc c;
            c.MeleeFlourish=(flags&2)!=0;
            c.MeleeKnockdown=(flags&4)!=0;
            CCharString text("pair",-1);
            assert(c.Initialise(context,text)==comma);
            assert(resets==1 && separators==1 && reads==(comma?2u:1u));
            assert(c.MeleeFlourish==(i<2) && c.MeleeKnockdown==(comma && j<2));
            assert(errors==unsigned(i>=4)+unsigned(comma && j>=4));
        }
        assert(created==freed);
        ++cases;
    }
    printf("005dc7b0_TEST PASS %u token pairs, defaults and separator cases\n",cases);
    return 0;
}
