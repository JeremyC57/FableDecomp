// CPersistContext::Transfer<CCombatAbilityData>(CCombatAbilityData& value) -- binary-only, unnamed transfer of a combat ability's data: CRC check, a
//   default traits value, then the value's own virtual TransferBinaryIn / TransferBinaryOut by mode
// Leaf: ??$Transfer@VCCombatAbilityData@@@CPersistContext@@QAEXAAVCCombatAbilityData@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00452B4D, `ret 4`, thiscall (ecx = the context: Mode +0x18, PLoadStream +0x24, PSaveStream +0x28).
// Name: the form of the landed Transfer<CDefIndex> 0x004522F4; the callers are the Transfer functions of the combat ability definitions. The PDBs
//   have Transfer<T> with the name parameter and CPersistTraits<CCombatAbilityData>, whose two binary functions are expanded here.
// Callees: CheckCRC 0x00404500, CCombatAbilityData::CCombatAbilityData(ECombatAbilityInterfaceType) 0x0044C3EE.
#include "fable_compiler.h"
#pragma optimize("s", on)
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CPERSISTCONTEXT
#define FABLE_RETAIL_CPERSISTTRAITS
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_CCOMBATABILITYDATA
#include "fable_string.h"
#include "engine/CDataOutputStream.h"
#include "engine/CPersistContext.h"
#include "engine/CPersistTraits.h"
#include "engine/CCombatAbilityData.h"

template <> class CPersistTraits<CCombatAbilityData> {
public:
    CCombatAbilityData DefaultVal;
    CPersistTraits() : DefaultVal((ECombatAbilityInterfaceType)0) { }
    void TransferBinaryIn(CMemoryDataInputStream& stream, CCombatAbilityData& value) { value.TransferBinaryIn(stream, value); }
    void TransferBinaryOut(CDataOutputStream& stream, const CCombatAbilityData& value) { value.TransferBinaryOut(stream, value); }
};

template <> void CPersistContext::Transfer<CCombatAbilityData>(CCombatAbilityData& value)
{
    CheckCRC("");
    CPersistTraits<CCombatAbilityData> traits;
    switch (Mode) {
    case MODE_LOAD_BINARY:
        traits.TransferBinaryIn(*PLoadStream, value);
        break;
    case MODE_SAVE_BINARY:
        traits.TransferBinaryOut(*PSaveStream, value);
        break;
    }
}
