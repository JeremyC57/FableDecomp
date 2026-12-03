// CCodaEAX::SetEAX4Source(unsigned int property, void* pValue, unsigned int size, EAXSOURCE_tag* source) -- write an EAX 4 source
//   property through the source's CEAXBuffer and, when that succeeds, process the change list it reports (-4 when there is no source)
// Leaf: ?SetEAX4Source@CCodaEAX@@AAEHIPAXIPAUEAXSOURCE_tag@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C51F00, 76 bytes (+ int3 padding); thiscall `ret 10h`. Callees: CEAXBuffer::EAX4Source
//   0x00C68510 on the source's lpEAXBuffer, CCodaEAX::ProcessChanges 0x00C51A20. Callers: CSalBaseVoice::EAXSet 0x00C597E0 and
//   CCodaEAX::SetEAX4Buffer 0x00C51F50 (which also inlines a second copy of this body).
// Name (park50 P50EAX, 2026-12-03): GameCODA 2.10 SDK CODAApi.lib and CODAApiDbg.lib (CodaEAX.obj) define
//   ?SetEAX4Source@CCodaEAX@@AAEHIPAXIPAUEAXSOURCE_tag@@@Z and the SDK SetEAX4Buffer calls it; no PDB set names it (DESCRIPTIVE
//   one-source:gamecoda-sdk). Was the descriptive CEAXManager::SetVoiceProperty on a row-local model.
// TU: the SDK compiles SetEAX4Source and SetEAX4Buffer in one TU (CodaEAX.cpp), so /O2 inlines one call in SetEAX4Buffer and keeps
//   this out-of-line copy. engine/CCodaEAX.h carries the body as an inline (FABLE_RETAIL_CODA_EAX_SET_BUFFER_INLINES_PASS30), so
//   VC7.1 emits this function as a pick-any COMDAT in every object that does not inline a call; 0x00C51F50 emits the same copy.
#define FABLE_RETAIL_CCODAEAX_SOURCE_PROPERTY
#define FABLE_RETAIL_CODA_EAX_SET_BUFFER_INLINES_PASS30
#include "engine/CCodaEAX.h"

namespace {
// Fidelity: scaffolding, not retail: names the header's inline (private) SetEAX4Source in an explicit instantiation, where access is
// not checked (EXTRA_RULES 2026-11-20 explicit-instantiation scaffolding; precedents 0x00A1A170 CIsEqualReference, 0x0098E770
// CRemoveObjectFromPendingMapReference), so this object emits it out of line as a pick-any COMDAT (retail's 0x00C51F00), the same
// COMDAT the inlining includer 0x00C51F50 SetEAX4Buffer emits. Internal to this TU (?A0x namespace); nothing calls it.
template <class MemberType, MemberType Member>
class CSetEAX4SourceReference {
public:
    static MemberType Reference() { return Member; }
};
template class CSetEAX4SourceReference<int (CCodaEAX::*)(unsigned int, void*, unsigned int, EAXSOURCE_tag*),
                                       &CCodaEAX::SetEAX4Source>;
}
