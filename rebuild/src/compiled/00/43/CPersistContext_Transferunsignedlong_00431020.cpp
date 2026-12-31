// CPersistContext::Transfer(unsigned long& value) -- binary-only, unnamed unsigned long transfer: CRC check, then load or save by mode
// Leaf: ??$Transfer@K@CPersistContext@@QAEXAAK@Z
// Retail: Fable.exe @ 0x00431020, 65 bytes, `ret 4`; ecx = the context, one pushed field address. No Ego_r.pdb symbol
// takes only the value (the PDB has ??$Transfer@K@CPersistContext@@QAEXPBDAAK... with a name); the parameter list is a
// placeholder, as for the landed Transfer<float> 0x00431061 (same body with WriteFloat / CPersistTraits<float>).
// Identity (T = unsigned long): CHasNameDef::Transfer (0x004DF77C) calls it exactly three times, on +0x28/+0x2C/+0x30 = struct_layouts_egor CHasNameDef DefaultNameTag/Home/Occupation, all ulong; CBettingDef::Transfer (0x004DF5C7) calls the long twin 0x00431102 three times (MinBet/MaxBet/BetIncrement, long) and this one five times (Bet/PlayersMoney/Question/Continue/Cancel, ulong). Ego_r.pdb has both ??$Transfer@K@ and ??$Transfer@J@; no ICF in retail, so the twins split by T.
// Body: CheckCRC("") (0x00404500, the pooled empty literal 0x0122D70E); a CPersistTraits<unsigned long> local (value zeroed,
// `and [ebp-4],0`); Mode (+0x18) 2 = binary load: traits.TransferBinaryIn(*PLoadStream (+0x24), value) (0x0040F8A0);
// 3 = binary save: PSaveStream (+0x28)->WriteSLONG(value) (0x00993EB0; landed TUs bind 0x00993EA0 = WriteULONG and
// 0x00993EB0 = WriteSLONG, and both the long and the unsigned long instantiation call 0x00993EB0).
// Replaces a pack(1) `struct T::UpdateShadowScene` model with fake profiler names (FINDINGS chunk 382).
// Layout: Ego_r.pdb CPersistContext -- Mode +0x18, PLoadStream +0x24, PSaveStream +0x28.
// The classes come from the shared headers.
// Shape: size TU with frame pointers (`push ebp / mov ebp,esp`, `leave`).
#include "fable_compiler.h"
#pragma optimize("s", on)
#define FABLE_RETAIL_CPERSISTCONTEXT
#define FABLE_RETAIL_CPERSISTTRAITS
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#include "engine/CDataOutputStream.h"
#include "engine/CPersistContext.h"
#include "engine/CPersistTraits.h"

template <> inline void CPersistContext::Transfer<unsigned long>(unsigned long& value)
{
    CheckCRC("");
    CPersistTraits<unsigned long> traits;
    switch (Mode) {
    case MODE_LOAD_BINARY:
        traits.TransferBinaryIn(*PLoadStream, value);
        break;
    case MODE_SAVE_BINARY:
        traits.TransferBinaryOut(*PSaveStream, value);
        break;
    }
}

namespace {
// Inline-budget: scaffolding, not retail: makes this object emit the function above as the pick-any copy its callers have. Internal to this TU; never called.
typedef void (CPersistContext::*FunctionPtr)(unsigned long&);
FunctionPtr AddressOfFunction() { return &CPersistContext::Transfer<unsigned long>; }
}
