// CTCHeroOnlineScoreboard::GetDecryptedDocument(std::vector<std::string>& r_decrypted_lines, const CCharString& key) -- reads the HTTP reply document, decrypts it with the key and splits it into CRLF-separated lines; -1 when there is no document
// Flags: /Gr
// Leaf: ?GetDecryptedDocument@CTCHeroOnlineScoreboard@@AAEHAAV?$vector@V?$basic_string@DV?$char_traits@D@std@@V?$allocator@D@2@@std@@V?$allocator@V?$basic_string@DV?$char_traits@D@std@@V?$allocator@D@2@@std@@@2@@std@@ABVCCharString@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00560BB0, 321 bytes, __fastcall `ret 8`. Grade: RELOCATION_MATCH. NEW row.
// Identity: Ego_r.pdb / FableWin.pdb ?GetDecryptedDocument@CTCHeroOnlineScoreboard@@AAEHAAV?$vector@..@std@@ABVCCharString@@@Z (private).
//   Ego_d.pdb locals this, r_decrypted_lines, key, docsize, { encrypted_doc, decrypted_doc, doc_str, decrypted_size, count }.
// Callees: LHHttp2::GetDocumentSize 0x0083EA70 / GetDocument 0x0083EAA0, vector<char>(n, val) 0x00567560, vector<char>::resize 0x004122D0,
//   CryptoMatic 0x0055E2C0, basic_string::_M_range_initialize<char*> 0x00567D00, Explode 0x00560920, malloc / memmove / free.
// Same-TU bodies: Explode is load-bearing (declaration-only: DIFFER(336v321); retail keeps both buffer starts and the separator start in
//   registers across the calls, which VC7.1 does only when it sees the callee keep no local's address). EncipherMorsel, DecipherMorsel and
//   CryptoMatic are byte-neutral here; their bodies are the retail TU-mates, present so the behaviour test links the real object (an
//   anonymous-namespace declaration cannot be stood in from another TU: its ?A0x hash follows the compile path).
// TU: the scoreboard crypto TU (Ego_d.pdb line-table file id 2880; retail order EncipherMorsel 0x0055E040, DecipherMorsel 0x0055E180,
//   CryptoMatic 0x0055E2C0, Explode 0x00560920, GetDecryptedDocument 0x00560BB0). All five rows share this define block and /Gr: the
//   retail TU is a __fastcall-default one (the anonymous-namespace helpers and the STLport instances it calls -- search 0x00567120,
//   __uninitialized_copy 0x00568E70 -- are __fastcall without a spelling; Explode grades DIFFER(472v653) without /Gr).
// Text: the landed 0x00563480 file's same-TU text with Ego_d.pdb's names; the morsels' declarations split over two lines as Ego_d's
//   line table has them (lines 83 / 84, 95 / 96). See the batch README.
// B_SCOREBOARD_1 (2026-12-22): Ego_r.pdb and FableWin.pdb have this function in the object of LogOnToRegistrationServer (0x00560D00), whose landed text holds the same body; the row is that file. Bytes unchanged.
#include "../src/compiled/00/56/CTCHeroOnlineScoreboard_LogOnToRegistrationServer_00560d00.cpp"
