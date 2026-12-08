// Leaf: ?ReadPresizedString@CDataInputStream@@QAE?AVCCharString@@XZ
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CDATAINPUTSTREAM_LOADGAME_PASS24
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CARRAY_SIZE_CTOR_OUTOFLINE   // DEF60 bq409: retail calls CArray<char>(unsigned) 0x00411910 out of line (FableWin twin calls ??0?$CArray@D@@QAE@I@Z)
#include "engine/CDataInputStream.h"
#include "engine/CArray.h"
#include "fable_string.h"
CCharString CDataInputStream::ReadPresizedString()
{
    unsigned long sz = ReadULONG();
    if (sz) {
        CArray<char> str(sz + 1);
        Read(str.GetAsCArray(), sz);
        str[sz] = 0;
        CCharString out_str(str.GetAsCArray(), -1);
        return out_str;
    }
    return CCharString("", -1);
}
