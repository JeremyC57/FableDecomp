// Leaf: ?StatGetTypeName@CCoopSpiritDef@@SI?AVCCharString@@XZ
// Selection fix (PLAN3 S2_FC2S, advisor ruling S2_SUBDEF-4): the member is now an `inline` out-of-class definition with an address-taking
//   scaffolding helper (r16's form), so this object emits ?StatGetTypeName@CCoopSpiritDef@@SI?AVCCharString@@XZ pick-any (selection 2), as the
//   callers that see the class's in-class inline body do; HEAD emitted it NODUPLICATES (an out-of-line definition), which a link with any caller
//   copy rejects (LNK2005). FableWin.pdb has the 47-byte body in the user object debug\tc_coop_spirit.obj (inline). Bytes and relocations unchanged.
#define FABLE_RETAIL_CCOOPSPIRITDEF_DEFINE_STAT_NAME
#define FABLE_RETAIL_CTCCOOPSPIRIT_DEF
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#include "rebuild_abi.h"
#include "fable_string.h"
#include "engine/CCoopSpiritDef.h"

inline CCharString FABLE_FASTCALL CCoopSpiritDef::StatGetTypeName()
{
    return CCharString("CCoopSpiritDef", -1);
}
namespace {   // Fidelity: scaffolding, not retail (emits the inline member's pick-any COMDAT, as its callers' copies; never called; r16's form)
typedef CCharString (FABLE_FASTCALL *StatGetTypeNameCCoopSpiritDefPtr)();
StatGetTypeNameCCoopSpiritDefPtr AddressOfStatGetTypeNameCCoopSpiritDef() { return &CCoopSpiritDef::StatGetTypeName; }
}
