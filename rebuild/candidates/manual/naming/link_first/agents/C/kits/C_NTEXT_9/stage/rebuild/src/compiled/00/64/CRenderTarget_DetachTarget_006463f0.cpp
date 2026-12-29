// NPlayerGui::CDrawQuestInfo::OracleSymbolPopFront() -- drops the oldest oracle symbol, when there is one.
// Leaf: ?OracleSymbolPopFront@CDrawQuestInfo@NPlayerGui@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x006463F0. Name: Ego_r.pdb and FableWin.pdb. Callee: std::list<long>::pop_front 0x00655A2E, as a jump.
// Layout: OracleSymbols +0x40.
#define FABLE_RETAIL_CDRAWQUESTINFO_ORACLESYMBOLS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_STLP_LIST
#include "stlport/fable_containers.h"
template <> void std::list<long>::pop_front();   // out of line at 0x00655A2E
#include "engine/NPlayerGui_CDrawQuestInfo.h"
#pragma optimize("s", on)

void NPlayerGui::CDrawQuestInfo::OracleSymbolPopFront()
{
    if (!OracleSymbols.empty())
        OracleSymbols.pop_front();
}
