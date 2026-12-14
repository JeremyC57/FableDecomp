// Flags: /O2 /Oy /W3
// Leaf: ??H@YI?AVCCharString@@PBDABV0@@Z
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRINGDATA_FRIEND
#define FABLE_RETAIL_SHOP_STRING_DATA_CTORS26
#include "fable_string.h"

inline CCharStringData* CCharString::AllocStringData(const char* text,long length)
{
    if (length == -1) return new CCharStringData(text);
    return new CCharStringData(text,length);
}
inline CCharString::CCharString(const CCharString& other) : PStringData(0)
{
    ++NoStrings;
    if (&other != this) {
        if (PStringData) UnassignString();
        CCharStringData* data = other.PStringData;
        if (data) { PStringData = data; ++data->NoRefs; }
    }
}
inline CCharString::~CCharString() { UnassignString(); --NoStrings; }

inline CCharString::CCharString(const char* text,long length) : PStringData(0)
{
    ++NoStrings;
    if (PStringData) UnassignString();
    if (text && *text) PStringData=AllocStringData(text,length);
}

CCharString __fastcall operator+(const char* left,const CCharString& right)
{
    CCharString result(left);
    result += right;
    return result;
}
