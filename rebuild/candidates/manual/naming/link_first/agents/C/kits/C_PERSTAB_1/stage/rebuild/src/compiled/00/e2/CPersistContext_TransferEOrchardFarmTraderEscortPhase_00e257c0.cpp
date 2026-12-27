// CPersistContext::Transfer<EOrchardFarmTraderEscortPhase>(const char* name, EOrchardFarmTraderEscortPhase& value, const EOrchardFarmTraderEscortPhase& defaultValue) -- persist one enum member ("OrchardFarmTraderEscortPhase"): CRC-check the key, then by mode text load (seeding the default first when asked), text save, binary load, binary save as a long, or reset to the default
// Leaf: ??$Transfer@W4EscortTraderManagerPhase@CQR_EscortTrader_ManagerScript@NScript@@@CPersistContext@@QAEXPBDAAW4EscortTraderManagerPhase@CQR_EscortTrader_ManagerScript@NScript@@ABW4123@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00E257C0, `ret 0Ch`. Called from the quest-script persist function at 0x00E25750 with the key "OrchardFarmTraderEscortPhase".
// Callees: CPersistContext::CheckCRC 0x00404500, CDataOutputStream::WriteSLONG 0x00993EB0 (catalogued "WriteCBYTE"),
//   CPersistTraits<T>::TransferBinaryIn 0x00E258A0, CPersistContext::TransferObjectSaveText 0x009BAD60 and TransferObjectLoadText
//   0x009BBA40 (both take the CPersistContext_TransferableComponent<T> wrapper, vtable 0x012E1DA4).
// Shape: the speed-optimised sibling of the landed size-TU CDefIndex instantiation 0x005CC1E8. The persist mode
//   (CPersistContext +0x18: 0 text load, 1 text save, 2 binary load, 3 binary save, 4 reset) is a closed enum, so the switch
//   ends in `default: __assume(0)` and VC7.1 emits the bare `jmp [eax*4+table]`; the case bodies are laid out in source
//   order and retail has them 4,3,2,1,0. this module's traits carries a `T DefaultVal` member; declared at function scope it is built (zeroed) once before the jump, in the dead key-argument slot, and the binary-load arm passes its address. The 8-byte frame is the {vtable, value*} wrapper of the text arms.
//   The enum's name is descriptive (from the key); it is a 4-byte enum written with WriteLong.
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CPERSISTCONTEXT
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_CPERSISTTRAITS
#define FABLE_RETAIL_CPERSISTTRAITS_DEFAULTVAL_COPYINIT
#include "engine/CDataOutputStream.h"
#include "engine/CPersistContext.h"
#include "engine/CPersistTraits.h"
#include "engine/CPersistContext_TransferableComponent.h"
#include "engine/CQR_EscortTrader_ManagerScript.h"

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
    case MODE_LOAD_BINARY:
        traits.TransferBinaryIn(*PLoadStream, value);
        break;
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

template void CPersistContext::Transfer<NScript::CQR_EscortTrader_ManagerScript::EscortTraderManagerPhase>(const char* name, NScript::CQR_EscortTrader_ManagerScript::EscortTraderManagerPhase& value, const NScript::CQR_EscortTrader_ManagerScript::EscortTraderManagerPhase& defaultValue);