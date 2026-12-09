# Read-only regrade of B's landed rows 0x00C5B7C0 (CSalSwBaseVoice::Update) and 0x00C724F0 (CSalOpenALVoice::GetBufferID), agent NFB19, 2026-12-09
Root: a symlink sandbox of the main checkout at HEAD 998c92eac3 (tools/sbx.py, SBX_SRC; nothing written into main). Payload: recheck.py there.
Graded with vland --recheck-landed in four ways: non-strict and strict, each with no overlay and with the stage overlay (stage/HEADERS = the R-NFB4-1 CSalVoice.h
slot-order opt-in, inert unless a row defines FABLE_RETAIL_CSALVOICE_RETAIL_SLOT_ORDER).
Result in all four: 0x00C5B7C0 RELOCATION_MATCH PASS, and 0x00C724F0 MATCH PASS.
- 0x00C5B7C0 keeps one warning, the GetDesc alias RELOC_NAME at 0x00C3C4A0, which B already accepted.
- The other three warnings listed in the wave README (ProcessSamples 0x00C5B480, SetNextPlayBuffer 0x00C5B300, ProcessSilence 0x00C5AF50) are
  gone at HEAD. No port; B's rows untouched.
