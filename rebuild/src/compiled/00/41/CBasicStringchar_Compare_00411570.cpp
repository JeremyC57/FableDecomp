// CBasicString<char>::Compare(const char* a, const char* b) -- signed byte-wise comparison: 0 when both strings end together, -1 / 1 at the first difference
// Leaf: ?Compare@?$CBasicString@D@@KIJPBD0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00411570, 41 bytes (__fastcall: a in ecx, b in edx).
// Name (agentNF22, Codex pass 21 queue): Ego_r.pdb + FableWin.pdb (+ _fablewin_api) ?Compare@?$CBasicString@D@@KIJPBD0@Z, the protected static
//   __fastcall the shared fable_string.h declares in CBasicString<T> (retail branch, FABLE_RETAIL_CCHARSTRING); defined here as the <char>
//   specialisation of the member. Was the free stand-in `long __fastcall strcmp_signed(const char*, const char*)`.
// Header port (HP1, 2026-11-29; R3 debt, T3 c31 0x00411570): the body is the shared in-class template body of fable_string.h
//   (opt-in FABLE_RETAIL_CBASICSTRING_COMPARE_BODY, the text this row had; the Codex pass 31 row 0x00D21B40 emits it pick-any from there, EQ
//   to this address). A template member, so this object emits it by explicit instantiation (GOTCHAS nf80 / nf135: 0x00429950), a pick-any
//   COMDAT like every includer's, not a strong explicit specialisation.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CBASICSTRING_COMPARE_BODY
#include "fable_string.h"

template long __fastcall CBasicString<char>::Compare(const char*, const char*);
