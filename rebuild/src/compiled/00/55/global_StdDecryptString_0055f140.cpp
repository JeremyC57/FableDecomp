// StdDecryptString(const std::string& text, const std::string& key) -- (anonymous namespace) decrypt a narrow STL string: fill a zeroed char vector of size(), run DecryptBuffer (CryptoMatic mode 1) from the text into it with the key, and return the first `length` decrypted bytes as a new string
// Flags: /Gr
// Leaf: ?StdDecryptString@?A0xd48d9dc6@@YI?AV?$basic_string@DV?$char_traits@D@std@@V?$allocator@D@2@@std@@ABV23@0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0055F140, 170 bytes, `ret 4` (/Gr __fastcall: the hidden std::string result in
//   ecx, &text in edx, &key on the stack). Byte twin of StdEncryptString 0x0055F090 (no +32, mode 1).
// Identity (respelled 2026-10-28, chunk 532): Ego_r.pdb orders every crypto pair Encrypt before Decrypt (EncryptBuffer
//   0x5D76E0 / DecryptBuffer 0x5D7700, StdEncryptString 0x5D8790 / StdDecryptString 0x5D8840, EncryptString 0x5D88F0 /
//   DecryptString 0x5D8A00) and retail keeps the same order (0x0055E4F0 / 0x0055E510, 0x0055F090 / 0x0055F140, 0x0055F1F0 /
//   0x0055F2D0); 0x0055F090 also sizes its output size()+32 (the cipher grows the text). The two rows had been landed swapped.
// Callers: 0x0055F35D (the CCharString DecryptString front end 0x0055F2D0; not in the manifest), 0x00561204
//   (CTCHeroOnlineScoreboard::ProcessLogin 0x00560D00).
// Callees: std::vector<char>(n, const char&, const allocator&) 0x00567560, CryptoMatic 0x0055E2C0 (DecryptBuffer
//   0x0055E510 inlined), basic_string::_M_range_initialize<char*>(f, l, const forward_iterator_tag&) 0x00567D00 (twice),
//   free 0x00BFEA14.
// Label correction: catalogued as "CryptoEncrypt_ToStruct"; Ego_r.pdb
//   `?StdDecryptString@?A0xf010c0d0@@YI?AV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@ABV23@0@Z`.
// Instance: STLport 4.6's range constructor and `_M_range_initialize` are member templates and `char_traits` is a class:
//   both strings are built from `char*` ranges (`&buffer[0]`, then the copy constructor's `__s._M_start`), so both calls
//   are the `<char*>` instance 0x00567D00 (`??$_M_range_initialize@PAD@...`); `<const char*>` is 0x005672D0.
// Layout: STLport 4.x 12-byte string / vector { _M_start, _M_finish, _STLP_alloc_proxy _M_end_of_storage }.
// Same-TU stand-ins (as retail's whole-program view): the vector fill constructor (RELOCATION_MATCH against
//   0x00567560), `_M_range_initialize` (the landed 0x00567D00 body) and `_M_throw_length_error` (landed 0x00565A30);
//   they let the local string reuse the vector's frame slot and keep both start pointers in registers.
// Shape: as StdEncryptString: `vector<char> buffer(size, 0)`, a named local string, `return result;`.
// B_SCOREBOARD_1 (2026-12-22): Ego_r.pdb and FableWin.pdb have this function in the object of LogOnToRegistrationServer (0x00560D00), whose landed text holds the same body; the row is that file. Bytes unchanged.
#include "../src/compiled/00/56/CTCHeroOnlineScoreboard_LogOnToRegistrationServer_00560d00.cpp"
