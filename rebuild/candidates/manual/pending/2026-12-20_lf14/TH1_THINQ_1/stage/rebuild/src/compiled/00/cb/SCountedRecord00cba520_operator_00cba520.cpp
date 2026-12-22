// Leaf: ??4?$pair@_KV?$CCountedPointer@VCActiveEntityScriptBase@@@@@std@@QAEAAU01@ABU01@@Z
// std::pair<unsigned __int64, CCountedPointer<CActiveEntityScriptBase>> & std::pair<unsigned __int64, CCountedPointer<CActiveEntityScriptBase>>::operator=(std::pair<unsigned __int... -- copy the two words at +0/+4 and, when the count block (+0xc) differs, release the old one (destroy and delete at zero) and take the other's object (+8) and block (counted up)
//   Was the stand-in label: SCountedRecord_00cba520::operator=(const SCountedRecord_00cba520& other) -- copy the two words at +0/+4 and, when the count block (+0xc) differs, release the old one (...
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00CBA520, length 96 bytes.
// Callees: the block's destroy (+4, the object at +8 in ecx), operator delete @ 0x00BFE9BC. The chunk label "CItem::operator=" is propagated (the landed 0x00A7FAF0 is the 12-byte form); named by address.
// Other callers resolve through the alias table (owner decision 2026-12-21, rows with a third caller spelling; link-fix only): 0x00CBBA60 keeps `??4SScriptPair@@QAEAAU0@ABU0@@Z`.
//   The tracker keeps this row open until those callers are respelt to this name.
// TU: VC7.1 emits ??4?$pair@_KV?$CCountedPointer@VCActiveEntityScriptBase@@@@@std@@QAEAAU01@ABU01@@Z as a pick-any COMDAT in the landed row 0x00CBA7E0 (std_swap_00cba7e0.cpp), whose unit
//   compiles the function from an in-class or header-inline body; no row is edited for it. Included below with no code of
//   its own (the Option S thin home, EXTRA_RULES 2026-12-19 night; the 0x004FB310 precedent). Option S: one retail compiland.
#include "../src/compiled/00/cb/std_swap_00cba7e0.cpp"
