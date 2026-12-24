// CPersistContext::Transfer(C2DVector& value) -- binary-only, unnamed 2D vector transfer: CRC check, then load or save by mode
// Leaf: ??$Transfer@VC2DVector@@@CPersistContext@@QAEXAAVC2DVector@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004568BC, 71 bytes, `ret 4`; ecx = the context, one pushed field address.
// Identity: the family of the landed Transfer<long> 0x00431102 and Transfer<float> 0x00431061 (CheckCRC(""), Mode +0x18, PLoadStream +0x24,
//   PSaveStream +0x28), with T from the two stream functions that it calls; the callers pass C2DVector members of their defs (0x004678E2 (13 times), 0x00456883, 0x0046EE6A, 0x004F9A90).
// Callees: CPersistContext::CheckCRC 0x00404500, CDataInputStream::Read2DVector 0x00995030, CDataOutputStream::Write2DVector 0x00993F90.
// Shape: size TU with frame pointers; two cases, laid out behind the default.
#pragma optimize("s", on)
#pragma optimize("y", off)
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM
#define FABLE_RETAIL_CDATAINPUTSTREAM_READ2DVECTOR
#include "engine/CMemoryDataInputStream.h"
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#include "engine/CDataOutputStream.h"
#include "engine/C2DVector.h"
#define FABLE_RETAIL_CPERSISTCONTEXT
#include "fable_persist_context.h"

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
