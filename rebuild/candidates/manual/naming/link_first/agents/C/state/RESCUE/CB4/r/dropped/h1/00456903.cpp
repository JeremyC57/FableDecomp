// CPersistContext::Transfer(C3DVector& value) -- binary-only, unnamed 3D vector transfer: CRC check, then load or save by mode
// Leaf: ??$Transfer@VC3DVector@@@CPersistContext@@QAEXAAVC3DVector@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00456903, 69 bytes, `ret 4`; ecx = the context, one pushed field address.
// Identity: the family of the landed Transfer<long> 0x00431102 and Transfer<float> 0x00431061 (CheckCRC(""), Mode +0x18, PLoadStream +0x24,
//   PSaveStream +0x28), with T from the two stream functions that it calls; the callers pass C3DVector members of their defs (0x00456883, 0x004678E2, 0x004736C4, 0x004DD924).
// Callees: CPersistContext::CheckCRC 0x00404500, CDataInputStream::Read3DVector 0x009950F0, CDataOutputStream::Write3DVector 0x00993FD0.
// Shape: size TU with frame pointers; two cases, laid out behind the default.
#pragma optimize("s", on)
#pragma optimize("y", off)
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM
#include "engine/CMemoryDataInputStream.h"
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#include "engine/CDataOutputStream.h"
#include "engine/C3DVector.h"
#define FABLE_RETAIL_CPERSISTCONTEXT
#include "fable_persist_context.h"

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
