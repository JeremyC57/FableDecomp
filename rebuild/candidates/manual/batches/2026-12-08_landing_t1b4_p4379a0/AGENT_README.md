# T1B4 run p4379a0 (land_scripted): 0x004379A0 respelt to CPlayerGui::OnEventUnsheatheWeapon on engine/CPlayerGui.h

Answers BRIEF_T1B4 item 1 (T1B3 re-held 0x0062B8E0 on it). Batch `b1` (0x0062B8E0 EAControlledCreatureUnsheatheMeleeWeapon) lands AFTER this run.

| row | self before -> after | change |
|---|---|---|
| 0x004379A0 | made-up `?Run@T@@QAEXXZ` (flat `struct T { pad[0x1e8]; Sub* sub; }`, callee `?Run_00644526@Sub@@QAEXXZ`) -> `?OnEventUnsheatheWeapon@CPlayerGui@@QAEXXZ` (Ego_r.pdb 0x0044A680 + FableWin.pdb 0x01A80740) | class port: engine/CPlayerGui.h `_MEMBERS` (PDrawTargetInfo +0x1e8) + engine/NPlayerGui_CDrawTargetInfo.h; the landed sibling OnEventAttack 0x004379B0 form exactly. Callee `?OnEventUnsheatheWeapon@CDrawTargetInfo@NPlayerGui@@QAEXXZ` = 0x00644526's landed self (Ego_r 0x006875D6 + FableWin 0x020FD5A7). |

Catalog relabel (relabel.tsv): manifest `_global::Forward_OnEventAttack_via0x1e8_004379a0` -> `CPlayerGui::OnEventUnsheatheWeapon` (the manifest label was a
byte-identical-body propagation). Test: HEAD's (unchanged, `PASS_004379a0`; the sibling's form). No `// Flags:` change (/O2 /Oy /W3).

## Headers (HEADERS/, add-only; evidence/HDRCHECK2.txt: default=same and =same for every existing macro)
- engine/CPlayerGui.h: new `FABLE_RETAIL_CPLAYERGUI_ONEVENTUNSHEATHEWEAPON_DECL` (declaration `void OnEventUnsheatheWeapon();`, before HP16_DECLS).
- engine/NPlayerGui_CDrawTargetInfo.h: new `FABLE_RETAIL_NPLAYERGUI_CDRAWTARGETINFO_UNSHEATHE_DECL` (declaration `void OnEventUnsheatheWeapon();`,
  after HP15_DECLS). Both static-assert lines in CPlayerGui.h are FABLE_STATIC_ASSERT_AT-pinned (no move needed).
- Both worktree headers equal the main repo's current files.
- **Header request:** engine/NPlayerGui_CDrawTargetInfo.h is outside the brief's grant for this port (CPlayerGui.h only); its add-only
  declaration is listed in $A/HEADER_REQUESTS.tsv for the coordinator to confirm.

## Table (TABLE_CHANGES.tsv): 1 add, 0 deletes, 0 respells
- add `?OnEventUnsheatheWeapon@CDrawTargetInfo@NPlayerGui@@QAEXXZ 00644526` (witness 0x004379A0). No HEAD line binds 0x00644526 or 0x004379A0, and
  neither made-up spelling (`?Run@T@@QAEXXZ` for this address, `?Run_00644526@Sub@@QAEXXZ`) has a line: nothing deleted or respelt.
- SELF_SYMBOLS.tsv: a new self line for 0x004379A0 (HEAD self_symbols.tsv has none).

## Gates (evidence/)
- Grades vland --recheck-landed, no extra overlay beyond HEADERS/: HEAD ns + strict RELOCATION_MATCH PASS (WARN STANDIN_LEAF ?Run@T@@QAEXXZ);
  new ns + strict (STRICT_HEADERS + STRICT_LEAF) RELOCATION_MATCH PASS, no WARN, no RELOC_IDENTITY.
- relsym: 0 problems. pk_all (pk_new_004379a0.tsv): only the inline `CCountedPointer<CDrawTargetInfo>::operator->` COMDAT (NOADDR), no NEQ.
- ppcheck: same (worktree v main include) for row and test.
- Tracker (TRACKER_trkrun_p4379a0.txt): exactly 1 move, 0x004379A0 standin -> agree_pdb (EXPECTED_MOVES.tsv).
- land_check pre stops at the claim line (expected); lcrest PASS. No T3 line names the row. Not in UNMATCHED_ROWS.tsv.
