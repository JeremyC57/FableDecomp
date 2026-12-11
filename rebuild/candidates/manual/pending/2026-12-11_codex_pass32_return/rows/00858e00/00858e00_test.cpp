#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#define FABLE_RETAIL_SHOP_STRING_DATA_CTORS26
#ifdef FABLE_TEST_LINK_SUBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_ERASE
#define FABLE_RETAIL_CCHARSTRING_GETASLOWERCASE
#include "fable_compiler.h"
#include "rebuild_abi.h"
#include "fable_string.h"
#include "stlport/fable_containers.h"
extern "C" void FABLE_FASTCALL StrikeHelper(const CCharString&,std::vector<CCharString>&,bool,bool,bool);
// VC7.1 generated this anonymous-namespace suffix for 00858e00.cpp in the lane.
// Bind the fixture's entry directly to the function in the graded production object.
#pragma comment(linker,"/alternatename:@StrikeHelper@20=?GetHelperPointNamesFromStrikeEventName@?A0x1421cd11@@YIXABVCCharString@@AAV?$vector@VCCharString@@V?$allocator@VCCharString@@@std@@@std@@_N22@Z")
#else
#include "00858e00.cpp"
#define StrikeHelper GetHelperPointNamesFromStrikeEventName
#endif

bool FABLE_FASTCALL GFAssertFailed(const char*,const char*,const char*,unsigned long) { abort(); return false; }

template<> void CBasicString<char>::SetString(const char* text, unsigned long length)
{
    PData=new char[length+1];
    memcpy(PData,text,length);
    PData[length]=0;
    StringLength=length;
    DataLength=length+1;
}
const char CCharString::NullChar=0;
CCharString::CCharString() : PStringData(0) {}
CCharString::CCharString(const char* value,long length)
    : PStringData(value && *value ? new CCharStringData(value, length<0 ? strlen(value) : length) : 0) {}
CCharString::CCharString(const CCharString& source)
    : PStringData(source.PStringData ? new CCharStringData(source.GetAsCharArray(),source.GetLength()) : 0) {}
CCharString::~CCharString()
{
    if (PStringData) {
        delete[] PStringData->Data.PeekData();
        delete PStringData;
    }
}
const CCharString& CCharString::operator=(const CCharString& source)
{
    CCharString temporary(source);
    CCharStringData* previous=PStringData;
    PStringData=temporary.PStringData;
    temporary.PStringData=previous;
    return *this;
}
void CCharString::Erase(long position,long count)
{
    if (position!=0 || count<0 || count>GetLength()) abort();
    *this=CCharString(GetAsCharArray()+count,-1);
}
CCharString CCharString::GetAsLowerCase() const
{
    CCharString result(*this);
    if (result.PStringData) {
        char* text=const_cast<char*>(result.GetAsCharArray());
        for (;*text;++text) *text=(char)tolower((unsigned char)*text);
    }
    return result;
}
CCharString FABLE_FASTCALL operator+(const char* left,const CCharString& right)
{
    const size_t left_length=strlen(left);
    char* buf=new char[left_length+right.GetLength()+1];
    memcpy(buf,left,left_length);
    strcpy(buf+left_length,right.GetAsCharArray());
    CCharString result(buf,-1);
    delete[] buf;
    return result;
}

extern const CCharString STRIKE_EVENT_WEAPON_START_IDENTIFIER("STRIKE_START_CARRIED_",-1);
extern const CCharString STRIKE_EVENT_WEAPON_END_IDENTIFIER("STRIKE_END_CARRIED_",-1);
extern const CCharString STRIKE_EVENT_START_IDENTIFIER("STRIKE_START_",-1);
extern const CCharString STRIKE_EVENT_END_IDENTIFIER("STRIKE_END_",-1);

int main()
{
    struct Case { const char* input; bool weapon,legacy,primary; const char* first; const char* second; };
    const Case cases[]={
        {"STRIKE_START_CARRIED_LeftHAND",true,true,false,"weapon_pos_lefthand",0},
        {"STRIKE_END_CARRIED_RightHAND",true,false,true,"weapon_pos_righthand",0},
        {"STRIKE_START_Arm",false,false,false,"weapon_pos_arm",0},
        {"STRIKE_END_FoOt",false,false,true,"weapon_pos_foot",0},
        {"STRIKE_START_",false,false,false,"weapon_pos_",0},
        {"",false,true,true,"weapon_pos_a","weapon_pos_b"},
        {"",false,true,false,"weapon_pos_c","weapon_pos_d"}
    };
    // The first append grows an empty vector. Later calls also exercise the existing capacity.
    std::vector<CCharString> names;
    for (unsigned int i=0;i<sizeof(cases)/sizeof(cases[0]);++i) {
        const Case& c=cases[i];
        CCharString event(c.input,-1);
        const unsigned int saved=names.size();
        StrikeHelper(event,names,c.weapon,c.legacy,c.primary);
        if (strcmp(event.GetAsCharArray(),c.input) || names.size()!=saved+(c.second ? 2 : 1) ||
            strcmp(names[saved].GetAsCharArray(),c.first) ||
            (c.second && strcmp(names[saved+1].GetAsCharArray(),c.second))) return 1;
    }
    puts("00858e00_TEST PASS");
    return 0;
}
