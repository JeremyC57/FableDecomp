# Agent DEF48 (2026-12-07): the def lane after DEF47 (worktree wt_DEF48)

## Status
Two runs in `runs/`, land_scripted format: **sa (2 rows) is ready; st (1 row) is held on R48-1**:

| run | rows | what | state |
|---|---|---|---|
| sa | 2 | scope 1: 0x00453888 respelt to `??0CSpecialEffectsStringMap@@QAE@XZ` (FableWin, one PDB) and ported onto engine/CSpecialEffectsDef.h; 0x0045C8D3 Transfer<CSpecialEffectsStringMap> ported onto CSpecialEffectsDef.h + CPersistContext.h + CPersistTraits.h. Deletes two of the three map() binders and the three other made-up binders of 0x0045C8D3 | READY |
| st | 1 | scope 2 (nf334): 0x005D88FA respelt to `??_GCTCInventoryStats@@UAEPAXI@Z` (FableWin, one PDB) as the Option S thin row of the ctor 0x005CD2A6; T3 nf334 pulled; derived `??_E` slot line in HAND_TABLE_CHANGES | HELD pending R48-1 (breaks R52-1 as written) |

Held: 0x00454629 (+ 0x00454647, 0x0045C8C3) as `held/sm_b` (R48-2); the CActionParam family (scope 3) as `held/ap` (R48-3); scope 4 not
attempted (context).

Every ready row: RELOCATION_MATCH PASS non-strict and strict headers + strict leaf. No header changes in either ready run.

## Landing order
1. **sa** (independent): TABLE_CHANGES (5 deletes), relabel. No T3 line.
2. **st** (only if R48-1 allows it): pull T3 nf334 0x005D88FA (`runs/st/T3_PULL.tsv`); apply `HAND_TABLE_CHANGES.tsv` before post; relabel; post with
   `--rewitness-extra 005cd2a6`.

