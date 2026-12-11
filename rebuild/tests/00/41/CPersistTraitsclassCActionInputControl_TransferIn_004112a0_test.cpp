// C32X test port (bucket B -> repo contract): the test links the row object (FABLE_TEST_LINK_SUBJECT) instead of
// including the row text by Codex's file name "004112a0.cpp", which the repo tree does not have. The repo test links only the row
// object, so the test defines the four CCharString members the row object and the test call (landed out of line in retail:
// ??0CCharString@@QAE@PBDJ@Z 0x0099EBF0, the copy and default constructors, ??1CCharString@@QAE@XZ) as unshared test models.
// Codex's cases otherwise unchanged.
#define FABLE_TEST_LINK_SUBJECT
#include <cassert>
#include <cstdio>
#include <cstring>
#include <cstdlib>
#define FABLE_RETAIL_CSTRINGPARSER_INLINE_DEFAULTCTOR
#define FABLE_RETAIL_STLP_LIST
#ifndef FABLE_TEST_LINK_SUBJECT
#include "004112a0.cpp"
#else
#define FABLE_RETAIL_CACTIONINPUTCONTROL_DEFAULT_CTOR
#define FABLE_RETAIL_REDEFINER_LIST_GENERATE_PASS29
#define FABLE_RETAIL_ACTION_INPUT_TRAITS_PASS32
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CDATAINPUTSTREAM_READ2DVECTOR
#define FABLE_RETAIL_CPERSISTTRAITS_VECTOR_DEFAULT_PASS26
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BEARDY_ORIGINAL_TEXT_COMPARISON_PASS27
#define FABLE_RETAIL_CBASICSTRING_COMPARE_BODY
#define FABLE_RETAIL_ACTION_INPUT_STRING_COMPARISON_PASS32
#define FABLE_RETAIL_CPARSEDITEM
#define FABLE_RETAIL_CSTRINGPARSER
#define FABLE_RETAIL_CPERSISTCONTEXT
#define FABLE_RETAIL_CPERSISTTRAITS
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_ASSERT_DEAD_ARM
#include "fable_assert.h"
#include "engine/CActionInputControl.h"
#include "engine/CStringParser.h"
#include "engine/CMemoryDataInputStream.h"
#include "engine/CDataOutputStream.h"
#include "engine/CPersistTraits.h"

template<> void CPersistTraits<CActionInputControl>::TransferIn(CPersistContext& persist_context, CStringParser& parser, CActionInputControl& val);
#endif

bool __fastcall GFAssertFailed(const char*,const char*,const char*,unsigned long) { abort(); return false; }
long CCharString::NoStrings = 0;
#ifdef FABLE_TEST_LINK_SUBJECT
// Test models (no sharing: each string owns its block). Only PData / StringLength are read back (GetAsCharArray, the compares).
struct TestBasicString { char* PData; unsigned long StringLength; };
static CCharStringData* TestMakeData(const char* text)
{
    size_t n = strlen(text);
    CCharStringData* data = (CCharStringData*)calloc(1, sizeof(CCharStringData));
    TestBasicString* basic = (TestBasicString*)&data->Data;
    basic->PData = (char*)malloc(n + 1);
    memcpy(basic->PData, text, n + 1);
    basic->StringLength = (unsigned long)n;
    return data;
}
CCharString::CCharString() : PStringData(0) {}
CCharString::CCharString(const char* text, long) : PStringData(text && *text ? TestMakeData(text) : 0) {}
CCharString::CCharString(const CCharString& other) : PStringData(other.PStringData ? TestMakeData(other.GetAsCharArray()) : 0) {}
CCharString::~CCharString()
{
    if (PStringData) { free(((TestBasicString*)&PStringData->Data)->PData); free(PStringData); }
}
#endif
const char CCharString::NullChar = 0;
CBaseClass::CBaseClass() {}
CBaseClass::~CBaseClass() {}

