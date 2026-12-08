# 00409730 CUserProfileManager::VerifySignature -- RELOCATION_MATCH, BLOCKED for a ruling (B12B run 2; see BLOCKED.md)

## What made it match
Symptom: the in-loop pad-mismatch `return false` got ~CDiskFileWin32 expanded inline with its own epilogue (and/or the shared
false block sat mid-function), where retail has ONE false block after the loop (0x00409B34) calling ~CDiskFileWin32 0x00401630.
Source form: FableWin 0x018847A0 has `if (!GUseSaveGameSignatures) return true; else { ... }` right after the length check
(`movzx eax, byte ptr [?GUseSaveGameSignatures@@3_NA]`, the dead `jmp 0x01884BF3` after the return marks the else). The global is
writable only in the debug builds (FableWin.pdb ?GUseSaveGameSignatures@@3_NA, Ego_d PUB32); Ego_r.pdb has no such symbol and
retail never reads it, so the release build saw a constant. Spelled as `const bool GUseSaveGameSignatures = true;` + the FableWin
statement, VC7.1 folds the test but the flow graph keeps the extra block, which moves the budget inliner's site order: the loop
exit now calls the dtor and cross-jumps into the shared false block. Rest of the source = FableWin's statements, nested scopes and
PDB locals (path_name, file, header, binary_profile, binary_savegame, file_is, version, file_size, min_extra_size, save_data,
saved_crc, actual_crc, correct_size, padding_char, remaining_bytes, buffer_size, read_size, data, c_char).
Grade: RELOCATION_MATCH (/GS), 3 grades (v4, v5, v6 = final, + CAFILE_DTOR_DECL_ONLY). vland strict self-check: RELOCATION_MATCH PASS,
one WARN RELOC_NAME ??1CAFile -> 0x0099A300 (ICF fold; explained in BLOCKED.md).
Test: 00409730_test.cpp, vt.py PASS (checked it can fail).

## For the coordinator
- DECIDE: `const bool GUseSaveGameSignatures = true;` is defined in the row source (name proven: FableWin + Ego_d; constness in
  release inferred from Ego_r's missing symbol and retail's missing load). The statement itself is FableWin's code. If this counts
  as an Inferred device, the row is not landable as is; without it the best is the FableWin-shaped v1 (1152 B) / h0 (1154 B).
- Headers: no overlay. Opt-ins used: CCRC_ORIGINAL_TYPED_LOOP_PASS27 + CRC32TAB_PASS29 (Calc body visible; retail still calls
  0x004014A0, copy EQ), STLP_VECTOR_N_OUTOFLINE (retail calls vector<char>(n) 0x00411910; the header body's copy was NEQ and
  leaf-referenced).
- Pick-any (pickany_vs_retail.py): remaining NEQ, both NOT leaf-referenced: ??1CAFile 0x0099A300 (the known 5-byte header-implicit
  copy, see CDiskFileWin32.h) and ??0?$CArray@D@@QAE@I@Z bound to 0x00410F30 -- but the landed 0x00410F30 is vector<signed char>(n)
  (77 B), so that reloc_bindings line looks like a folded-body binding, not a CArray<char> ctor (19 B here). pk.py (b24c) is
  hard-coded to another row's symbols; not applicable.
- No NAME_FIXES.

