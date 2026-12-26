// CPersistContext::Transfer<CRGBColour>(const char* name, CRGBColour& value, const CRGBColour& defaultValue) -- persist one CRGBColour member: CRC-check the key, then by mode text load (seeding the default first when asked), text save, binary load, binary save, or reset to the default
// Leaf: ??$Transfer@VCRGBColour@@@CPersistContext@@QAEXPBDAAVCRGBColour@@ABV1@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006420F0, 208 bytes incl. the 5-entry jump table, `ret 0Ch`.
// Callees: CPersistContext::CheckCRC 0x00404500, CDataOutputStream::WriteColour 0x00993F30, CDataInputStream::ReadColour 0x009945E0, CPersistContext::TransferObjectSaveText 0x009BAD60 and
//   TransferObjectLoadText 0x009BBA40 (both take the CPersistContext_TransferableComponent<CRGBColour> wrapper, vtable 0x0125A188).
// Shape: the speed-TU persist switch of the landed Transfer<EArcheryState> 0x00CDCC20 / Transfer<ENumAcceptedBoasts>
//   0x004B8D70 (mode +0x18: 0 text load, 1 text save, 2 binary load, 3 binary save, 4 reset; `default: __assume(0)`
//   gives the bare table jump, the case bodies laid out 4,3,2,1,0). The 8-byte frame is the {vtable, value*} wrapper
//   of the two text arms.
//   CPersistTraits<CRGBColour>'s binary transfers are inline: the save passes the value by reference to WriteColour;
//   the load copies ReadColour's by-value result (a hidden-pointer return: CRGBColour has user constructors, so it is
//   not returned in eax) as one dword; the result temporary is homed in the dead defaultValue-argument slot
//   (`lea edx,[esp+1Ch]`).
#define FABLE_RETAIL_CPERSISTCONTEXT
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM
#define FABLE_RETAIL_CRGBCOLOUR_DWORD_COPY
#include "engine/CMemoryDataInputStream.h"
#include "engine/CDataOutputStream.h"
#include "engine/CRGBColour.h"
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
        PSaveStream->WriteColour(value);
        break;
    case MODE_LOAD_BINARY: {
        value = PLoadStream->ReadColour();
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

template void CPersistContext::Transfer<CRGBColour>(const char* name, CRGBColour& value, const CRGBColour& defaultValue);