struct TokenInput {
    bool command;
    const char* symbols[4];
    long numbers[3];
    bool direction;
    int skipCalls, symbolCalls, numberCalls, vectorCalls;
    int error;
};
static TokenInput input;
bool CStringParser::SkipPastNextItemIfIs(const CCharString& name) {
    ++input.skipCalls;
    if (strcmp(name.GetAsCharArray(), "CActionInputControl")==0)
        return input.command;
    assert(strcmp(name.GetAsCharArray(), ",")==0 && input.skipCalls==2);
    return input.direction;
}
CCharString CStringParser::ReadAsSymbol() {
    assert(input.symbolCalls<4);
    const char* token = input.symbols[input.symbolCalls++];
    return token ? CCharString(token) : CCharString();
}
void CPersistContext::PersistError(const CStringParser&, const CCharString& message) const {
    assert(!input.error);
    if (strcmp(message.GetAsCharArray(), "Unknown command for CActionInputControl")==0)
        input.error=1;
    else {
        assert(strcmp(message.GetAsCharArray(), "Unknown controller type specified in CActionInputControl")==0);
        input.error=2;
    }
}
void __fastcall CPersistTraitsSLONG::TransferIn(CPersistContext&, CStringParser&, long& value) {
    assert(input.numberCalls<3);
    value=input.numbers[input.numberCalls++];
}
void CPersistTraits<C2DVector>::TransferIn(CPersistContext&, CStringParser&, C2DVector& v) {
    assert(DefaultVal.X==0.0f && DefaultVal.Y==0.0f);
    ++input.vectorCalls;
    v.X=1.25f; v.Y=-0.75f;
}
int main() {
    CStringParser parser;
    CPersistContext context;
    CPersistTraits<CActionInputControl> traits;
    unsigned cases=0;
    for (int command=0; command<2; ++command)
    for (int separator=0; separator<81; ++separator)
    for (int controller=-1; controller<=4; ++controller)
    for (int vector=0; vector<2; ++vector) {
        memset(&input,0,sizeof(input));
        input.command=command!=0; input.direction=vector!=0;
        input.numbers[0]=0x3c; input.numbers[1]=controller; input.numbers[2]=42;
        int digits=separator, firstBad=4;
        const char* good[4]={"(",",",",",")"};
        for (int i=0; i<4; ++i) {
            int choice=digits%3; digits/=3;
            input.symbols[i]=choice==0 ? good[i] : choice==1 ? ":" : 0;
            if (choice && firstBad==4) firstBad=i;
        }
        CActionInputControl val;
        val.GameAction=(EGameAction)11;
        val.ControllerType=(EControllerType)12;
        val.KeyboardKey=(EInputKey)13;
        val.XboxButton=(EXboxControllerButton)14;
        val.MouseButton=(EMouseButtonControl)15;
        val.ControlDirection.X=3; val.ControlDirection.Y=4;
        traits.TransferIn(context,parser,val);
        bool actionRead=command && firstBad>=1;
        bool typeRead=command && firstBad>=2;
        bool parsed=command && firstBad>=3;
        bool controlValid=controller>=1 && controller<=3;
        bool finish=parsed && controlValid;
        assert(input.error==(!command ? 1 : parsed && !controlValid ? 2 : 0));
        assert(val.GameAction==(actionRead ? 0x3c : 11));
        assert(val.ControllerType==(typeRead ? controller : 12));
        assert(val.XboxButton==(finish && controller==1 ? 42 : 14));
        assert(val.KeyboardKey==(finish && controller==2 ? 42 : 13));
        assert(val.MouseButton==(finish && controller==3 ? 42 : 15));
        assert(val.ControlDirection.X==(finish && vector ? 1.25f : 3.0f));
        assert(val.ControlDirection.Y==(finish && vector ? -0.75f : 4.0f));
        assert(input.symbolCalls==(!command ? 0 : firstBad<3 ? firstBad+1 : finish ? 4 : 3));
        assert(input.numberCalls==int(actionRead)+int(typeRead)+int(finish));
        assert(input.skipCalls==1+int(finish) && input.vectorCalls==int(finish && vector));
        ++cases;
    }
    assert(cases==1944);
    printf("%u parser cases\n004112a0_TEST PASS\n",cases);
    return 0;
}