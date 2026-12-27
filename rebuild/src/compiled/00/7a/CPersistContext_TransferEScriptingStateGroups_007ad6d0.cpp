// CPersistContext::Transfer<EScriptingStateGroups>(const char* name, EScriptingStateGroups& value, const EScriptingStateGroups& defaultValue) -- persist one EScriptingStateGroups member: CRC-check the key, then by mode text load (seeding the default first when asked), text save, binary load, binary save, or reset to the default
// Leaf: ??$Transfer@W4EScriptingStateGroups@@@CPersistContext@@QAEXPBDAAW4EScriptingStateGroups@@ABW41@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x007AD6D0, 216 bytes incl. the 5-entry jump table, `ret 0Ch`.
// Callees: CPersistContext::CheckCRC 0x00404500, CDataOutputStream::WriteSLONG 0x00993EB0, CPersistTraits<EScriptingStateGroups>::TransferBinaryIn 0x007AD7F0, CPersistContext::TransferObjectSaveText 0x009BAD60 and
//   TransferObjectLoadText 0x009BBA40 (both take the CPersistContext_TransferableComponent<EScriptingStateGroups> wrapper, vtable 0x0126D3AC).
// Shape: the speed-TU persist switch of the landed Transfer<EArcheryState> 0x00CDCC20 / Transfer<ENumAcceptedBoasts>
//   0x004B8D70 (mode +0x18: 0 text load, 1 text save, 2 binary load, 3 binary save, 4 reset; `default: __assume(0)`
//   gives the bare table jump, the case bodies laid out 4,3,2,1,0). The 8-byte frame is the {vtable, value*} wrapper
//   of the two text arms.
//   Here the traits object (CPersistTraits<T> = { T DefaultVal; }) is declared at function scope with a
//   value-initialising constructor: it is zeroed once before the jump (`mov [esp+14h],0`, the dead key-argument
//   slot) and the binary-load arm passes that slot, as in the landed Transfer<EArcheryState> 0x00CDCC20.
#define FABLE_RETAIL_CPERSISTCONTEXT
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_CPERSISTTRAITS
#include "engine/CDataOutputStream.h"
#include "engine/CPersistContext.h"
#include "engine/CPersistTraits.h"
#include "engine/CPersistContext_TransferableComponent.h"
#include "engine/EScriptingStateGroups.h"

template <class T>
void CPersistContext::Transfer(const char* name, T& value, const T& defaultValue)
{
    CheckCRC(name);
    CPersistTraits<T> traits;
    switch (Mode) {
    case MODE_CLEAR:
        value = defaultValue;
        break;
    case MODE_SAVE_BINARY:
        PSaveStream->WriteSLONG(value);
        break;
    case MODE_LOAD_BINARY: {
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

template void CPersistContext::Transfer<EScriptingStateGroups>(const char* name, EScriptingStateGroups& value, const EScriptingStateGroups& defaultValue);