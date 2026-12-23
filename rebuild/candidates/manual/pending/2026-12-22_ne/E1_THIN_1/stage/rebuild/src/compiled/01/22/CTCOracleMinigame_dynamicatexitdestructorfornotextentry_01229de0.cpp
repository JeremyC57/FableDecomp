// CTCOracleMinigame::GetTextWithNarrator'::`2'::`dynamic atexit destructor for 'no_text_entry''() -- destroy the function-local static CWideString no_text_entry at exit
// Leaf: _$E2
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end().
// Unit: Option S thin row (owner ruling 2026-11-24) of 0x007E5FF0, whose file defines the variable and holds this function; it has no code of its own.
// Retail: Fable.exe (TLC, VC7.1) @ 0x01229DE0, 10 bytes: `mov ecx, offset 0x013BAE8C ; jmp 0x0099B510` (~CWideString on the static).
// Identity (two sources): (1) the only reference to 0x01229DE0 is the `push offset 0x01229DE0 ; call atexit 0x004012BC` at 0x007E606C inside
//   CTCOracleMinigame::GetTextWithNarrator 0x007E5FF0, right after the guarded construction of the static at 0x013BAE8C (guard 0x013BAE90 bit 0, L"Missing text entry");
//   (2) both PDB name sets list `CTCOracleMinigame::GetTextWithNarrator'::`2'::`dynamic atexit destructor for 'no_text_entry'' (donor 0400FE20 / 0101CA50),
//   scope 2 = the static at function scope (?no_text_entry@?1??GetTextWithNarrator@CTCOracleMinigame@@QAE?AVCWideString@@K@Z@4V3@A). VC7.1 emits the stub as the
//   TU-local `_$E2` in .text$yd, past the code, where retail's sits (precedent: landed 0x01229170).
// Name fix (N3 S1_TBL1): the owner TU copy takes S1_SIG4's PlaySpeech spelling (as the landed 0x007E5FF0 text), so the object no longer
//   references the old ?PlaySpeech@CTCTalk@@QAEJKW4EDialogueLayer@@_N1@Z.
// Callees: ??1CWideString@@QAE@XZ 0x0099B510.
// ---- owner TU (from the landed row, minus its Leaf/Flags lines) ----
// CTCOracleMinigame::GetTextWithNarrator(unsigned long textId) -- have the speech marker's talk component speak the text entry, then return the entry's text from its dialogue-voice group (or a "Missing text entry" placeholder)
// Naming wave 18: the global stand-in g_pMainGameComponent (0x013B86A0) is the protected static CMainGameComponent::PMainGameComponent, read through the
//   inline static accessor Get() as retail code outside the class does (name-only: the bytes are unchanged).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007E5FF0, 255 bytes, `ret 8`.
// Callees: CVectorMap<ETCInterfaceType, CTCBase*>::LowerBound 0x0040F020 (inlined one-ternary lookup of CTCTalk 0xf),
//   CTCTalk::PlaySpeech 0x006E3B10, CWideString(const wchar_t*) 0x0099B6B0 (static no_text_entry 0x013BAE8C, guard
//   0x013BAE90 bit 0, "Missing text entry" 0x01255FE8, atexit 0x004012BC with the destructor thunk 0x01229DE0),
//   CCharString(const CCharString&) 0x0099EC30 / ~CCharString 0x0099EAE0 (inline CTCTalk::GetDialogueVoice copy of +0x38),
//   CDataBank::GetTextEntryFromGroup 0x009C9280 (CMainGameComponent::Get() 0x013B86A0 +0x14), CTextEntry::GetText 0x009C7A40,
//   CWideString(const CWideString&) 0x0099B720 / ~CWideString 0x0099B510.
// Layout: CTCOracleMinigame SpeechMarker +0xe4 (Ego_r.pdb +0xEC, as a plain CThing* here); CThing bitset +0x20, map +0x44.
//   and return sit in their own block so the flag takes the dead textId slot and the three temporaries share the one
//   frame slot.
// Layout (supersedes any local-model note above): engine/CTCOracleMinigame.h now has the retail STLport 4.6 offsets, so the data
//   members come from the shared header; the class below keeps only the declarations this body needs.
#include "../src/compiled/00/7e/CTCOracleMinigame_GetTextWithNarrator_007e5ff0.cpp"
