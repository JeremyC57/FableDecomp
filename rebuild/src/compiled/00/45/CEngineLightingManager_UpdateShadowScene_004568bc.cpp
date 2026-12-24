// Leaf: ??$Transfer@VC2DVector@@@CPersistContext@@QAEXAAVC2DVector@@@Z
// public: void __thiscall CPersistContext::Transfer<class C2DVector>(class C2DVector &)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004568BC.
#pragma optimize("s", on)
#pragma optimize("y", off)
#define FABLE_RETAIL_CPERSISTCONTEXT
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CDATAINPUTSTREAM_READ2DVECTOR
#define FABLE_RETAIL_CDATAINPUTSTREAM_TEXT
#include "engine/C2DVector.h"
#include "engine/C3DVector.h"
#include "engine/CMemoryDataInputStream.h"
#include "engine/CDataOutputStream.h"
#include "engine/CPersistContext.h"
template <> void CPersistContext::Transfer<C2DVector>(C2DVector& value)
{
    CheckCRC("");
    switch (Mode) {
    case MODE_LOAD_BINARY:
        value = PLoadStream->Read2DVector();
        break;
    case MODE_SAVE_BINARY:
        PSaveStream->Write2DVector(value);
        break;
    }
}
