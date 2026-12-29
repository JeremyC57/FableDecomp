// std::_Construct<CAttackHistoryCombo, CAttackHistoryCombo>(CAttackHistoryCombo* p, const CAttackHistoryCombo& value) -- STLport 4.6 _construct.h: null-tested placement copy of an attack-history combination
// Leaf: ??$_Construct@VCAttackHistoryCombo@@V1@@std@@YIXPAVCAttackHistoryCombo@@ABV1@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006DBA30, __fastcall (destination ecx, source edx); unreferenced in retail (no call, no data).
// Identity: it stands with the vector functions of CHeroExperienceDef::AttackHistoryCombos (__uninitialized_copy 0x006DBCE0, _M_insert_overflow 0x006DCA50); it
//   copies the vector AttackCombo at +0 by 0x004F9408 and the float Multiplier at +0xC, as the compiler's own copy constructor of CAttackHistoryCombo does.
// Name: the STLport 4.6 form of this body on its real element type (no PDB name set lists this instance; FableWin.pdb has the counterpart
//   std::_Construct<CAttackHistoryCombo, const CAttackHistoryCombo&> of its own library).
// Callee: vector<pair<EAttackHistoryType, EDamageAttribute> >::vector(const vector&) 0x004F9408.
#define FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL
#define FABLE_RETAIL_CATTACKHISTORYCOMBO
#include "stlport/fable_containers.h"
#include "engine/CAttackHistoryCombo.h"
template <> std::vector<std::pair<EAttackHistoryType, EDamageAttribute> >::vector(const std::vector<std::pair<EAttackHistoryType, EDamageAttribute> >&);   // 0x004F9408
template void __fastcall std::_Construct(CAttackHistoryCombo*, const CAttackHistoryCombo&);
