// Leaf: ??$Transfer@VC3DVector@@@CPersistContext@@QAEXAAVC3DVector@@@Z
// public: void __thiscall CPersistContext::Transfer<class C3DVector>(class C3DVector &)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00456903.
#pragma optimize("s", on)
#pragma optimize("y", off)
#define FABLE_RETAIL_CPERSISTCONTEXT
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CDATAINPUTSTREAM_TEXT
#include "engine/C3DVector.h"
#include "engine/CMemoryDataInputStream.h"
#include "engine/CDataOutputStream.h"
#include "engine/CPersistContext.h"
template <> void CPersistContext::Transfer<C3DVector>(C3DVector& value)
{
    CheckCRC("");
    switch (Mode) {
    case MODE_LOAD_BINARY:
        value = PLoadStream->Read3DVector();
        break;
    case MODE_SAVE_BINARY:
        PSaveStream->Write3DVector(value);
        break;
    }
}
