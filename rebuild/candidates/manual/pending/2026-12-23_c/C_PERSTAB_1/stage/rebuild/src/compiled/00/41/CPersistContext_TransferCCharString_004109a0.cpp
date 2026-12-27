// CPersistContext::Transfer<CCharString>(const char* name, CCharString& value, const CCharString& defaultValue) -- persist one string member: CRC-check the key, then by mode reset to the default, binary save, binary load, text save or text load (seeding the default first when asked)
// Leaf: ??$Transfer@VCCharString@@@CPersistContext@@QAEXPBDAAVCCharString@@ABV1@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004109A0, 247 bytes + 20-byte jump table, `ret 0Ch`.
// Label correction: catalogued as Transfer<CIntelligentPointer<CThing>>, but every arm works on a CCharString: the reset arm
//   calls CCharString::operator= 0x0099EFB0, the binary-save arm CDataOutputStream::WriteNullTerminatedString 0x00995AE0, the
//   binary-load arm CDataInputStream slot 6 (ReadNullTerminatedString 0x00994C80, returns CCharString by value) and the traits
//   object is a default-constructed CCharString (0x0099E4B0) destroyed with ~CCharString 0x0099EAE0: this is Transfer<CCharString>.
// Callees: CPersistContext::CheckCRC 0x00404500, CCharString::CCharString() 0x0099E4B0, ~CCharString 0x0099EAE0,
//   CCharString::operator= 0x0099EFB0, WriteNullTerminatedString 0x00995AE0, TransferObjectSaveText 0x009BAD60,
//   TransferObjectLoadText 0x009BBA40 (wrapper CPersistContext_TransferableComponent<CCharString>, vtable 0x0122DEFC).
// Shape: same template as the landed enum instantiations (0x00EB65A0): the persist mode (+0x18) is a closed enum, the switch
//   ends in `default: __assume(0)`, every case arm `return`s (so case 0 runs the traits destructor before popping the
//   shrink-wrapped ebx; the enum instantiation 0x00EB65A0 compiles the same either way) and the case bodies are laid out
//   in source order 4,3,2,1,0. CPersistTraits<T> holds a
//   `T DefaultVal`; declared at function scope it is constructed once before the jump in the dead `name` argument slot (the
//   name itself is kept in edi) and destroyed on every exit. The traits' TransferBinaryIn is inline here
//   (`value = stream->ReadNullTerminatedString()`): its by-value result lands in the dead `defaultValue` slot.
#define FABLE_RETAIL_CPERSISTCONTEXT
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_CPERSISTTRAITS
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM
#define FABLE_RETAIL_CPERSISTTRAITS_CCHARSTRING_BINARYIN
#include "engine/CMemoryDataInputStream.h"
#include "engine/CDataOutputStream.h"
#include "engine/CPersistContext.h"
#include "engine/CPersistTraits.h"
#include "engine/CPersistContext_TransferableComponent.h"
#include "fable_string.h"

template <class T>
void CPersistContext::Transfer(const char* name, T& value, const T& defaultValue)
{
    CheckCRC(name);
    CPersistTraits<T> traits;
    switch (Mode) {
    case MODE_CLEAR:
        value = defaultValue;
        return;
    case MODE_SAVE_BINARY:
        PSaveStream->WriteNullTerminatedString(value);
        return;
    case MODE_LOAD_BINARY:
        traits.TransferBinaryIn(*PLoadStream, value);
        return;
    case MODE_SAVE_TEXT: {
        CPersistContext_TransferableComponent<T> item(value);
        TransferObjectSaveText(name, item);
        return;
    }
    case MODE_LOAD_TEXT: {
        if (UseDefaults)
            value = defaultValue;
        CPersistContext_TransferableComponent<T> item(value);
        TransferObjectLoadText(name, item);
        return;
    }
    default:
        __assume(0);
    }
}

template void CPersistContext::Transfer<CCharString>(const char* name, CCharString& value, const CCharString& defaultValue);