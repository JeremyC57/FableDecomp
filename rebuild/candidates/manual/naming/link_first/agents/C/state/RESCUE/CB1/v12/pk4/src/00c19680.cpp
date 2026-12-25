// PKCEventTriggers::GetScope(LHA::CBank* bank) -- the named set a lookup runs in: the bank's own set (at its +0xc) when the key carries a bank, else the map owner's default set (owner +0x3c)
// Leaf: ?GetScope@PKCEventTriggers@@QAEPAUCItemDispatcher@@PAVCBank@LHA@@@Z
// Flags: /O2 /Oy /W3 /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C19680, 20 bytes (`mov eax,[ecx+4] ; mov ecx,[esp+4] ; add eax,3Ch ;
//   test ecx,ecx ; je ; lea eax,[ecx+0Ch] ; ret 4`), thiscall.
// Identity (sweep1, 2026-10-25; FINDINGS chunk 433 "0xC19680 _Cons_val = object map GetScope"): its four callers are
//   the libpk object map's lookups -- PKCEventTriggers::Find 0x00C196A0 (call 0x00C196BE; agent433: "GetScope @ 0x00C19680
//   (same TU: key ? key + 0xc : m_4 + 0x3c)") and its siblings at 0x00C19CE8 / 0x00C19D58 / 0x00C19DC8 -- which then
//   search the returned set by name or through CNamedSet::FindById 0x00C10140 / FindByHash 0x00C10120. Descriptive
//   names (no PDB covers libpk); the class is that of the event triggers, libpk/PKCEventTriggers.h.
// Label correction: the landed row was ConsThis::Cons over a padding struct (catalog "std::_Cons_val<allocator<pair<
//   EClothingSuitPart const,long> >, ...>", a propagated game label).
// TU (strong-copy rows, 2026-12-22): Option S, one compiland with 0x00C196A0, whose file holds the body; this row adds no code. Likely one source file, not proven (libpk has no
//   PDB): the two are adjacent, and Find only matches when the compiler has seen this body.
// Naming (kit C_PKTABLES_4, 2026-12-25): the self was ?GetScope@CObjectMap@@QAEPAVCNamedSet@@PAVCBank@LHA@@@Z.
#include "../src/compiled/00/c1/CObjectMap00c196a0_Find_00c196a0.cpp"
