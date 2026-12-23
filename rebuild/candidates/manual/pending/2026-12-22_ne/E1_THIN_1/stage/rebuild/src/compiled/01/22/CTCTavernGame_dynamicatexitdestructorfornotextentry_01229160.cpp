// CTCTavernGame::GetText'::`2'::`dynamic atexit destructor for 'no_text_entry''() -- destroy the function-local static CWideString no_text_entry at exit
// Leaf: _$E2
// Unit: Option S thin row (owner ruling 2026-11-24) of 0x005E9E70, whose file defines the variable and holds this function; it has no code of its own.
// Retail: Fable.exe (TLC, VC7.1) @ 0x01229160, 10 bytes: `mov ecx, offset 0x013B8C48 ; jmp 0x0099B510` (~CWideString on the static).
// Identity (two sources): (1) the only reference to 0x01229160 is the `push offset 0x01229160 ; call atexit 0x004012BC` at 0x005E9EA1 inside
//   CTCTavernGame::GetText 0x005E9E70, right after the guarded construction of the static at 0x013B8C48 (guard 0x013B8C4C bit 0, L"Missing text entry");
//   (2) both PDB name sets list `CTCTavernGame::GetText'::`2'::`dynamic atexit destructor for 'no_text_entry'' (donor 0400F3A0 / 0101BF40),
//   scope 2 = the static at function scope (?no_text_entry@?1??GetText@CTCTavernGame@@QAE?AVCWideString@@K@Z@4V3@A). VC7.1 emits the stub as the
//   TU-local `_$E2` in .text$yd, past the code, where retail's sits (precedent: landed 0x01229170).
//   The landed owner spells the static `missing`; both PDB name sets spell it `no_text_entry`, so this TU uses the PDB
//   name (NAME_FIXES.tsv: 0x013B8C48); the owner's bytes do not change.
// Callees: ??1CWideString@@QAE@XZ 0x0099B510.
// ---- owner TU (from the landed row, minus its Leaf/Flags lines) ----
// CTCTavernGame::GetText(unsigned long textId) -- the game text `textId` from the main component's text bank, or "Missing text entry"
// Naming wave 18: the global stand-in g_pMainGameComponent (0x013B86A0) is the protected static CMainGameComponent::PMainGameComponent, read through the
//   inline static accessor Get() as retail code outside the class does (name-only: the bytes are unchanged).
// Retail: Fable.exe (TLC, VC7.1) @ 0x005E9E70, 181 bytes, thiscall, `ret 8` (CWideString by hidden pointer; `this` unused).
// Identity (proven): Ego_r.pdb ?GetText@CTCTavernGame@@QAE?AVCWideString@@K@Z (each minigame class has its own copy); the tavern-game text getters call it: CTCTavernGame::GetWinPhrase 0x005EA100, GetBet 0x005EA1A0, GetPlayersMoney 0x005EA250, GetTotalWinnings 0x005EA310, FrameUpdate 0x005EB9E0, and the landed ShoveHaPenny overrides (0x007CFF40 names it CTCTavernGame::GetText(unsigned long)).
//   The manifest's "CTCBetting::GetText" is propagated across byte-identical bodies.
// Callees: CWideString(const wchar_t*) 0x0099B6B0 and atexit 0x004012BC (the function-local static at 0x013B8C48, guard bit
//   0x013B8C4C), NGameText::CDataBank::GetPTextEntry(unsigned long, bool) const 0x009C9070 (CIVCountedPointer by hidden pointer),
//   NGameText::CTextEntry::GetText() const 0x009C7A40, CWideString(const CWideString&) 0x0099B720, ~CWideString 0x0099B510.
// Shape (family M162, representative 0x005E9E70): `static CWideString missing(L"Missing text entry"); CIVCountedPointer<const
//   CTextEntry> entry = bank->GetPTextEntry(textId, true); return entry.Object ? entry.Object->GetText() : missing;` -- the
//   conditional's temporary carries a construction flag (bl) and lives in the dead textId slot; the entry's release is the
//   landed CTCInventoryBase::GetInventoryText 0x005BD273 ReleaseTemporary. Speed TU.
#include "../src/compiled/00/5e/CTCTavernGame_GetText_005e9e70.cpp"
