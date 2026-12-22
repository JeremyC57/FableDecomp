// _global::CryptoMatic(const char* data, char* enc, int dlen, const char* key, char mode) -- encrypts (mode 0: length word + XTEA blocks) or decrypts (mode 1) a buffer with a key schedule derived from the key text; returns the output size (mode 0) or the stored length
// Flags: /Gr
// Leaf: ?CryptoMatic@?A0x0941c72e@@YIHPBDPADH0D@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0055E2C0, 549 bytes, __fastcall (ecx = data, edx = enc, stack dlen / key / mode), `ret 0Ch`.
//   Grade: RELOCATION_MATCH. NEW row (in rebuild/manifest/functions.tsv, not yet in the catalogue).
// Identity: Ego_r.pdb / FableWin.pdb ?CryptoMatic@?A0xf010c0d0@@YIHPBDPADH0D@Z (anonymous namespace). Ego_d.pdb locals data, enc, dlen,
//   key, mode, t, retsize, cryptuse, keylength, keycopy, oldenc, { c }, { mod }, { indata }.
// Callees: operator new[] 0x00BFEB22, operator delete[] 0x00BFEB1C, EncipherMorsel 0x0055E040, DecipherMorsel 0x0055E180 (same-TU
//   bodies below: declaration-only they make the row DIFFER(584v549)).
// TU: the scoreboard crypto TU (Ego_d.pdb line-table file id 2880; retail order EncipherMorsel 0x0055E040, DecipherMorsel 0x0055E180,
//   CryptoMatic 0x0055E2C0, Explode 0x00560920, GetDecryptedDocument 0x00560BB0). All five rows share this define block and /Gr: the
//   retail TU is a __fastcall-default one (the anonymous-namespace helpers and the STLport instances it calls -- search 0x00567120,
//   __uninitialized_copy 0x00568E70 -- are __fastcall without a spelling; Explode grades DIFFER(472v653) without /Gr).
// Text: the landed 0x00563480 file's same-TU text with Ego_d.pdb's names; the morsels' declarations split over two lines as Ego_d's
//   line table has them (lines 83 / 84, 95 / 96). See the batch README.
// B_SCOREBOARD_1 (2026-12-22): Ego_r.pdb and FableWin.pdb have this function in the object of LogOnToRegistrationServer (0x00560D00), whose landed text holds the same body; the row is that file. Bytes unchanged.
#include "../src/compiled/00/56/CTCHeroOnlineScoreboard_LogOnToRegistrationServer_00560d00.cpp"
