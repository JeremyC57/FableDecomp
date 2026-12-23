// CPersistContext::Transfer<CDefIndex>(CDefIndex& value) -- binary-only, unnamed CDefIndex transfer: CRC check, then load or save by mode
// Leaf: ??$Transfer@VCDefIndex@@@CPersistContext@@QAEXAAVCDefIndex@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004522F4.
// Form: the landed sibling 0x00431020 (Transfer<unsigned long>) with CDefIndex; replaces a model with fake lighting names.
#include "fable_compiler.h"
#pragma optimize("s", on)
#pragma optimize("y", off)
#define FABLE_RETAIL_CPERSISTCONTEXT
#define FABLE_RETAIL_CPERSISTTRAITS
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_CDEFINDEX_INLINE_DEFAULT_CTOR
#include "engine/CDataOutputStream.h"
#include "engine/CPersistContext.h"
#include "engine/CDefIndex.h"
#include "engine/CPersistTraits.h"

template <> void CPersistContext::Transfer<CDefIndex>(CDefIndex& value)
{
    CheckCRC("");
    CPersistTraits<CDefIndex> traits;
    switch (Mode) {
    case MODE_LOAD_BINARY:
        traits.TransferBinaryIn(*PLoadStream, value);
        break;
    case MODE_SAVE_BINARY:
        traits.TransferBinaryOut(*PSaveStream, value);
        break;
    }
}
