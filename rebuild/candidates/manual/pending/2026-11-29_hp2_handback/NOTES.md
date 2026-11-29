# HP2 (2026-11-29): R493-1 header ports and the Codex row 0x00850A80

## Setup
- **Sandbox.** `work/root` holds repo symlinks with `rebuild/include` -> `work/inc_new` (HEAD copy plus the HP2 edit, frozen after the
  CWorld.h edit). `work/root_head` uses `work/inc_head`, an unchanged HEAD copy (CWorld.h checked equal to the repo at hand-back; the
  repo's libpk/SalFrameFloatToInt.h took a comment-only coordinator edit at 09:19, which no HP2 row includes).
- **Tools.**
  - HP1's tools, repathed (`tools/`). `trk_sandbox.py` was patched: a unit's new self reaches self_symbols, and catalog relabels come
    from the spec.
  - New: `tools/pre.sh` (clang precheck against a given tree), `tools/mkpay.py` (C31W), `tools/link_hp2.sh`, `tools/mkunits_hp2.py`,
    `tools/comdat_vs_includer_hp2.py`.
- **Rules kept.**
  - pkg/ was read only (Python with -I), and no pkg script was run.
  - No git, nothing written under the repo, and no `__asm` / `naked` / `_emit` (scan clean).
  - One heavy job at a time, every grade under `timeout 900`, no byte dumps in hand-back files (grep clean).

## Result
**Items 1 and 2 are done except 0x007EA290 (held, ruling Q2).** Ready to land:
- 4 units (10 landed rows), under `UNITS/`:
  - `surface_unlock`: 0x009F2DC0;
  - `volume_unlock`: 0x00A67410;
  - `setaspaused`: 0x0049D8F0 + 0x0049F3F0 / 0x004A2F10 / 0x004A5A40 / 0x004A3740;
  - `getdef_owners`: 0x0042AF3C / 0x006D3EF0 / 0x005DA300.
- 1 header: `engine/CWorld.h`, an add-only opt-in.
- 1 Codex row: 0x00850A80, in `land/`.

Items 3 and 4 were not started. I handed back at the brief's stop point (items 1-2 done). One item-4 finding is in NAME_FIXES.tsv: the
second source for 0x0042D9E0.

## Item 1 (R493-1)
| Self | New name | Form | Copies (pk at the self) |
|---|---|---|---|
| 0x009F2DC0 | ?Unlock@CSurface@@QBEXXZ | CSurface.h `_LOCK` inline body + nf86 address helper | 4 EQ (0x009F3B00, 0x009F4330, 0x009F40A0, 0x009F4360) |
| 0x00A67410 | ?Unlock@CVolume@@QBEXXZ | the copiers' local CVolume model (no CVolume header exists: Q4) + helper | 3 EQ (0x00A67860, 0x00A67950, 0x00A67A20) |
| 0x0049D8F0 | ?SetAsPaused@CWorld@@IAEX_N@Z | CWorld.h + new opt-in, derived-class helper defined out of class (the 0x008C1600 form; an in-class helper is never emitted: OBJDUMP_ERR) | 4 EQ after the unit (all 4 were NEQ at HEAD) |
| 0x007EA290 | held | - | 3 NEQ: a different function (Q2) |

**SetAsPaused.**
- **The header body was wrong.** CWorld.h's inline body `if (Paused != paused)` emits `cmp [ecx+0A4h],al`; retail is
  `cmp al,[ecx+0A4h]`. The self on the default body graded DIFFER(21v21), and every copy was NEQ.
- **The opt-in.** FABLE_RETAIL_CWORLD_SETASPAUSED_OUTOFLINE (`if (paused != Paused)`) is add-only: the old line sits under `#else`, and
  one assert was pinned (`FABLE_STATIC_ASSERT_AT(1074, ...)`). The self, 0x004A5A40 and 0x004A3740 define it.
- **The local models.** 0x0049F3F0 and 0x004A2F10 carry their own SetAsPaused, and each was given the retail operand order.
  0x0049F3F0's copy also becomes protected, so it no longer emits the libpk 0x00C1C620 placeholder spelling QAEX_N. The 1 duplicate
  against 0x00C1C620 goes 1 -> 0.
- **Copier leaves.** Every copier's leaf is raw-equal, with the same graded symbol and the same relocation pairs. Each leaf expands
  SetAsPaused against a constant, so the operand order changes nothing there.
- **Census.** No landed caller or table line binds the old spellings (?DoUnlock@CVertexBufferWin32@@QAEXXZ for 0x009F2DC0 / 0x00A67410,
  ?SetAsPaused@CWorld@@QAEXD@Z). The table already binds each new name at its self.

## Item 2 (0x00850A80)
- **The 3 owners.** The strong owners of the Codex row's pick-any template instances now emit the shared bodies pick-any:
  - GetDef<CThingBaseDef> 0x0042AF3C takes CDefinitionManager.h's GETDEF_CTHINGBASEDEF_SIZE_BODY;
  - GetSubDef<CGiftDef> 0x006D3EF0 and GetSubDef<CTrophyDef> 0x005DA300 take CDefClassBase_GetSubDef.h (the 0x008C7A70 form).
  - Every leaf is raw-equal, with the same relocation pairs. Strict goes HEADER_POLICY -> RELOCATION_MATCH.
- **0x0042AF3C's COMDAT set changes** (the NF356 hold reason; ruling Q3).
  - The local model's 5 inline COMDATs go. 7 header copies come in, each byte- and relocation-symbol equal to the same COMDAT in the Codex
    object and in the landed SIZE_BODY includer 0x008EC870 (`evidence/comdat_vs_includer.tsv`).
  - ??1CDefPointer<const CDefClassBase> was 21 B at HEAD and NEQ to both. It is now EQ to both.
  - No landed self / table line / out-of-class source definition exists for any of the new copy names.
- **The Codex row,** regraded on the frozen tree with its own source and test:
  - RELOCATION_MATCH PASS strict;
  - rowcheck graded == leaf, pk 16 EQ / 0 NEQ, no vftable, no strong duplicate;
  - purity retail_asm (the GFFloatToLongCeil evidence line);
  - leaf in Ego_r + FableWin.
  - Codex's open check (stale receiver on component allocation failure) is retail behaviour (brief).

## Gates
- **Grades** (`evidence/grades`).
  - HEAD strict (objects from non-strict head0), new strict, and strict-leaf (`LANDVERIFY_STRICT_LEAF=1`) for the 6 helper rows: all
    MATCH / RELOCATION_MATCH PASS.
  - The superseded first tries are kept: 0x0049D8F0 OBJDUMP_ERR (in-class helper) and DIFFER (default body).
- **objcmp HEAD v new** (`evidence/objcmp`): every leaf is raw-equal. Symbol tables differ only as listed above.
- **Relocation pairs HEAD v new:** identical for all 10 (`evidence/relpairs_head_v_new.txt`).
- **pk** (`evidence/pk_reach_diff.txt`): no new or changed NEQ, no NEQ reach flip. The changes are 4 NEQ -> EQ SetAsPaused copies plus
  the NOADDR helpers.
- **Includers:** `recheck.py --with-includers` lists none (`evidence/includers_check.txt`).
- **equiv_check** (copy v copy, the whole catalog): **0 of 57,423 rows differ**. The planted typedef at the top of CWorld.h flagged
  **40 / 40** direct includers (`evidence/equiv`).
- **pin_asserts:** 1 pinned. A rerun pins 0.
- **Link** (`evidence/link`, /FORCE, HEAD set v NEW set). Nothing new in any set; all remaining duplicates are existing debt.

  | Set | HEAD dups | NEW dups | Note |
  |---|---:|---:|---|
  | surface | 2 | 2 | existing same-TU Lock / GetPixelFormat debt |
  | volume | 2 | 2 | existing CVolume::Lock debt |
  | setaspaused | 1 | 0 | |
  | codex (row + 12 definers + 3 owners) | 3 | 0 | |
  | whole NEW set | - | 4 | existing debt; a planted second copy of the Codex row adds 1 |

  The strong GetDef<CThingBaseDef> copiers of the nf360 T3 line were not in these sets. They still clash with every pick-any copy, as at
  HEAD.
- **Tracker dry run** (`evidence/tracker`, rows + units + relabels): **0 new splits**, REPO_STABLE.
  - 3 splits close: 0x009F2DC0, 0x00A67410 and 0x0049D8F0 go to agree_pdb (31,447 -> 31,450).
  - 4 lines change, through the Codex row.
- **r449d strict, HEAD -> new:**
  - HEADER_POLICY -> PASS on 6 rows: the 3 selves and the 3 owners, all to MATCH / RELOCATION_MATCH. 0x0049F3F0 / 0x004A2F10 /
    0x004A5A40 stay HEADER_POLICY (local CWorld models, unchanged).
  - 0x004A3740 PASS -> PASS.

## For the coordinator
1. **Order.** Land `HEADERS/engine/CWorld.h` first (the setaspaused unit needs the opt-in). Then the 4 units with land_scripted. Then
   `land/payload.json` by vland, together with or after `getdef_owners`. `land/oracle.tsv` has no bytes column: re-cut the bytes from
   Fable.exe at 0x00850A80, 2576 B.
2. **Catalog.** Relabel 0x009F2DC0 -> CSurface::Unlock and 0x00A67410 -> CVolume::Unlock (module, label, source file name). The tracker
   dry run included both. Install the unit tests from each unit's `tests/` (only 0x0049D8F0's test changed: the char model became bool).
