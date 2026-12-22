// public: struct std::pair<enum EGameAction, class CCountedPointer<class CInputTypeBase const>> const * __thiscall CVectorMap<enum EGameAction, class CCountedPointer<class CInputTypeBase const>, class C
// Leaf: ?LowerBound@?$CVectorMap@W4EGameAction@@V?$CCountedPointer@$$CBVCInputTypeBase@@@@V?$CKeyPairCompareLess@W4EGameAction@@V?$CCountedPointer@$$CBVCInputTypeBase@@@@@@@@QBEPBU?$pair@W4EGameAction@@V?$CCountedPointer@$$CBVCInputTypeBase@@@@@std@@ABW4EGameAction@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00447C80; MATCH, and the COMDAT is identical (bytes, relocation names) to the caller's copy.
// Identity (LF23, LF23_ALIAS_1; best evidence, one source): the retail caller 0x00446D10 (CGamePlayerInterface::IsControlInputSharedBetweenGameActions) binds this address under
//   exactly this spelling (census) and emits a pick-any copy of it that is byte-identical to this function; no PDB name
//   set lists this instance (descriptive_names basis one-source:caller-binding).
//   Was the stand-in spelling ?LowerBound@?$CVectorMap@JV?$CIntelligentPointer@VCThing@@@@V?$CKeyPairCompareLess@JV?$CIntelligentPointer@VCT....
// Model: the caller 0x00446D10's own declarations (its directives, forward declarations and type definitions, no function bodies) and one
//   explicit instantiation of the member (FZ2 template-instance generator, tinst3; generated at 1f209eb7c7).
// Link: other callers resolve through the alias table (owner decision 2026-12-21, rows with a third caller spelling):
//   0x00445BD0 binds this address as ?LowerBound@CControlsMap@@QBEPBUCControlsEntry@@ABW4EGameAction@@@Z
//   0x00445C30 binds this address as ?LowerBound@CControlsMap@@QAEPAUSControlEntry@@PBJ@Z
//   0x00445CB0 binds this address as ?LowerBound@CControlMap@@QBEPBUSControlEntry@@ABW4EGameAction@@@Z
//   0x00446B40 binds this address as ?LowerBound@CControlsMap@@QBEPBUSControlEntry@@ABW4EGameAction@@@Z
//   0x00446B90 binds this address as ?LowerBound@CControlsMap@@QBEPBUSControlEntry@@ABW4EGameAction@@@Z
#define FABLE_RETAIL_SHARED_CONTROLS_PASS29
#define FABLE_RETAIL_COMBAT_INPUT_PASS26
#define FABLE_RETAIL_CVECTORMAP_UPPERBOUND
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL
#define FABLE_RETAIL_PASS22_SCOREBOARD_ORIGINAL_OVERFLOW_SCOPE
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_CVECTORMAP_INLINE_CONST_LOWERBOUND
#define FABLE_RETAIL_CVECTORMAP_UPPERBOUND_BODY
#include "engine/EGameAction.h"
#include "engine/CInputTypeBase.h"
#include "engine/CCountedPointer.h"
#include "engine/CVectorMap.h"
#include "engine/CGamePlayerInterface.h"

template std::pair<EGameAction, CCountedPointer<CInputTypeBase const> > const * CVectorMap<EGameAction, CCountedPointer<CInputTypeBase const>, CKeyPairCompareLess<EGameAction, CCountedPointer<CInputTypeBase const> > >::LowerBound(EGameAction const &) const;
