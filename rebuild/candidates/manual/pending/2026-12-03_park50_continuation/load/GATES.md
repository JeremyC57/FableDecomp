# UNITS/load -- gates (P50STREAM, 2026-12-03, HEAD after pooled 0de86cdfe0; tables 02:46:27Z; no LANDING_IN_PROGRESS during the runs)

Row 0x00C27C10 CPKVoiceParams::Load. Depends on UNITS/pooled (landed: FABLE_RETAIL_CPKVOICEPARAMS_FIELDS_P50). Header: libpk/CPKVoiceParams.h
+22 -0 (HEADERS/CPKVoiceParams.h.diff, a/ b/; FABLE_RETAIL_CPKVOICEPARAMS_LOAD_P50). head/payload.json = recheck.py payload at HEAD.

| gate | HEAD | unit |
|---|---|---|
| vland non-strict | RM PASS | RELOCATION_MATCH PASS (real test, links the row object; WARN RELOC_NAME x8 pre-existing) |
| vland strict | HEADER_POLICY (SHARED_HEADER_AVAILABLE CPKVoiceParams) | RELOC_IDENTITY through the 8 pre-existing setter RELOC_NAMEs only (RT-2) |
| leafcmp | - | 296/296 raw EQUAL, relocations SAME (12, same symbols), .drectve EQUAL |
| pk_all --leaf | - | no copies, no NEQ |
| purity | - | genuine (row + test), no pragmas |
| name_gate | 21 FAIL | 18 FAIL, every one pre-existing (DEBT.tsv); removed: SHARED_HEADER_AVAILABLE x2, LOCAL_CLASS Input |
| definer link (EXPECT.txt first) | A 4 dups (pre-existing) | B adds 0; control C adds exactly 1: ?Load@CPKVoiceParams@@QAEXABVCEventPlayOptions@LHA@@@Z |
| laymove (evidence/laymove.tsv) | - | Input -> LHA::CEventPlayOptions / CResourceOptions every field SAME_OFFSET (probe compile); destination fields as pooled |
| includer closure + objeq | - | LOAD_P50 used by no landed row (census 0); 40 includer rows OBJ EQUAL with and without the overlay |
| T3_PULL | - | none |
| tracker (EXPECTED_MOVES first) | - | 0 moves; 00c27c10 split_unknown 3 -> 3 spellings; 0 new or wider splits |
