// CPersistContext::Transfer<C2DVector>(const char* name, C2DVector& value, const C2DVector& defaultValue) -- persist one C2DVector member: CRC-check the key, then by mode text load (seeding the default first when asked), text save, binary load, binary save, or reset to the default
// Leaf: ??$Transfer@VC2DVector@@@CPersistContext@@QAEXPBDAAVC2DVector@@ABV1@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00800B90, 204 bytes incl. the 5-entry jump table, `ret 0Ch`.
// Callees: CPersistContext::CheckCRC 0x00404500, CDataOutputStream::Write2DVector 0x00993F90, CMemoryDataInputStream::ReadC2DVector 0x00995030 (manifest label "CPersistTraits<CFloatRange>::TransferBinaryIn" is propagated), CPersistContext::TransferObjectSaveText 0x009BAD60 and
//   TransferObjectLoadText 0x009BBA40 (both take the CPersistContext_TransferableComponent<C2DVector> wrapper, vtable 0x01272208).
// Shape: the speed-TU persist switch of the landed Transfer<EArcheryState> 0x00CDCC20 / Transfer<ENumAcceptedBoasts>
//   0x004B8D70 (mode +0x18: 0 text load, 1 text save, 2 binary load, 3 binary save, 4 reset; `default: __assume(0)`
//   gives the bare table jump, the case bodies laid out 4,3,2,1,0). The 8-byte frame is the {vtable, value*} wrapper
//   of the two text arms.
//   CPersistTraits<C2DVector>'s binary transfers are inline: the save passes the value by reference to
//   Write2DVector; the load is CPersistTraits<C2DVector>::TransferBinaryIn inlined on a block-scoped traits local
//   (PDB shape { C2DVector DefaultVal; }): it assigns ReadC2DVector's by-value result (non-POD C2DVector: hidden-pointer
//   return into the 8-byte frame it shares with the text wrapper) and VC7.1 tail-merges that copy into the reset arm
//   (`jmp` back to the two-dword copy, eax = source). A bare `value = ReadC2DVector()` temporary gets its own frame
//   slot (0x10 frame); a named result local copies from the frame instead of eax.
#define FABLE_RETAIL_CPERSISTCONTEXT
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM
#define FABLE_RETAIL_CDATAINPUTSTREAM_READ2DVECTOR
#define FABLE_RETAIL_CPERSISTTRAITS_C2DVECTOR_BINARYIN
#include "engine/CMemoryDataInputStream.h"
#include "engine/CDataOutputStream.h"
#include "engine/C2DVector.h"
#include "engine/CPersistContext.h"
#include "engine/CPersistTraits.h"
#include "engine/CPersistContext_TransferableComponent.h"

template <class T>
void CPersistContext::Transfer(const char* name, T& value, const T& defaultValue)
{
    CheckCRC(name);
    switch (Mode) {
    case MODE_CLEAR:
        value = defaultValue;
        break;
    case MODE_SAVE_BINARY:
        PSaveStream->Write2DVector(value);
        break;
    case MODE_LOAD_BINARY: {
        CPersistTraits<T> traits;
        traits.TransferBinaryIn(*PLoadStream, value);
        break;
    }
    case MODE_SAVE_TEXT: {
        CPersistContext_TransferableComponent<T> item(value);
        TransferObjectSaveText(name, item);
        break;
    }
    case MODE_LOAD_TEXT: {
        if (UseDefaults)
            value = defaultValue;
        CPersistContext_TransferableComponent<T> item(value);
        TransferObjectLoadText(name, item);
        break;
    }
    default:
        __assume(0);
    }
}

template void CPersistContext::Transfer<C2DVector>(const char* name, C2DVector& value, const C2DVector& defaultValue);