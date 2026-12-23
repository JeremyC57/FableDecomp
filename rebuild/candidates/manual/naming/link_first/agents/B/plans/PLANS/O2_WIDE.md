# O2_WIDE, five callers of the wide string group (SR28, 2026-12-23)

## O2_WIDE: five callers of the wide string group

READY TO BUILD (2026-12-23) after the wide string kit WIDESTR (homes 0099af00 0099af10 0099bff0 0099c550) has landed. 5 rows. engine/CSoundManagerLH.h is in the claim of account C (C_CTABLES) and engine/CUserProfileManager.h in our claim for K3_1: settle these two before the build. New test text for 00406f70 only (<plans>/src2t/00406f70_test.cpp: three declarations take the right names, every check unchanged); the other four landed tests are used as they are. 0099af10 closes together with B_SOUNDBANK_1 (00a0b6e0).

Checks: 5 rows RELOCATION_MATCH; 5 tests PASS; uc 0 STOP 0 LOOK, 0 newly split, selpick 0 STOP 0 LOOK, no row writes a class table, lmpre OK with one new model (0099cc80: _String_base, also in stlport/fable_string.h). ExtractMetaData becomes void: 00a3e800 leaves al unset and its caller at 0x00418D58 does not read it; with bool the row differs (45 against 39 bytes). Names of OPEN.tsv with one name after WIDESTR and this kit: 0099af00 0099bff0 0099c550; the second name of 00406e30 (@CreateSaveGame@24) goes as well.

Headers: four files, patch <plans>/hdr_O2_WIDE.patch, to be landed first: engine/CUserProfileManager.h (FABLE_RETAIL_CUSERPROFILEMANAGER_AUTOSAVEPATHNAME), engine/CSoundManagerLH.h (FABLE_RETAIL_CSOUNDMANAGERLH_WIDE_NAMES), engine/LHA_CMusicSystem.h (FABLE_RETAIL_LHA_CMUSICPLAYOPTIONS), engine/CASoundManager.h (return type of ExtractMetaData in the existing branch FABLE_RETAIL_SOUND_METADATA_WRITE_PASS33). fable_string.h is not touched. Lines for the builder: <plans>/O2_WIDE_lines.tsv

Rows (5):

- 009a64b0 `<plans>/src2/009a64b0.cpp`: ?; test PASS; self stays ?InitWindow@CSystemManager@@AAE_NJJ@Z; respelt calls 0099af00
- 00a3e4b0 `<plans>/src2/00a3e4b0.cpp`: ?; test PASS; self ?PlayMusic@CSoundManagerLH@@UAEXABVCWideString@@KKMMJ@Z; respelt calls 0099af10
- 00a3e800 `<plans>/src2/00a3e800.cpp`: ?; test PASS; self ?ExtractMetaData@CSoundManagerLH@@UAEXABVCWideString@@PAVCBinaryFileDataWriter@@@Z; respelt calls 0099af10
- 00406f70 `<plans>/src2/00406f70.cpp`: ?; test PASS (new text); self ?GetAutoSavePathName@CUserProfileManager@@QBE?AVCWideString@@XZ; respelt calls 00406e30 0099bff0
- 0099cc80 `<plans>/src2/0099cc80.cpp`: ?; test PASS; self ?push_back@?$basic_string@GV?$char_traits@G@std@@V?$allocator@G@2@@std@@QAEXG@Z; respelt calls 0099c550
