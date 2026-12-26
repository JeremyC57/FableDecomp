// CPersistContext::Transfer<double>(const char* name, double& value, const double& defaultValue) -- persist one double member: CRC-check the key, then by mode text load (seeding the default first when asked), text save, binary load, binary save truncated to a long, or reset to the default
// Leaf: ??$Transfer@N@CPersistContext@@QAEXPBDAANABN@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004AB710, 212 bytes incl. the 5-entry jump table, `ret 0Ch`.
// Callees: CPersistContext::CheckCRC 0x00404500, __ftol2 0x00BFEA70, CDataOutputStream::WriteSLONG 0x00993EB0, CPersistTraits<double>::TransferBinaryIn 0x004AA360, CPersistContext::TransferObjectSaveText 0x009BAD60 and
//   TransferObjectLoadText 0x009BBA40 (both take the CPersistContext_TransferableComponent<double> wrapper, vtable 0x01238C80).
// Shape: the speed-TU persist switch of the landed Transfer<EArcheryState> 0x00CDCC20 / Transfer<ENumAcceptedBoasts>
//   0x004B8D70 (mode +0x18: 0 text load, 1 text save, 2 binary load, 3 binary save, 4 reset; `default: __assume(0)`
//   gives the bare table jump, the case bodies laid out 4,3,2,1,0). The 8-byte frame is the {vtable, value*} wrapper
//   of the two text arms.
//   The binary save writes the value truncated to a long (`fld ; call __ftol2 ; push eax`). The binary-load arm's
//   traits object (PDB: CPersistTraits<double> = { double DefaultVal; }, user ctor, nothing stored) is 8 bytes, too
//   big for an argument slot, so the block-scoped named local shares the 8-byte frame with the text wrapper
//   (`lea ecx,[esp+10h]`); a temporary or a function-scope local gets a frame of its own.
#define FABLE_RETAIL_CPERSISTCONTEXT
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#include "engine/CDataOutputStream.h"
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
        PSaveStream->WriteSLONG((long)value);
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

template void CPersistContext::Transfer<double>(const char* name, double& value, const double& defaultValue);