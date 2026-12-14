# eventunit63 (CSoundEvent) after the owner's ruling: staged and gated as one landing (2026-12-14)

Owner ruling: "As long as the bytes match and you name consistently and as accurately as you can, non pdb proven names can be used." The
two-PDB membership rule therefore does not block this unit. This note replaces the "eventunit63" section of `README.md` for everything
after the ruling. Nothing here is landed, and nothing was written under `rebuild/` outside this folder. Staged files are in scratch
(`$S/held5/stage/{eventunit63,ev_window,ev_callers}/`, sha1 in `units/eventunit63/FILES.tsv`); `tools/restage_event.sh` rebuilds all 85
from the repo and the Codex extract and reproduces every sha1. Nothing from the Codex package was run.

**State: ready to land as one batch of 55 rows, once the relocation-reader patch is applied (or the table lines are taken from
`TABLE_EDITS.tsv` by hand).** Base: HEAD 399620d31f (the staged landed files are unchanged since dcbfc0daaf).

## The landing

| Set | Rows | What it is |
|---|---:|---|
| Unit (`eventunit63/`) | 26 | Option S owner 0x00C213C0 + 25 thin rows: Codex's sources and tests, plus one `// Descriptive:` line per row and the owner comment. 5 new rows (0x00C20720, 0x00C21010, 0x00C212F0, 0x00C21310, 0x00C213C0), 21 landed rows replaced. |
| Window rows (`ev_window/`) | 23 | Landed rows of 0x00C20720..0x00C21D30 and the vftable's slot 0 at 0x00C21D50, **merge rule**: the landed file with only rename edits (`tools/EDITS_window.py`, every replacement asserted) and landed tests untouched. The 14 rows that carried their own `CheckState` body lose it (`tools/strip_checkstate.py`). One exception, 0x00C21C20 `Initialise`: Codex's respell unit, source and test (reason below). |
| Callers (`ev_callers/`) | 6 | Landed rows outside the window that bind old spellings at window addresses (0x00C10CD0, 0x00C11950, 0x00C12270, 0x00C12300, 0x00C12680, 0x00C239B0): merge rule, **bindings only**; their own names stay as they are. |
| Header overlay | 0 lines removed, 0 asserts moved (`pin_asserts.py`). `equiv_check.py`: 3,003 landed rows (source or test names `libpk/` or includes a compiled c-range file) and then the 121 rows of the true include closure (13 headers reach the three, one of them `engine/CSoundManagerLH.h`; 59 of the 121 were not in the first run): **0 differ** in both. Planted-token control on the 121: 46 flagged; the other 75 include a closure header whose include of the three sits inside an opt-in block, so the headers never enter their preprocessed text. No landed file defines `FABLE_RETAIL_STATE_OWNER_PASS33` | `HEADER_EQUIV.txt` |

The first pass used Codex's full respell units for 18 rows. That was redone under the coordinator's merge rule (naming/README.md) after it
turned out that those units also change callee names outside the window and moved four agreeing addresses to a split.

## 1. The false RELOC_CONFLICT on 0x00C20720: root cause and patch

`relocfix/reloc_identity_function_relocs.patch` (11 added lines in `reloc_identity.function_relocs`; not committed to the tool).

Root cause, confirmed by tracing the reader on the object:
- GNU objdump attaches `$L` labels of **other** `.text` sections to a function's disassembly. `CheckState` (43 B, a switch with a jump table)
  is cut into blocks that no longer add up to 43, so there is no length match for it.
- The reader then merges label-split blocks section by section and takes any merged function of the retail length. In the unit object that
  is `ResetPlaybackState` 0x00C21010, also 43 B. Its two relocations are graded as row 0x00C20720's: the false
  `RELOC_CONFLICT ... -> 00c20727`, and at landing a binding line to a non-existent address.
- The exact COFF reader (`_coff_function_relocs`) gives the right answer for `CheckState` (three DIR32 to its own labels), but the old code
  only consulted it when a **single** block had the retail length and named another function.
- 0x00C21310 and 0x00C21750 are the same objdump behaviour with no rival function: a short function split by a foreign label has no
  candidate, hence `RELOC_UNCHECKED`.

The patch: after the objdump paths, when the chosen function does not name the leaf (or there is none), read the leaf's own COFF function;
keep the objdump result when the leaf is not exactly one such function of the retail length.