3. **Self symbols.** Take them from each unit's SELF_SYMBOLS.tsv: 3 change.
4. **T3 lines** (land_scripted holds these addresses; ruling Q5):
   - nf290 0x0049D8F0 and nf349 0x0042AF3C are answered.
   - The two nf360 0x0042AF3C lines and the nf303 0x005DA300 / 0x006D3EF0 lines are not.
5. **Locks.** HP2 holds the 11 LAND addresses (10 unit rows + 0x00850A80). Release them (`lock.sh HP2 <a> release`) before
   land_scripted; it holds any row under a live lock. Every other HP2 lock is released.

## Item 3 / 4 leads (not started; no edits)
- **CUserProfileManager 18 v 17 B.** Retail 0x0047CFC2 / 0x0047CFD3 are `cmp [ecx+0Ch],0 ; je ; fld new ; ret ; fld old ; ret` (two
  returns). The header's `?:` body gives 18 B. The likely spelling is the two-return `if (UseNewProfileValues) return X; return Y;`
  (as CTCTargeted.h notes for its accessor). Untested.
- **0x0042D9E0 AAE.** Ego_d.pdb holds `??0CDefClassBase@@AAE@XZ` and no QAE / IAE default-ctor spelling. With FableWin.pdb that makes two
  sources (NAME_FIXES.tsv, Q6).

