// std::vector<CBlurredAttitudesDef>::resize(unsigned int n) -- STLport one-argument resize: build a default CBlurredAttitudesDef temporary,
//   call resize(n, value) (0x0067CDD0), destroy the temporary
// Leaf: ?resize@?$vector@VCBlurredAttitudesDef@@V?$allocator@VCBlurredAttitudesDef@@@std@@@std@@QAEXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0067D610, length 151 bytes (padded to 160), `ret 4`.
// Name (agent DEF13, 2026-12-06; PRIORITY def14 blur unit): Ego_r.pdb ?resize@?$vector@VCBlurredAttitudesDef@@V?$allocator@VCBlurredAttitudesDef@@@std@@@std@@QAEXI@Z
//   (one PDB set: proven; the class's std::vector member, its caller TransferVectorOfSubComponents 0x0067D6B0 sizes the element vector
//   through it). Was the made-up ?resize@CBlurredAttitudesDefVector@@QAEXI@Z over a row-local `CBlurredAttitudesDefVector` stand-in, whose
//   call bound a second made-up name, ?resize@CBlurredAttitudesDefVector@@QAEXIABVCBlurredAttitudesDef@@@Z, at 0x0067CDD0 (this row was its
//   only witness: TABLE_CHANGES delete; 0x0067CDD0's own row leaf is the STLport spelling this TU defines).
// Model: Option S thin row of the ported owner 0x0067C520 (same unit): its explicit instantiation `template void
//   std::vector<CBlurredAttitudesDef>::resize(unsigned int);` emits this COMDAT in retail's 151-byte form (byte compare 0 diffs), with the
//   two-argument resize defined beside it (0x0067CDD0's 100 bytes).
#include "../src/compiled/00/67/CBlurredAttitudesDef_scalardeletingdestructor_0067c520.cpp"

#pragma optimize("s", on)
#pragma inline_depth(0)
template std::vector<EOpinionAttitudeType, std::allocator<EOpinionAttitudeType> >::~vector();
#pragma inline_depth()
#pragma optimize("", on)
