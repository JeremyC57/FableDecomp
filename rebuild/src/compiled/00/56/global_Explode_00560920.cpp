// _global::Explode(std::string& input, const std::string& token, std::vector<std::string>& ret) -- appends every piece of input before a token to ret; returns ret's size
// Flags: /Gr
// Leaf: ?Explode@?A0x1efd8ca8@@YIHAAV?$basic_string@DV?$char_traits@D@std@@V?$allocator@D@2@@std@@ABV23@AAV?$vector@V?$basic_string@DV?$char_traits@D@std@@V?$allocator@D@2@@std@@V?$allocator@V?$basic_string@DV?$char_traits@D@std@@V?$allocator@D@2@@std@@@2@@3@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00560920, 653 bytes, __fastcall (ecx = input, edx = token, [esp+4] = ret), `ret 4`. Grade: RELOCATION_MATCH.
// Identity: Ego_r.pdb / FableWin.pdb ?Explode@?A0xf010c0d0@@YIHAAV?$basic_string@D..@std@@ABV23@AAV?$vector@..@Z (anonymous namespace;
//   the PDBs spell Dinkumware's char_traits as a struct, retail STLport 4.6 as a class). Ego_d.pdb locals input, token, ret, startpos, findpos, { newstr }.
// Callees: search<const char*,const char*,_Eq_traits> 0x00567120, __uninitialized_copy<string> 0x00568E70, basic_string::_M_range_initialize<char*>
//   0x00567D00, _String_base::_M_throw_out_of_range 0x00565360 / _M_throw_length_error 0x00565A30, malloc / memmove / free / puts / abort.
//   push_back expands _M_insert_overflow in place.
// TU: the scoreboard crypto TU (Ego_d.pdb line-table file id 2880; retail order EncipherMorsel 0x0055E040, DecipherMorsel 0x0055E180,
//   CryptoMatic 0x0055E2C0, Explode 0x00560920, GetDecryptedDocument 0x00560BB0). All five rows share this define block and /Gr: the
//   retail TU is a __fastcall-default one (the anonymous-namespace helpers and the STLport instances it calls -- search 0x00567120,
//   __uninitialized_copy 0x00568E70 -- are __fastcall without a spelling; Explode grades DIFFER(472v653) without /Gr).
// Text: the landed 0x00563480 file's same-TU text with Ego_d.pdb's names; the morsels' declarations split over two lines as Ego_d's
//   line table has them (lines 83 / 84, 95 / 96). See the batch README.
// B_SCOREBOARD_1 (2026-12-22): Ego_r.pdb and FableWin.pdb have this function in the object of LogOnToRegistrationServer (0x00560D00), whose landed text holds the same body; the row is that file. Bytes unchanged.
#include "../src/compiled/00/56/CTCHeroOnlineScoreboard_LogOnToRegistrationServer_00560d00.cpp"
