// void std::_Construct<std::pair<std::vector<std::pair<EAttackHistoryType, EDamageAttribute>, std::allocator<std::pair<EAttackHistoryType, EDamageAttribute>>>, float>, std::pair<std::vector<std::pair<EAttackHistoryType, EDamageAttribute>, std::allocator<std::pair<EAttackHistoryType, EDamageAttribute>>
// Leaf: ??$_Construct@U?$pair@V?$vector@U?$pair@W4EAttackHistoryType@@W4EDamageAttribute@@@std@@V?$allocator@U?$pair@W4EAttackHistoryType@@W4EDamageAttribute@@@std@@@2@@std@@M@std@@U12@@std@@YIXPAU?$pair@V?$vector@U?$pair@W4EAttackHistoryType@@W4EDamageAttribute@@@std@@V?$allocator@U?$pair@W4EAttackHistoryType@@W4EDamageAttribute@@@std@@@2@@std@@M@0@ABU10@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006DBA30.
// __fastcall(dest, src): ecx=dest pair (esi), edx=src pair (edi).
// If dest!=0: construct dest->first (thiscall this=&dest->first=dest, arg=src),
// then copy float second [esi+0xc] = [edi+0xc]. Allocator arg is stateless -> elided.
// Name: the STLport 4.6 form of this body on its real element types (no PDB name set lists this instance).
#define FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
enum EAttackHistoryType { };
enum EDamageAttribute { };
typedef std::vector<std::pair<EAttackHistoryType, EDamageAttribute> > THistory;
typedef std::pair<THistory, float> TElement;
template <> THistory::vector(const THistory&);   // 0x004F9408
template void __fastcall std::_Construct(TElement*, const TElement&);
