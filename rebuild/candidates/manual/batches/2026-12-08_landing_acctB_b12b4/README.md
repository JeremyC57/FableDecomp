# B12B run-2 landing 2, 2026-12-08 (Account B): 0x00409730

0x00409730 CUserProfileManager::VerifySignature: RELOCATION_MATCH + `00409730_TEST PASS` (strict headers, `/GS`), 3 grades. Source and
statement order from FableWin 0x018847A0 and FableWin.pdb local names; existing opt-ins only (CCRC_ORIGINAL_TYPED_LOOP_PASS27, CRC32TAB_PASS29,
STLP_VECTOR_N_OUTOFLINE, CAFILE_DTOR_DECL_ONLY); `#pragma intrinsic(memcmp)`.

**Inferred (EXTRA_RULES "Inferred statements", owner 2026-11-12):** `const bool GUseSaveGameSignatures = true;` with FableWin's
`if (!GUseSaveGameSignatures) return true; else {...}`. The statement and the name are FableWin's (0x01884838; FableWin.pdb + Ego_d
`?GUseSaveGameSignatures@@3_NA`); only its release constness is inferred (Ego_r has no such symbol, retail never reads it): the
"test whose arm was compiled out" form the rule names. The bytes require it: without it the best form is 1152 v 1078. B12B's question as
asked is in RULING_QUESTION_00409730.md; the coordinator applied the 2026-11-12 rule.

**Pick-any (booked in the row):** `??0?$CArray@D@@QAE@I@Z` (19 B CArray<char>(n) wrapper) is NEQ against its HEAD binding 0x00410F30, landed as
vector<signed char>(n) (77 B); not leaf-referenced. The binding itself looks wrong: queued for A.
**RELOC_NAME:** `??1CAFile@@UAE@XZ` -> 0x0099A300, an ICF fold labelled ~CBaseClassNonCopyable (CAFile.h's DTOR_DECL_ONLY note; landed rows
0x004FBDE0 / 0x006F92A0 bind the same); a fold_list.tsv line would clear it (A).
