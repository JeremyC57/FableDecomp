// CPersistContext::Transfer<COpinionTransientOffset>(const char* name, COpinionTransientOffset& value, const COpinionTransientOffset& defaultValue) -- persist one COpinionTransientOffset member: CRC-check the key, then by mode text load (seeding the default first when asked), text save, binary load, binary save, or reset to the default
// Leaf: ??$Transfer@VCOpinionTransientOffset@@@CPersistContext@@QAEXPBDAAVCOpinionTransientOffset@@ABV1@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00685F80, 264 bytes incl. the 5-entry jump table, `ret 0Ch`.
// Callees: CPersistContext::CheckCRC 0x00404500, CDataOutputStream vtable slot +0x10 (Write(const void*, long)), COpinionTransientOffset::TransferBinaryIn 0x004793F8 (an ILT thunk), CPersistContext::TransferObjectSaveText 0x009BAD60 and
//   TransferObjectLoadText 0x009BBA40 (both take the CPersistContext_TransferableComponent<COpinionTransientOffset> wrapper, vtable 0x0125BAB0).
// Shape: the speed-TU persist switch of the landed Transfer<EArcheryState> 0x00CDCC20 / Transfer<ENumAcceptedBoasts>
//   0x004B8D70 (mode +0x18: 0 text load, 1 text save, 2 binary load, 3 binary save, 4 reset; `default: __assume(0)`
//   gives the bare table jump, the case bodies laid out 4,3,2,1,0). The 8-byte frame is the {vtable, value*} wrapper
//   of the two text arms.
//   COpinionTransientOffset is a 24-byte POD (six dwords: the reset and the seeded load copy it field by field); its
//   binary save is a raw 0x18-byte virtual Write of the save stream, its binary load the member TransferBinaryIn.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCCREATUREOPINIONOFHERO
#define FABLE_RETAIL_CTCCREATUREOPINIONOFHERO_SERIALISE
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_CPERSISTCONTEXT
#define FABLE_RETAIL_COPINIONTRANSIENTOFFSET_BINARY
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CDataOutputStream.h"
#include "engine/CPersistContext.h"
#include "engine/CPersistContext_TransferableComponent.h"
#include "engine/CTCCreatureOpinionOfHero.h"

template <class T>
void CPersistContext::Transfer(const char* name, T& value, const T& defaultValue)
{
    CheckCRC(name);
    switch (Mode) {
    case MODE_CLEAR:
        value = defaultValue;
        break;
    case MODE_SAVE_BINARY:
        PSaveStream->Write(&value, sizeof(T));
        break;
    case MODE_LOAD_BINARY: {
        value.TransferBinaryIn(*PLoadStream);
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

template void CPersistContext::Transfer<COpinionTransientOffset>(const char* name, COpinionTransientOffset& value, const COpinionTransientOffset& defaultValue);