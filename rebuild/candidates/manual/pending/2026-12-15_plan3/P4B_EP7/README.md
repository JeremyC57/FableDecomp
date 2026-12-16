# P4B_EP7: the 17 R10-proven anonymous-namespace pairs (agent B, PLAN4 round 5)

The 17 rows that R10's order-only identity table proves are closed here. Each one is the retail ``anonymous namespace'::`dynamic initializer for 'X'`` in one object of each PDB list, placed by object and order with the row's own name withheld. They are the einit_proc/lines.py output of P4B_TOOLS_PROC.

Each pair closes on all three addresses: the datum (agree_proc), the initializer (agree_std) and the atexit thunk (agree_std).

- **Needs:** P4B_TOOLS_PROC (applied as 40f2a809a0) and P4B_TOOLS_PROC2 (f636738b1d, applied as 6230625ce2). The thunk lines go through PROC2's step 4p.
- **Tracker moves: 51** (EXPECTED_MOVES = the dry run = step 8).

## What the kit carries

**Rows.** The 17 stand-in thunk rows (`?GlobalMethodTailThunk_<addr>@@YIXXZ` through `g_AutoTinyThunkObject_<datum>` / `Invoke`) become Option S thin rows of their initializers (ruling R1). Each is:
- a `// Leaf: _$E2` header;
- one `#include` of the initializer's file;
- no code of its own.

So VC7.1 emits the static's atexit destructor `_$E2` itself, as for 0x0121A2DC / 0x01228AF1 (NF234). Each test is a self-contained behaviour model. Both rows of each pair are owners (OWNERS.tsv, 34 lines; ROWS.txt is empty). OPTION_S.tsv lists thunk -> initializer.

**Names.** ORACLE_EDITS names each thunk with its PDB proc, ``anonymous namespace'::`dynamic atexit destructor for 'X''``. Ego_r and FableWin both list it in objects of the same basename.

**TABLE_CHANGES (16 deletes).** Each `?g_AutoTinyThunkObject_<datum>@@3UAutoTinyThunkTarget@@A`, whose last binder was the thunk row.
- No spelling is added. The thin row's own `?A0x` spelling of the static is `dup` modulo the hash beside the initializer's; this is the P4B_TOOLS_PROC2 correction.
- SClockTurnAnim's thunk keeps the anonymous variant it already witnesses at 0x013BAD3C.
- Known gap, not used (coordinator, 2026-12-16): an apply_table `replace` (`old -> new` at one target) skips the `dup` check, so it could swap a stand-in for the thin row's own hash variant beside the initializer's spelling. That would sidestep the one-witness-per-pair rule. This kit uses deletes only, and the thunks close through EINIT_THUNKS.

**DESCRIPTIVE.tsv (13 deletes).** The datums' descriptive lines, retired in the commit that lands the proving lines (R10 (4)).

**Proving lines.**
- EINIT_ANCHORS.tsv: 17 `P` lines, einit_proc/lines.py at the tip, byte-equal to TOOLS_PROC's EXPECTED_LINES.
- EINIT_THUNKS.tsv: 17 lines `init  thunk  row_sha1(init)`. Step 4p measured the thunk addresses from each initializer's `_$E1 -> _$E2` relocation.
- DATUM_WITNESSES.tsv is header-only; no thunk has a datum_witnesses line, so the R501-1 branch cannot preempt anch_th.

**LEAFEQ.tsv.** Each thunk's graded COMDAT (`_$E2`) against its HEAD leaf, under the map stand-in datum -> the static, `Invoke` -> `??1CCharString@@QAE@XZ`.

