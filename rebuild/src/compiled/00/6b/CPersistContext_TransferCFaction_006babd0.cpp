// CPersistContext::Transfer<CFaction>(const char* name, CFaction& value, const CFaction& defaultValue) -- persist one CFaction member: CRC-check the key, then by mode text load (seeding the default first when asked), text save, binary load, binary save, or reset to the default
// Leaf: ??$Transfer@VCFaction@@@CPersistContext@@QAEXPBDAAVCFaction@@ABV1@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006BABD0, 272 bytes incl. the 5-entry jump table, `ret 0Ch`.
// Callees: CPersistContext::CheckCRC 0x00404500, CFaction::CFaction 0x006BA420, CFaction::~CFaction 0x006BA6D0, CFaction::operator= 0x006BA0D0, CPersistTraits<CFaction>::TransferBinaryOut 0x006BA030 and TransferBinaryIn 0x006BA8B0, CPersistContext::TransferObjectSaveText 0x009BAD60 and
//   TransferObjectLoadText 0x009BBA40 (both take the CPersistContext_TransferableComponent<CFaction> wrapper, vtable 0x0125D560).
// Shape: the speed-TU persist switch of the landed Transfer<EArcheryState> 0x00CDCC20 / Transfer<ENumAcceptedBoasts>
//   0x004B8D70 (mode +0x18: 0 text load, 1 text save, 2 binary load, 3 binary save, 4 reset; `default: __assume(0)`
//   gives the bare table jump, the case bodies laid out 4,3,2,1,0). The 8-byte frame is the {vtable, value*} wrapper
//   of the two text arms.
//   The traits object (PDB: CPersistTraits<CFaction> = { CFaction DefaultVal; }) is a function-scope local: its
//   implicit ctor/dtor build and destroy the 0x1c-byte CFaction DefaultVal (`lea ecx,[esp+10h]` before the jump,
//   the dtor call on every exit; no EH frame, the TU has no /EHsc), and the binary arms call its out-of-line
//   TransferBinaryOut/TransferBinaryIn. The reset and the seeded load use CFaction's out-of-line operator=.
//   Layout: CFaction is { CCharString Name; set AlliedFactions; set EnemyFactions; } (PDB, 36 bytes with 16-byte
//   sets); retail STLport sets are 12 bytes, so it is 0x1c here (frame 0x24 = 8-byte text wrapper + 0x1c traits).
//   The landed two-argument caller 0x006BAED0 models the same record as CNamedMapPair_006ba420.
//   The text-load arm ends in `return` rather than `break`: with `break` VC7.1 pops the ebx it saved for that arm
//   (the value pointer) before the shared traits-dtor tail; with `return` the arm keeps its own dtor copy and the
//   `pop ebx` follows it, as in retail.
// Naming (NF491 sr491): callee ?TransferBinaryOut@?$CPersistTraits@VCFaction@@@@QAEXPAVCDataOutputStream@@PBVCFaction@@@Z -> ?TransferBinaryOut@?$CPersistTraits@VCFaction@@@@QAEXAAVCDataOutputStream@@ABVCFaction@@@Z (ptr2ref p0; unit with the self 0x006BA030)
// Naming (NF491 sr491): callee ?TransferBinaryOut@?$CPersistTraits@VCFaction@@@@QAEXPAVCDataOutputStream@@PBVCFaction@@@Z -> ?TransferBinaryOut@?$CPersistTraits@VCFaction@@@@QAEXAAVCDataOutputStream@@ABVCFaction@@@Z (ptr2ref p1; unit with the self 0x006BA030)
#define FABLE_RETAIL_CPERSISTCONTEXT
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_CPERSISTTRAITS
#define FABLE_RETAIL_CFACTION_CTOR_OUTOFLINE
#define FABLE_RETAIL_CFACTION_ASSIGN_OUTOFLINE
#define FABLE_RETAIL_CPERSISTTRAITS_BINARYOUT_CONSTREF
#include "engine/CFaction.h"
#include "engine/CDataOutputStream.h"
#include "engine/CPersistContext.h"
#include "engine/CPersistTraits.h"
#include "engine/CPersistContext_TransferableComponent.h"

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
        traits.TransferBinaryOut(*PSaveStream, value);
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
        return;
    }
    default:
        __assume(0);
    }
}

template void CPersistContext::Transfer<CFaction>(const char* name, CFaction& value, const CFaction& defaultValue);