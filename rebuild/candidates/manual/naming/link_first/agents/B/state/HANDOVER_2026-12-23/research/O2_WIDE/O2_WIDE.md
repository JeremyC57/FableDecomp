# O2_WIDE, four callers of the wide string group (SR28, 2026-12-23)

## O2_WIDE: three callers of the wide string group

State 2026-12-23 (main): accepted with 3 rows, 00a3e4b0 00a3e800 0099cc80; C has released them, B holds the claim. 00406f70 is out (account C), its opt-in in engine/CUserProfileManager.h goes with it (hdr_00406f70_for_C.patch).
009a64b0 is out as well: C_STRINGS_1 gives its callee the PDB name. 0099af00 closes with C_STRINGS_1, 0099bff0 and the second name of 00406e30 with C's text of 00406f70.
00a3e800 returns bool and has no return on the path without a sound system (39 bytes, RELOCATION_MATCH; `return false` there gives 45). engine/CASoundManager.h stays as it is.

READY TO BUILD (2026-12-23) after the wide string kit WIDESTR (homes 0099af00 0099af10 0099bff0 0099c550) has landed. 3 rows. engine/CSoundManagerLH.h is in the claim of account C (C_CTABLES): settle this before the build. The three landed tests are used as they are. 0099af10 closes together with B_SOUNDBANK_1 (00a0b6e0).

Checks: 3 rows RELOCATION_MATCH; 3 tests PASS; uc 0 STOP 0 LOOK, 0 newly split, selpick 0 STOP 0 LOOK, no row writes a class table, lmpre OK with one new model (0099cc80: _String_base, also in stlport/fable_string.h). Names of OPEN.tsv with one name after WIDESTR and this kit: 0099c550.

Headers: two files, patch <plans>/hdr_O2_WIDE.patch, to be landed first: engine/CSoundManagerLH.h (FABLE_RETAIL_CSOUNDMANAGERLH_WIDE_NAMES), engine/LHA_CMusicSystem.h (FABLE_RETAIL_LHA_CMUSICPLAYOPTIONS). fable_string.h is not touched. Lines for the builder: <plans>/O2_WIDE_lines.tsv

Rows (3):

- 00a3e4b0 `<plans>/src2/00a3e4b0.cpp`: RELOCATION_MATCH; test PASS; self ?PlayMusic@CSoundManagerLH@@UAEXABVCWideString@@KKMMJ@Z; respelt calls 0099af10
- 00a3e800 `<plans>/src2/00a3e800.cpp`: RELOCATION_MATCH; test PASS; self ?ExtractMetaData@CSoundManagerLH@@UAE_NABVCWideString@@PAVCBinaryFileDataWriter@@@Z; respelt calls 0099af10
- 0099cc80 `<plans>/src2/0099cc80.cpp`: RELOCATION_MATCH; test PASS; self ?push_back@?$basic_string@GV?$char_traits@G@std@@V?$allocator@G@2@@std@@QAEXG@Z; respelt calls 0099c550
