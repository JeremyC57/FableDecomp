# NF505 item 3: the anchored initializers' thunks (batch T3)

## The 15 pairs (batches/T3/THIN.tsv)
Every initializer in rebuild/oracles/einit_anchors.tsv defines its datum at namespace scope with a class destructor, so its HEAD
object already emits `_$E2` (the atexit thunk). No owner edit. Each stand-in thunk row (`?GlobalMethodTailThunk_<addr>@@YIXXZ` or
`AtexitDtor_*`) becomes an Option S thin row: `// Leaf: _$E2` and `#include "../src/compiled/<owner>"`, no code of its own; its landed
standalone test stays (NF284 D2).

| owner | thunk | X |
|---|---|---|
| 0x0121AB3F | 0x01228FD9 | NEWLINE |
| 0x0121AB5A | 0x01228FE3 | WEAPON_DESCRIPTION_STRING |
| 0x0121AB77 | 0x01228FED | AUG_DESCRIPTION_STRING |
| 0x0121ABB1 | 0x01229001 | AUGMENTATIONS_LEFT_DESCRIPTION_STRING_M |
| 0x0121ABCE | 0x0122900B | AUGMENTATIONS_LEFT_DESCRIPTION_STRING_R |
| 0x0121ABEB | 0x01229015 | AUGMENTATIONS_MENU_ENTRY_NAME |
| 0x0121E0C0 | 0x012293A0 | MAIN_SIGN_POST_DEF_NAME |
| 0x0121E0E0 | 0x012293B0 | DRESSING_SIGN_POST_DEF_NAME |
| 0x0121E100 | 0x012293C0 | MAIN_OWNED_SIGN_POST_DEF_NAME |
| 0x0121E120 | 0x012293D0 | MAIN_RENT_SIGN_POST_DEF_NAME |
| 0x0121ED00 | 0x012299E0 | SDoorOpenAnim |
| 0x0121ED20 | 0x012299F0 | SDoorCloseAnim |
| 0x01224680 | 0x0122ACD0 | SeaStaticMapBankFileName |
| 0x012246A0 | 0x0122ACE0 | WaterStaticMapBankFileName |
| 0x012246C0 | 0x0122ACF0 | CommonStaticMapHeaderEntryName |

- Labels: the PDB proc string, one and equal in the Ego_r and FableWin object lists of the anchor's object (30 catalog lines in
  batches/T3/CATALOG.tsv: the 15 thunks, and the 15 owners whose landed labels end in a stray backtick, catalog only).
- No reloc_bindings.tsv line is witnessed by any of the 15 stand-in thunks.

## Gates (batches/T3/evidence/GATES_R503-1.md)
All 15 pairs pass the R503-1 gates: both leaves RELOCATION_MATCH at their own addresses, `_$E2` absolute reloc identity (destructor
SELF; the other pair is the owner's file-static datum, R501-4), `.drectve` / datum form / definitions / `_$E2` bytes equal thin v owner,
no function copy gained, name_gate 0 -> 0, definer link not needed (no new external name). TABLE_CHANGES: 2 deletes (the tc_door
stand-in thunks' file-static lines, R501-4).

## The einit lines come from the relocation (EINIT_EVIDENCE.tsv)
For each owner the compiled `_$E1` has exactly one dir32 relocation to `_$E2`, right after a push opcode; the owner's retail push
operand at that offset is the thunk; vland's reloc identity names `_$E2 -> <thunk>`. A body match cannot pick the thunk: 221 retail
thunks share the CCharString shape and 40 the CWideString one with relocations masked. Every EINIT_THUNKS hash is the owner's
row_sha1 and equals its einit_anchors.tsv hash (owners unchanged).

## The tracker patch (tracker/anchor_thunk504.py, NF504's rule, unchanged; applied to the tree's tracker as tracker/ns505p.py)
Back to back on one tree (tracker/trackdry505_anchor.sh, tracker/compare/):
- the rule alone (no overlay): **0 moves** (trkcmp_T3_rule_alone.txt);
- the rows alone (overlay, unpatched tracker): **0 moves** (trkcmp_T3_rows_alone.txt);
- the rule plus the rows: **exactly the 15 thunks, standin -> agree_std** (trkcmp_T3_rule_plus_rows.txt; also
  trkcmp_T3_rows_nopatch_v_patch.txt);
- negative plant (a thin `_$E2` row 0x0122AA00 of the NON-anchored owner 0x01224290, with its einit line and self line): **0 moves**,
  the planted thunk stays open (trkcmp_T3_negative_control.txt).
So the T3 rows and the patch land together (the patch as its own tools: commit first moves nothing).
