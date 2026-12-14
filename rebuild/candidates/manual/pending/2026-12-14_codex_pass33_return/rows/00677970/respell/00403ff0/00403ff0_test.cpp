#define FABLE_TEST_LINK_SUBJECT
#define FABLE_RETAIL_CCHARSTRING_FORCEINLINE_EQUALSCI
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


#include <cstdio>
#include <cstdlib>
#include <cassert>

static unsigned long parserSpace[256], contextSpace[64];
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
    assert(this == reinterpret_cast<CStringParser*>(parserSpace));
    ++reads;
    return CCharString(input, -1);
}
inline void CPersistContext::PersistError(const CStringParser& parser,const CCharString& message) const {
    assert(this == reinterpret_cast<CPersistContext*>(contextSpace));
    assert(&parser == reinterpret_cast<CStringParser*>(parserSpace));
    char expected[160];
    sprintf(expected, "Unknown boolean value entry %s", input);
    assert(!strcmp(expected, message.GetAsCharArray()));
    ++errors;
}
int main() {
    const char* words[] = {"TRUE","BTRUE","FALSE","BFALSE","","YES","NO","FALS","0","BTRU","true!","BFALSE "};
    {
        input = "test";
        CStringParser& parser = *reinterpret_cast<CStringParser*>(parserSpace);
        CPersistContext& context = *reinterpret_cast<CPersistContext*>(contextSpace);
        CCharString word = parser.ReadAsString();
        CCharString message = "Unknown boolean value entry " + word;
        context.PersistError(parser, message);
        assert(reads == 1 && errors == 1);
    }
    assert(created == freed);
    unsigned cases = 0;
    CPersistTraits<bool> traits;
    for (unsigned w = 0; w < sizeof(words)/sizeof(words[0]); ++w)
    for (unsigned mask = 0; mask < 64; ++mask)
    for (unsigned initial = 0; initial < 2; ++initial) {
        char mixed[24];
        strcpy(mixed, words[w]);
        for (size_t i=0; mixed[i]; ++i)
            if ((mask & (1u << i)) && mixed[i] >= 'A' && mixed[i] <= 'Z') mixed[i] += 'a'-'A';
        input = mixed;
        bool value = initial != 0;
        errors = reads = created = freed = 0;
        traits.TransferIn(*reinterpret_cast<CPersistContext*>(contextSpace),
                          *reinterpret_cast<CStringParser*>(parserSpace), value);
        assert(reads == 1 && errors == (w >= 4));
        assert(created == freed && value == (w < 4 ? w < 2 : initial != 0));
        ++cases;
    }
    printf("00403ff0_TEST PASS %u bool tokens, casing variants and error-preserved values\n", cases);
    return 0;
}