## Final checks (after the advisor review)
- **Codex definers, recomputed on current HEAD** (`definers.py` over the regraded row object; `evidence/codex/definers_now.tsv`). They
  are the same 15 addresses that were linked: NF494's 12 plus the 3 owners. No HP1 landing added a definer, so the `3 -> 0` link result
  stands.
- **Unit run dirs.** `head/payload.json` is in land_scripted's format: recheck.py HEAD payloads, each `source_cpp` asserted equal to the
  landed source at hand-back. The `orig/` copies were re-checked equal to the repo.
- **pkg/OPEN_CHECKS.tsv** has 0x00850A80 as `primary_matched_review_open`. That is the stale-receiver check, which the brief rules is
  retail behaviour.
- `work/_r.bin` (a retail cut used for the CUserProfileManager lead) and the link `.dll` outputs were removed with clean.py. Every
  hand-back file is text, and the hex grep is clean.

## Coordinator add: 0x009E4850 and the Codex row 0x009F57A0 (after the first hand-back)
- **0x009E4850, new unit `UNITS/inputevent_copy`.**
  - The strong local-model copy ctor now uses engine/CInputEvent.h's PASS31 COPY_BODY (with INPUT_EVENT_UNION_PASS29), emitted pick-any
    through a placement helper under `inline_depth(0)` (the 0x00434740 form).
  - Grades: MATCH PASS under strict headers and strict-leaf. HEAD strict was HEADER_POLICY, non-strict MATCH.
  - The leaf is raw-equal and the graded symbol is unchanged. The Leaf line `??0CInputEvent` becomes the full PDB symbol, which is in
    both Ego_r and FableWin.
  - 4 new pick-any copies (??0C2DVector, ??0C3DVector, the UInputEventData copy and the placement ??2) are byte- and reloc-equal to the
    Codex 0x009F57A0 object's copies; ??2 is also EQ at 0x00405C10. pk 0 NEQ, and no landed self or table line exists for those names.
  - No T3 line names it.
- **0x009F57A0** (`land_009f57a0/`; the payload is NF495's land_held payload unchanged; the oracle has no bytes column).
  - RELOCATION_MATCH PASS strict with its `/d2inlT70` flag; rowcheck graded == leaf, pk 6 EQ / 0 NEQ, no vftable, no strong duplicate;
    purity genuine.
  - /FORCE link with its 5 definers (0x00405C10, 0x009F64A0, 0x009F6720, 0x009F6850, 0x009F6AC0) and 0x009E4850: 1 LNK4006 -> 0. A
    planted copy flags 1.
- **Rebase on the moving HEAD.** No HP2 row is among NF495's 23. All 11 unit rows' `orig/` copies and both headers still equal the repo
  (libpk/SalFrameFloatToInt.h is the only include difference, the comment-only edit). Every head payload was re-asserted equal to the
  landed source.
- **Tracker dry run on the post-NF495 HEAD** (all 5 units + both Codex rows; `evidence/tracker/all2.*`): **0 new splits**, 3 splits
  closed, REPO_STABLE.
- **Locks.** HP2 now holds 13: the 11 unit rows plus 0x00850A80 and 0x009F57A0. Release them before land_scripted. The definer locks are
  released.