Proof that nothing else changes (`relocfix/COMPARE.txt`, `tools/relocfix_cmp.py`: old reader v patched reader, same arguments, per row):
- 111 HEAD objects (the 46 landed rows of this landing and ten landed Option S units, 73 rows, owners 0x006F5C10, 0x00981410, 0x00C55270,
  0x00A64EF0, 0x00752B00, 0x007BB1F0, 0x00CA4570, 0x00AA5C80, 0x00C6E630, 0x00A9AD80): **111 identical**.
- 120 gradings of the staged landing's and the census rows' objects: 117 identical; the 3 that differ are exactly 0x00C20720 (wrong function -> its
  own), 0x00C21310 and 0x00C21750 (unchecked -> checked).
- With the patched reader, pk_all on 0x00C20720 reads 25 EQ, 1 NOADDR, 0 NEQ (stock: 2 NEQ lines for the bogus address).
`TABLE_EDITS.tsv` was produced with the patched reader and holds no bogus line. If the patch is not wanted, apply `TABLE_EDITS.tsv` by hand
for 0x00C20720, 0x00C21310 and 0x00C21750 and ignore the stock warnings on those three rows.

Proposed GOTCHAS line (not added: only `held5/` is committed):
`(held5 eventunit63, 2026-12-14) reloc_identity.function_relocs can grade a leaf on another function's relocations in a multi-function object: objdump attaches $L labels of other .text sections, a switch function's blocks stop adding up to its length, and the merged-block path takes any other function of the same length (0x00C20720 CheckState v 0x00C21010 ResetPlaybackState, both 43 B: false RELOC_CONFLICT and a binding to 0x0F390E24). A short function split the same way reads RELOC_UNCHECKED (0x00C21310, 0x00C21750). Patch and proof: held5/relocfix.`

## 2. The 14 rows with their own CheckState copy

All 14 (0x00C20850, 0x00C20880, 0x00C20920, 0x00C20950, 0x00C209C0, 0x00C20A20, 0x00C20B00, 0x00C20B50, 0x00C20BB0, 0x00C20CE0, 0x00C20E80,
0x00C21040, 0x00C21560, 0x00C21780) still match with the body removed and only the declaration left: RELOCATION_MATCH, test PASS, as at HEAD.
So they did not need the body; it was a habit of the earlier chunks. Their four funclet rows regrade the same. With the bodies gone the
real link has no duplicate definition (gate table below).

## 3. Names

`units/eventunit63/NAMES.tsv`: every address this landing names (53: 49 rows and 4 vftable slot functions that are not rows yet), with its
symbol at HEAD, the kind of change, the basis and a review note. 22 unchanged, 8 type-spelling only, 14 renamed, 5 new rows, 4 slot names.
`DESCRIPTIVE.tsv` holds the `rebuild/oracles/descriptive_names.tsv` lines (41 add, 6 replace, 6 keep; basis `style`, two `one-source:caller`).

Evidence classes used: the retail strings of `Describe` 0x00C21040 (the five state names, `offset(`, `loops(`, `Priority=`, `3D(` / `2D(`,
`base gain(`, `user gain(`, `HEADRELATIVE:`), the vftable 0x012B3674 and its slot order, callers, field use, and the names the shared
libpk headers and landed callers already use.

- **Placeholders replaced:** `CUnprovenStateObject_00C20720::IsState5_00C207A0` -> `IsPlayingVirtual`, `IsState6_00C20F20` ->
  `IsPlayingPhysical`, `IsState5_00C20F40` -> `IsVirtualPlayback`; `CThemeDisplay_00c21a20::ActivateThemeDensityDisplay` ->
  `ResumeAfterData`; `Thiscall_CreatureOpinionUpdate` -> `UpdateTrackedParameters`; `SetParam70` -> `SetUserPitch`;
  `CInputEventProcessor_00c219f0::ProcessEvent` -> `RetryAfterMemory`; the constructor's `CScriptModuleBase` -> `CSoundEvent`;
  `Row00c21c20::Object::Initialize` -> `CSoundEvent::Initialise`; `CClass_00c213b0::ForwardIgnoringArgs_00c213b0` -> the virtual
  `GetPlaybackKind` (slot 10); `T::GetAddr` 0x00C21D50 -> the virtual `GetIndexSlot` (slot 0).
- **Descriptive to descriptive, each checked:** `GetLevel` -> `GetPlaybackPosition` (Describe prints its output as offset and loops);
  `ResetLevel` -> `RestartPlayback` (the landed caller 0x00C11230 already calls it that through the shared header);
  `GetRecordFlag` -> `GetPositionFlag` (vftable slot 8, the name the shared header declares for that slot; it returns the flag Describe
  prints as `HEADRELATIVE:`); `MarkIfMatches(long, long)` -> `SetPositionParameters(float, float)` (it forwards two floats to the holder's
  setter and marks dirty bits; it compares nothing).