| X | initializer | thunk | datum | datum move | descriptive retired | moves |
|---|---|---|---|---|---|---:|
| GUI_FONT_NAME | 0121a330 | 01228b20 | 013b8788 | split_unknown -> agree_proc | no | 3 |
| EASY_KEY | 0121a790 | 01228eb0 | 013b8af8 | split_unknown -> agree_proc | yes | 3 |
| WEAPON_TITLE_STRING | 0121ab94 | 01228ff7 | 013b8bb4 | split_unknown -> agree_proc | yes | 3 |
| SClockTurnAnim | 0121ed40 | 01229a00 | 013bad3c | agree_unverified -> agree_proc | no | 3 |
| CLOCKWISE_90 | 0121ed90 | 01229a40 | 013bad5c | split_unknown -> agree_proc | yes | 3 |
| ANTI_CLOCKWISE_90 | 0121edb0 | 01229a50 | 013bad60 | split_unknown -> agree_proc | yes | 3 |
| CLOCKWISE_180 | 0121edd0 | 01229a60 | 013bad64 | split_unknown -> agree_proc | yes | 3 |
| ANTI_CLOCKWISE_180 | 0121edf0 | 01229a70 | 013bad68 | split_unknown -> agree_proc | yes | 3 |
| DEFAULT_SLEEP_ANIM_NAME | 0121f760 | 0122a1d0 | 013bafd4 | split_unknown -> agree_proc | no | 3 |
| PICK_UP_ANIM_NAME_LEVEL1 | 01221c20 | 0122a3f0 | 013bb71c | split_unknown -> agree_proc | yes | 3 |
| PUT_CRATE_IN_PILE_ANIM_NAME_LEVEL1 | 01221c40 | 0122a400 | 013bb720 | split_unknown -> agree_proc | yes | 3 |
| PICK_UP_ANIM_NAME_LEVEL2 | 01221c60 | 0122a410 | 013bb724 | split_unknown -> agree_proc | yes | 3 |
| PUT_CRATE_IN_PILE_ANIM_NAME_LEVEL2 | 01221c80 | 0122a420 | 013bb728 | split_unknown -> agree_proc | yes | 3 |
| NAME_OF_BITCHIN_BOWL | 01221ca0 | 0122a430 | 013bb72c | split_unknown -> agree_proc | yes | 3 |
| OPEN_BRACKET | 012241d0 | 0122a8d0 | 013caa48 | split_unknown -> agree_proc | no | 3 |
| CLOSE_BRACKET | 012241f0 | 0122a8e0 | 013caa4c | split_unknown -> agree_proc | yes | 3 |
| SEPARATOR | 01224210 | 0122a8f0 | 013caa50 | split_unknown -> agree_proc | yes | 3 |
| **total** | | | | | 13 | **51** |

Per kind: datums **17 passed** (16 split_unknown -> agree_proc, SClockTurnAnim agree_unverified -> agree_proc); initializers **17 passed** (standin -> agree_std); thunks **17 passed** (split_unknown -> agree_std). 0 failed, 0 unopened.

## Gate (`logs/gate_P4B_EP7.log`): KIT_P4B_EP7_GATES_PASS at 6230625ce2 (170 s)

| Step | Result |
|---|---|
| 1 | include_gate: 34 changed paths, 0 includer lines |
| 3 | 16 table deletes; 13 descriptive lines retired; 3c: 0 respelt selves |
| 4 | regrade **34 / 34** MATCH or RELOCATION_MATCH with PASS (strict headers + strict leaf) |
| 4p | einit proc anchors: **17 added**; einit thunks: **17 added** (measured) |
| 5 | pk_all EQ 17, NOADDR 17, NEQ 0 |
| 6 | vtgate2: no vftables |
| 6b | 0 clashes, 0 new selves |
| 7 / 7b | no new row objects (in-place kit); owner link: 34 new owner objects, LNK2005 / LNK1169 lines 0 on both sides |
| 7d | LEAFEQ PASS on all 17 thunks (10 bytes, 2 relocations each) |
| 8 | moves **51**, expected 51; 0 addresses gain a spelling (dry run: `logs/tracker_dry.txt`) |

Before this gate, the same kit passed on a PROC2-patched worktree at 5ac9ddab16 (P4B_TOOLS_PROC2's `logs/replay_P4B_EP7_proc2.log`).

- **Multi-target / step 3c:** no self symbol gains an address. 0 respelt selves; 0 descriptive lines left on an old spelling.
- **LNK2005:**
  - 7b owner link: 0 lines on both sides, nothing gained.
  - The static pair's LNK2005 in a per-row link is the static-pair rule's known case. Under CPY1 / R1 it is not a DEBT line; the unit link is one object.
  - LNK1169: none.
- **N1_TOOLS3 lines:** NEQ 0, NEQ_AMBIG 0, no-home copies gained 0, no bookings, 0 listed copies.
- **Step 6b:** 0 new selves; 0 clashes.
- **Step 6:** no vftables.

## T3

- **Fixed:** none. A grep of all 51 addresses finds no T3_PORT_QUEUE line.
- **Added:** none.

## Landing block

- Queue subject: `land: P4B_EP7, the 17 R10-proven anonymous-namespace initializer / atexit pairs, 51 tracker moves (agree_proc datums, thin thunks through einit_thunks)`
- Body: `PLAN4 R1 / R10, P4B_TOOLS_PROC + P4B_TOOLS_PROC2. Seventeen stand-in atexit thunk rows become Option S thin rows of their initializers and take the PDBs' dynamic atexit destructor names. 16 stand-in datum spellings are deleted and 13 descriptive lines are retired. Step 4p measures and adds 17 einit_anchors P lines (datums agree_proc) and 17 einit_thunks lines (thin thunks agree_std). Gated at 6230625ce2: 51 moves = expected.`