Net moves (`runs/EXPECTED_MOVES_ALL.tsv`): sa alone 3 (unconditional); st adds 1 only on R48-1; the DESCRIPTIVE_NAMES line for
0x0045C8D3 (not applied by any run) adds 0x0045C8D3 agree_unverified -> agree_descriptive when the coordinator applies it (measured with trk.py on
top of sa). Multi-target symbols: 1,169 before and after sa + st (runs/MULTI_TARGET_COUNT.txt). `trkrun.sh all sa st`: 4. 0x00453888 standin, 0x0045C95A split_fixable and 0x005D88FA
agree_unverified go to agree_pdb; 0x004533C5 goes split_pdb_multi -> split_fixable (F48-2: one made-up binder, 0x00454629's, remains).
Combined witness (both runs, EXTRA 005cd2a6): 5 of 5 table lines reproduced (1 through the slot), 0 missing pairs over 4 rows.

## Scope 1 (runs/sa, held/sm_b)
- 0x00453888 is the implicit ctor of the header's CSpecialEffectsStringMap: one unnamed-namespace `delete new CSpecialEffectsStringMap`
  under optimize("s") with FABLE_RETAIL_STLP_MAP + _MAP_CTOR_NOINLINE + _TREE_CTOR_DTOR_OUTOFLINE gives retail's 12 bytes, and every tree
  COMDAT it emits is EQ (6 EQ, 0 NEQ).
- 0x0045C8D3 on the headers matched first time, but a file-wide `optimize("y", off)` made two emitted COMDATs NEQ (`_Rb_tree(less, alloc)`
  0x004518B7, `_M_erase` 0x004507A1). Scoping y-off to the Transfer body only (`#pragma optimize("y", off)` before it, `("y", on)` after)
  keeps the body and makes every copy EQ. **Recipe: in a frame-pointer row that emits STLport COMDATs, scope y-off to the row's function.**
- TABLE_CHANGES are deletes only: each replacement spelling is already bound to the same target by another witness. The table then has no
  line witnessed by these rows; land_check's witness stage NOTEs that (NF526 A3), it does not fail.
- 0x00454629 on the header: the ctor body is retail's 26 bytes, but its TU emits `??_GCSpecialEffectsDef`, and vtgate2 needs it EQ to
  0x00454647. Retail's is /Os (`pop ecx`) with the implicit destructor expanded (0x00454647: `lea ecx,[esi+28h] ; call 0x004518E1 ;
  mov [esi],0x01230BA0 ; call 0x009FC550 ; test ; je ; push ; call 0x00BFE9BC ; pop ecx`). Tried: /Os pragma before or after the includes,
  /O2 (expands, but `add esp,4` and map() NEQ), user-declared `{ }` dtor, FABLE_FORCEINLINE dtor (expands but stores its own vptr first),
  /d2inlS20, /d2inlS39, /d2inlT200, `/Og-` + optimize("gs"), /O1. None. No landed header-based ??_G of this shape exists. Held (R48-2).
  vtgate2 also wants 0x0045C8C3's self respelt (slot 18; NAME_FIXES).

## Scope 2 (runs/st)
- The nf88 copy-ctor helper fails: CTCInventoryStats is not copyable (CTCBase : CBaseClassNonCopyable).
- The Option S thin row of the ctor gives the ??_G (stock vtmi GATE2 OK, bytes EQ 28). Its object is the ctor's object, so the pair fails a
  link (LNK2005 on the strong ctor), as the landed 0x0044F65A / 0x0044C108 pair does at HEAD; that pair landed 2026-11-24, before the
  R52-1 ruling, so it is no precedent under the rule. **st therefore breaks R52-1 as written and is held pending R48-1.**
- A constructing helper with a forced-inline ctor (probe) still emits the ctor COMDAT and fails the same link, so it was dropped.

## Scope 3 (held/ap)
- PDB spellings: `??_GCActionParam@NUISystem@@UAEPAXI@Z` and `??_GCActionParamState@NUISystem@@UAEPAXI@Z` (Ego_d carved, one PDB),
  `??_GCActionParamULONG@NUISystem@@UAEPAXI@Z` and `??_GCActionParamSLONG@NUISystem@@UAEPAXI@Z` (FableWin, one PDB); classes by the vftable
  slots (landing def47_ab DERIVED_skipped.tsv): 0x0041C88F base, 0x0041C8C5 ULONG, 0x0047CE87 State, 0x0047CEBD SLONG. All four retail bodies
  are the same 29 bytes (one CActionParam vftable store, then delete).
- Probes on the shared headers match retail: SLONG (with FABLE_RETAIL_CACTIONPARAMSLONG_INLINE_DTOR_PASS27) instruction for instruction
  with its relocations; the base CActionParam probe by mnemonic sequence only (not byte-compared). ULONG / State need
  the twin opt-ins drafted in held/ap/HEADERS (static asserts pinned at 21).
- Blocker: 69 landed objects define these spellings; with the four addresses bound, 113 copies would read NEQ (R41-1). None of the four
  spellings is bound today, so all are NOADDR at HEAD: the NEQs are new. Their causes were not measured. R48-3.

## Header-set check
- Ready runs: no header changed.
- Held drafts: engine/CSpecialEffectsDef.h (DEF set) and engine/NUISystem_CActionParamULONG.h / _State.h. The two NUISystem headers are not in
  BRIEF_BEH55's set (BEH54's plus CMapInfo, CRegion, CWorldMap, CDefinitionManager, CDiskFileWin32, CCompressorZlib; BEH families
  CAIStateGroup*, NCreatureMode*, CTCCreatureModeManager*, NScript*, CScript*, CThing*). hdrcheck2 not run on them (held).

## Gates run (per run README)
Strict grades; relsym; ppcheck; pk_all vs HEAD plus `--addrs` simulation of the run's tables; vtgate2 / stock vtmi (st); the R41-1 census
(sa: 98 sources, st: 138); R52-1 links both orders; tracker (trkrun); witness simulation; stock land_check pre (stops at the missing
DEF48 claim line) and lcrest PASS (st with REL=nf334).

## Process disclosures
- **git:** none. The no-op shim was on PATH only inside trkrun.sh (naming_status). land_check ran without it.
- **Writes:** only under $A.
- **Landing marker:** polled by cl1.sh, grade_run2, gates.sh, lnk.sh, wit*.sh, census2 (per row), mkrun and lcall. One probe compile
  (x/e1) waited on the marker inside cl1.sh until its own `timeout 400` ended it; I re-ran it after the marker cleared. Not polled: pk_all /
  vtmi / vtgate2 reads of existing objects, objdump and the read-only scans.
- **Processes:** no pkill; no kill was needed. No background job is running.
- **Patched gates:** none for the ready runs. The witness stage is the F47-2 simulation copy (F48-1).
- **Evidence:** address + mnemonic only.