- **Type spellings:** `CSoundChannel` -> `CStreamBuffer` (the class of the landed selves 0x00C26410 / 0x00C26480); `CSoundPlayer` ->
  `CEventPlayer` (the players' common base in libpk/CVirtualPlayer.h); `CUnprovenVector_00c345b0` -> `CSoundPosition`.
- **Kept, but flagged:** `IsAudible` 0x00C20C10 and `GetGain` 0x00C21380 read the record that is now called a playback position. With
  that reading they mean "playback not finished" and "(progress, loops)". They are kept because the shared header and the landed caller
  0x00C11230 use `IsAudible`; a better pair of names is a question for a later naming pass.
- **The vftable 0x012B3674.** The unit object emits `??_7CSoundEvent@@6B@`, so every slot needs one name. Five slots are unit members.
  Three landed rows now carry their slot's spelling: 0x00C21380 `GetGain` (Q -> U), 0x00C213B0, 0x00C21D50. Four slot functions are not rows
  yet (0x00C20FD0, 0x00C20FF0, 0x00C21000, 0x00C20FE0: 5 and 13-byte forwarders); they get a table binding from the slot and a descriptive
  line, under the names libpk/CSoundEventGroup.h already declares. Two of those header names are flagged in NAMES.tsv: slot 1 `ResetLevel`
  jumps to `RestartPlayback`, slot 3 `SetPlaybackParameter` forwards to `SetUserPitch`. The constructor row 0x00C21BA0 also emits the
  table; its local view now declares the twelve slots, so both copies are the same table (it had one stand-in slot `v00`).
- **One real conflict removed:** at HEAD `?IsPlayingVirtual@CSoundEvent@@QAEJXZ` is bound at two addresses (0x00C207A0 by 0x00C21A50,
  0x00C20F40 by 0x00C12680). 0x00C20F40 is now `IsVirtualPlayback` and its caller is respelled.

Why 0x00C21C20 is not a merge edit: the landed text models `CSoundEvent` and `CSoundEventManager` locally and passes strict headers only
because it hides them in a namespace `Row00c21c20`. Spelled with the real class names it is HEADER_POLICY (tried). Codex's unit uses the
shared headers and passes strict; its test replaces the landed one.

## 4. Gates on the whole landing

Sandbox: a symlink shadow of the repo (`tools/mkroot.sh`) with the staged files, catalog entries, oracle lines, three manifest lines,
the table edits and the descriptive lines; grading with `recheck.py --with-includers` + `vland.py --recheck-landed`.

| Gate | Result | Evidence |
|---|---|---|
| Grade + test, unit (26) | 26 / 26 RELOCATION_MATCH, test PASS, **strict headers + strict leaf** | `evidence/eventunit63/GRADE_new.log` |
| Grade + test, edited landed rows (29) | 29 / 29 MATCH or RELOCATION_MATCH, test PASS. 13 under strict headers + strict leaf (the rows HEAD's own text passes strict); 16 under strict leaf + plain headers, the verdict HEAD's own text gets (`HDR_AS_HEAD.txt`) | same; HEAD verdicts in `GRADE_head_and_census.log` (`hs`) |
| Includers (`--with-includers`) | 12 funclet rows of the edited rows regrade RELOCATION_MATCH PASS | same |
| HEAD baseline | every edited landed row is RELOCATION_MATCH PASS at HEAD and after | `GRADE_head_and_census.log` |
| Purity | every staged source `genuine`; no `__asm` / `naked` / `_emit` / `volatile` added. 0x00C10CD0 already carries a `FABLE_FORCEINLINE` helper at HEAD (not touched) | `crawl/purity.py` over the staged files |
| pk_all, all 55 objects | 650 EQ, 57 NOADDR, 0 real NEQ (the 2 NEQ lines on 0x00C20720 are the stock reader's bogus address; 0 with the patch). HEAD's 47 objects: 34 NEQ copies (the stand-in bodies). The only NOADDR copies a leaf reaches are 8 `__ehhandler$` statics, as at HEAD | `PK_ALL_new.tsv`, `PK_ALL_head.tsv` |
| s_unit_check `--objdir` | owner 0x00C213C0 with 25 members: OK, DEF checked (323 units; the 3 FAIL lines are HEAD's own) | `S_UNIT_CHECK.log` |
| Real VC7.1 link (`c32x/work/lnk.py`) | unit owner object + the 29 edited rows (30 objects): rc 0, **0 LNK2005 / LNK1169**. With the 52 census rows added (82 objects): no duplicate row definition; the only lines are the CRT's own `type_info` pair (one census object is /MD, the rest LIBC). HEAD control, 47 objects: 36 LNK2005 lines (29 `CheckState`, 2 `CheckState_00C20720`, 2 `GetActivePlayer`, `GetMode`, `IsWaitingOrPlayingPhysical`) | `LINK.txt` |
| One address, one name | among the 55 staged rows and 52 census rows, every window address has one spelling, except two splits that exist at HEAD and involve rows outside the landing (below). Staged rows against each other (`ONE_NAME_CHECK_staged_only.tsv`): three addresses outside the window carry two or three spellings, all three as at HEAD (0x00C13620 pool `Get` under three placeholder array classes, 0x00C25C60 `GetSample` returning long or a pointer, the lock global 0x0143BB14) | `ONE_NAME_CHECK.tsv` (`tools/consist.py`) |
| Tracker, fresh HEAD baseline | 51 moves, **none to a split or stand-in**: 24 split_unknown -> agree_descriptive, 6 agree_unverified -> agree_descriptive, 7 new agree_descriptive, 3 standin -> agree_descriptive, 5 split_unknown -> agree_unverified (0x00C206E0, 0x00C208E0, 0x00C26410, 0x00C26480, 0x00C34530: callees now bound under their landed self), 1 split_unknown -> agree_std, 5 funclets agree_unverified -> agree_std. No address gains a spelling; one loses two (0x00C20840, 7 -> 5) | `EXPECTED_MOVES.tsv`, `SPELLING_MOVES.tsv` |
| Header overlay | 0 lines removed, 0 asserts moved (`pin_asserts.py`); `equiv_check.py` over 3,003 landed rows (every row whose source or test names `libpk/` or includes a compiled c-range file): **0 differ**. No landed file defines `FABLE_RETAIL_STATE_OWNER_PASS33` | `HEADER_EQUIV.txt` |
| vftables | `??_7CSoundEvent@@6B@` as the unit object and as the constructor row emit it: 12 slots each, every slot symbol at the retail slot's address (8 selves, 4 slot bindings), 0 differ. vtgate2 itself cannot run here: it finds retail tables through RTTI and libpk has none ("retail vftable not found") | `VFTABLE_012b3674.txt` (`tools/vftable_ev.py`) |

Census (`CENSUS_ROWS.txt`): 52 landed rows outside the landing were compiled as they stand and read with the same relocation map. 32 name
a window address in their source (that is how the six callers were found). 20 more name an address **outside** the window at which a
binding line is removed, or are the tables' witnesses there; none of them still binds a removed spelling, so no line needed rewitnessing
and the five split -> agree moves outside the window stand.

**Left as it is at HEAD (rows outside this landing):**
- 0x00C20840 `IsActive`: the self is `QBEJXZ`; eight landed callers outside the window (0x00C120A0, 0x00C12140, 0x00C123B0, 0x00C12460,
  0x00C12520, 0x00C125E0, 0x00C12720, 0x00C12880) bind it non-const or under a placeholder class. Split at HEAD, smaller after.
- 0x00C21C20 `Initialise`: the landed caller 0x00C12940 `StartEvent` binds a different parameter list. Split at HEAD, split after, until
  that caller is respelled (Codex has a unit, `respell/00c12940`; it also renames nine `CSoundPlayParameters` getters, so it belongs to
  the naming pass).
- The callee labels the grader warns about (RELOC_NAME) are propagated game labels on libpk callees outside the window: 0x00C29EE0
  `CSteeringGroup::RemoveAgent`, 0x00C21F30 `CTCInventoryAbilities::AddLearnedExpression`, 0x00C345F0, 0x00C351B0, 0x00C1EA80, 0x00C21EE0,
  0x00C34320, 0x00C344D0, 0x00C34500, 0x00C345B0, 0x00C34580 (`ONE_NAME_CHECK.warn.txt`). Label work for the naming pass.

**Overlap with the naming agent.** Its folder skips the window, so there is none inside it. Outside the window this landing edits six
callers, all of which have a Codex respell unit or proposal (0x00C10CD0, 0x00C11950, 0x00C12270, 0x00C12300, 0x00C12680, 0x00C239B0). Only
their bindings at window addresses were respelled; their own placeholder names (`CTCHero_00c12270::OnEntityCreatedByScript`,
`CPanel::GetItemStatistics`, `CEditControlCentre_00c11950::UpdateAllThemeElements`, `CEventSubscription_00c239b0`) are untouched and remain
the naming pass's to rename. If its groups stage those six rows, they must start from this landing's text.

## 5. What the coordinator does

1. Apply `relocfix/reloc_identity_function_relocs.patch` (or decide to hand-apply the three rows' table lines).
2. Header: apply `units/eventunit63/HEADER.diff` (3 files).
3. Stage the 85 files of `FILES.tsv` (in-place route; `set` column: `eventunit63` = unit sources and tests, `ev_window`, `ev_callers`).
   Thin rows keep their own Leaf, test and catalog entry; no CompilerFlags change (0x00C21780 keeps `/EHsc`).
4. Catalog: `CATALOG.tsv` (26 unit entries: 5 new, 21 replaced; Module `CSoundEvent` on all, which relabels 0x00C207A0, 0x00C20F20,
   0x00C20F40, 0x00C21A20). `LABELS.tsv`: catalog / oracle names and modules for the 18 renamed or new rows (action column; also the modules of
   0x00C219F0, 0x00C21BA0, 0x00C213B0, 0x00C21D50). File names are left as they are (several carry old names; renaming them is optional).
5. Manifest: `MANIFEST.tsv` (three new starts 0x00C21010, 0x00C212F0, 0x00C21310; the name of 0x00C213C0). Oracle lines for the 5 new
   rows: 0x00C20720 43 B, 0x00C21010 43 B, 0x00C212F0 22 B, 0x00C21310 27 B, 0x00C213C0 415 B.
6. Tables: `TABLE_EDITS.tsv` (52 removals of bindings whose witness was respelled, 33 additions, 4 vftable slot bindings, 55 self
   lines; no line needed rewitnessing among the 52 census rows). `CALLEE_NAMES.tsv` gives the basis of every added binding whose
   target is not a staged row (21 lines). `DESCRIPTIVE.tsv` (action column). `EXPECTED_MOVES.tsv` for the tracker stage.
7. Grade the 16 rows of `HDR_AS_HEAD.txt` with strict leaf and plain headers, everything else strict; link one object per unit
   (any one of the 26 unit objects) with the other rows.

## Stated plainly

- **16 of the 29 edited landed rows are graded with plain headers, not strict** (`HDR_AS_HEAD.txt`): their landed text declares local
  classes and is HEADER_POLICY under strict headers at HEAD already. They pass strict leaf. Moving them onto the shared headers is what
  Codex's full rewrites do and what the merge rule declines.
- **Codex's respell units were not used** for the landed rows, except 0x00C21C20. The callers outside the window got binding-only edits
  in place of Codex's caller respells; their own renames remain for the naming pass.
- **22 landed tests are replaced by Codex's**: the 21 landed rows that become unit members (each thin row's test is Codex's unit test
  with that row's marker) and 0x00C21C20. All other landed tests are untouched.
- **The merge edits are not renames only.** Besides respelt declarations, calls and Leaf lines they add pointer casts where a respelt
  parameter type meets a local type (`(CPanel*)manager`, `(CSoundEventStats*)stats`, `(CSoundEventManager*)this`,
  `(CPhysicalPlayer*)slot`), the `virtual` keyword on three slot functions (0x00C21380 loses its explicit vptr member for the compiler's),
  a `return` in 0x00C213B0 (void -> long, same bytes), one opt-in define in 0x00C20A20 so it takes three holder methods from the shared
  header, and the twelve slot declarations in the constructor row. Every edited row is byte-identical in grade to HEAD.
- **vtgate2 could not run** (no RTTI in libpk). The slot check here is my own script. 8 of the 12 slots are checked against selves; the
  other 4 are bound from the slot itself, so they agree by construction.
- **The unit's vftable names four addresses that have no row** (0x00C20FD0, 0x00C20FE0, 0x00C20FF0, 0x00C21000). They are named in the
  tables and in DESCRIPTIVE.tsv but not reconstructed.
- The staged rows still disagree with each other at three addresses outside the window, exactly as they do at HEAD (gate table).

## Not done / limits

- The eight non-const `IsActive` callers and 0x00C12940 were not respelled (outside the window, see above).
- `IsAudible` and `GetGain` were kept although the position reading suggests better names.
- File renames (e.g. `CSoundEvent_GetLevel_00c20be0.cpp`, `CUnprovenStateObject00C20720_...`) were not staged.
- The relocation-reader patch was proven on 231 gradings (111 HEAD, 120 staged and census), not on the whole catalog.
- The four vftable slot functions 0x00C20FD0, 0x00C20FE0, 0x00C20FF0, 0x00C21000 are named but not authored as rows.
