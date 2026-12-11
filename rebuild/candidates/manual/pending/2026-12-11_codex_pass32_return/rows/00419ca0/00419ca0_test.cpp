#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CGENERICVAR_PASS27
#define FABLE_RETAIL_CGENERICVAR_GET_CHARSTRING
#define FABLE_RETAIL_GLOBAL_CONSOLE_COMMANDS_PASS32
#include "fable_string.h"
#include "engine/CGenericVar.h"
#include "engine/NGlobalConsole.h"

#ifndef FABLE_TEST_LINK_SUBJECT
#include "00419ca0.cpp"
#endif
#include <stdio.h>
#include <string.h>
static unsigned int constructions, destructions, assignments;
CCharString::CCharString() : PStringData(0) { ++constructions; }
CCharString::CCharString(const char* text, long)
    : PStringData(reinterpret_cast<CCharStringData*>(const_cast<char*>(text))) { ++constructions; }
CCharString::CCharString(const CCharString& source) : PStringData(source.PStringData) { ++constructions; }
CCharString::~CCharString() { ++destructions; }
const CCharString& CCharString::operator=(const CCharString& source)
{ PStringData=source.PStringData; ++assignments; return *this; }
CGenericVar::~CGenericVar() {}

static const char* tag(const CCharString& value)
{
    const char* data;
    memcpy(&data,&value,sizeof(data));
    return data;
}
class StringArgument : public CGenericVar {
public:
    explicit StringArgument(const char* text) { ValString=CCharString(text,-1); }
};
class ArgumentView : public std::vector<CGenericVar> {
public:
    ArgumentView(CGenericVar* first, CGenericVar* last) { _M_start=first; _M_finish=last; }
    ~ArgumentView() { _M_start=_M_finish=0; }
};

CCharString NGlobalConsole::GConsoleDebugString;

int main()
{
    const char* inputs[]={"console value", "", "changed"};
    CGenericVar values[2];
    values[1]=StringArgument("ignored");
    ArgumentView args(values,values+2);
    for (int i=0; i<3; ++i) {
        values[0]=StringArgument(inputs[i]);
        constructions=destructions=assignments=0;
        NGlobalConsole::ConsoleSetConsoleDebugString(args);
        if (tag(NGlobalConsole::GConsoleDebugString)!=inputs[i]) return 1;
        if (constructions!=1 || destructions!=1 || assignments!=2) return 2;
    }
    puts("00419ca0_TEST PASS");
    return 0;
}
