// NPlayerGui::CDrawQuestInfo::OracleSymbolSize() -- the number of oracle symbols queued (OracleSymbols, std::list<long> +0x40)
// Leaf: ?OracleSymbolSize@CDrawQuestInfo@NPlayerGui@@QAEJXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00647308, size-optimised: walks the STLport list from the sentinel's next to the sentinel.
// Header port (NF548, 2026-11-30; PLAN2 P5a, NF524 port_onto_header / R522-7): the stand-in CDrawQuestInfo_Retail::GetElementCount
//   replaced by the shared engine/NPlayerGui_CDrawQuestInfo.h: the Ego_r.pdb declaration under FABLE_RETAIL_CDRAWQUESTINFO_ORACLESYMBOLS
//   (the opt-in of the landed caller 0x007E6750) and the header's OracleSymbols list (+0x40), with the base switches of the landed
//   sibling 0x0064A3A1 OracleSymbolPushBack and the caller's FABLE_RETAIL_STLP_LIST (STLport list size()); the count is the list's own size(). Defined on the real class in the PDB spelling
//   ?OracleSymbolSize@CDrawQuestInfo@NPlayerGui@@QAEJXZ, which the table already binds to this address (witness 0x007E6750).
//   Was ?GetElementCount@CDrawQuestInfo_Retail@@QAEJXZ. The size-optimisation pragma sits after the includes (F519-3).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CDRAWQUESTINFO_ORACLESYMBOLS
#include "engine/NPlayerGui_CDrawQuestInfo.h"
#pragma optimize("s", on)

namespace NPlayerGui {

long CDrawQuestInfo::OracleSymbolSize()
{
    return OracleSymbols.size();
}

}
