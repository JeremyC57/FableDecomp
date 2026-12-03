# UNITS/pooled -- gates (P50STREAM, 2026-12-03, HEAD tables 02:23:43Z; no LANDING_IN_PROGRESS during any run)

Rows: 0x00C266E0 CPooledResource::CPooledResource, 0x00C26550 CPooledResource::~CPooledResource, 0x00C265B0 CPooledResource::Release.
Headers (add-only, HEADERS/*.diff, a/ b/ prefixes; 0 removed lines): libpk/CPKVoiceParams.h (+39, FABLE_RETAIL_CPKVOICEPARAMS_FIELDS_P50),
libpk/CPooledResource.h (+5, FABLE_RETAIL_CPOOLEDRESOURCE_ISACTIVE_P50), libpk/CHandleBasedMemoryPool_012b4098.h (+5,
FABLE_RETAIL_CHANDLEBASEDMEMORYPOOL_FREE_P50). Land order: headers, relabel.tsv (headerless) BEFORE land, rows+tests, TABLE_CHANGES.tsv,
DESCRIPTIVE.tsv (3 adds).

| gate | HEAD | unit |
|---|---|---|
| vland non-strict | (all RM PASS) | 00c266e0 / 00c26550 / 00c265b0 RELOCATION_MATCH PASS (evidence/grades/unit_ns.log) |
| vland strict | 00c266e0 LEAF_MISMATCH, 00c265b0 HEADER_POLICY, 00c26550 WARN STANDIN_LEAF (head_st.log) | all three RELOCATION_MATCH PASS, no WARN (unit_st.log) |
| landing-faithful shadow (unmodified recheck.py in a shadow root, unit rows+tests+TABLE_CHANGES, OLD catalog) | - | all RM PASS; 00c266e0 WARN STANDIN_LEAF from the old catalog name only (LFo_ns.log) |
| same shadow, relabel applied, ns / st | - | all RM PASS, no WARN (LFn_ns.log, LFn_st.log) |
| tests (R-WFM4-1) | - | real behaviour tests, each links the row object: PASS x3 |
| leafcmp HEAD v unit (evidence/leaf) | - | 00c266e0 90/90 raw EQUAL; 00c26550 7/7 raw EQUAL; 00c265b0 47/47 raw EQUAL; in-TU IsActive 11/11 raw EQUAL; relocation offsets/types SAME, only symbol names change; .drectve EQUAL |
| pk_all --leaf (evidence/pk) | - | no NEQ; IsActive copy EQ (00c265a0); inline ~CPKVoiceParams ctor COMDAT pick-any, not leaf-referenced |
| purity | - | genuine x3 (rows + tests); 0x00C265B0's 3 `auto_inline` pragmas as at HEAD, after the includes |
| name_gate (repo tables) | 9 / 3 / 7 FAIL | 2 / 1 / 2 (per-row, before the unit's own table changes) |
| name_gate (unit shadow: relabel + TABLE_CHANGES) | - | 00c266e0 FAIL 1 (00c203a0 stand-in, R-WM4EAX-1 queued); 00c26550 PASS; 00c265b0 FAIL 2 (self split v binder 0x00C267E0, pre-existing; `_012b4098` Free, owner-decided name RT-1) -- every one in DEBT.tsv |
| definer link (evidence/link; EXPECT.txt written first) | A: 1 dup (IsActive 265b0/265a0, pre-existing) | B adds 0; planted control C (second 00c26550 object) adds exactly 1: ??1CPooledResource@@QAE@XZ -- as written |
| laymove (evidence/laymove.tsv; probe compiles of both models) | - | every touched member SAME_OFFSET (CPooledResource +4/+8/+14/+18/+24/+74/+76, sizeof 0x78; CPKVoiceParams +1c..+4c; manager pool +0x360) |
| includer closure + objeq | - | new macros used by no landed row (census 0); every landed src row including CPKVoiceParams / CPooledResource / CHandleBasedMemoryPool_012b4098 / CSoundEventManager / CSoundEventSet / CSoundEventGroup / CSoundEventList (25 rows) compiled with and without the overlay: OBJ EQUAL x25 (evidence/includers_objeq.txt) |
| T3_PULL | - | none (T3_PULL.tsv) |
| tracker dry run (EXPECTED_MOVES.tsv written 02:40:39Z first) | - | H->U: 00c266e0 standin->agree_descriptive; 00c26550 split_unknown->agree_descriptive; 012b3fdc standin->agree_std; 00c26580 split 6->5 spellings; 00c265b0 split 2->2; 0 new or wider splits |

Tracker deviation from the written expectation: 0x00C26550's FROM state is split_unknown (the tracker reads the landed self ??1T from the
row's Leaf line; I expected agree_unverified from self_symbols, which has no line). Destination as expected.
