# Agent DEF42 (2026-12-07): the def lane after DEF41 (worktree wt_DEF42)

## Status
All four runs are in `runs/`, in land_scripted format. I ran the stock `land_check pre` on each: hb and tc stop only at the coordinator's
DEF42 claim line, and `lcrest` gives the rest of pre (PASS). **Stock pre also holds tq on T3 nf416 and vg on T3 nf303.** Their PASS comes
from `lcrest` with `REL=` (the release simulation), so it is conditional on the coordinator pulling nf416 (tq) and re-keying nf303 (R42-1, vg).

| run | rows | what | state |
|---|---|---|---|
| runs/hb | 0 | Scope 1, header only: `stlport/fable_containers.h` `FABLE_RETAIL_STLP_MEM_FUN1_PTR` (STLport 4.6 `mem_fun1_t` + one-argument `mem_fun`) and `FABLE_RETAIL_STLP_BIND2ND` (`binder2nd` / `bind2nd`, by including the existing STLport-original `stlport/member_binders.h`), for the BEH lane's 0x00525CD0 | READY. hdrcheck2 `default=same` + 255 `=same`; includer compare 24,969 same, 0 DIFF; lcrest PASS |
| runs/tc | 2 | Scope 2: the 0x005BF9E3 TU (InitialActivate, a full port onto NInventory_CTCInventoryBase.h) and the 0x005C29CE TU (Reset, onto the shared CItem / vector). Their pick-any `~vector` / DeleteData / ReleaseData / `??_G` copies of `vector<NInventory::CItem>` now match retail or vg's leaf (F40-1, F41-1, F41-2) | READY. Strict RM PASS x2; lcrest PASS; no T3 line |
| runs/tq | 1 | Scope 2: the 0x00621A20 TU (one `~vector` explicit-specialization line) drops its three NEQ copies (F40-1 and the T3 nf416 debt) | READY with **T3_PULL nf416** (line 2925, verbatim). Strict RM PASS; lcrest with REL=nf416 PASS |
| runs/vg | 1 | DEF41's held `??_G` of `vector<NInventory::CItem>` at 0x005C1F03 (FableWin, one PDB), re-gated here after tc | strict RM PASS. **Held on nf303 until ruling R42-1** (re-key onto 0x005BFAC6). lcrest with REL=nf303 PASS, conditional on the re-key |

## Landing order
1. **hb** (independent). Copy `HEADERS/stlport/fable_containers.h`. It has no rows, so there are no orig/ files, payload entries or table lines.
2. **tc**. Its tables are empty and it has no relabel.
3. **tq**, after pulling T3 nf416's line 2925 (`runs/tq/T3_PULL.tsv`, no header line) and before `pre`. tq is independent of tc and vg; it was split
   out so that a refused pull holds only 0x00621A20.
4. **vg**, after tc and after R42-1 re-keys nf303:
   - Replace line 851 (`runs/vg/T3_REKEY_OLD.tsv`) with `runs/vg/T3_REKEY_NEW.tsv`.
   - Then `pre`.
   - Then the relabel (headerless) and the one TABLE_CHANGES delete.
   - **Never land vg before tc:** 0x005BF9E3's HEAD copy would read NEQ (F41-2).

No HAND_TABLE_CHANGES: no run has a table line witnessed outside it. No DESCRIPTIVE_NAMES: there are no new selves, and vg's self is FableWin's.
vg's internal helper names no retail address, as DEF41 noted. No NAME_FIXES and no HEADER_REQUESTS.

## Moves
`runs/EXPECTED_MOVES_ALL.tsv` lists 1 net move: 0x005C1F03 standin -> agree_pdb (vg). tc, tq and hb move nothing.
- trkrun per run: tc 0, tq 0.
- tc then vg: exactly the one move.
- tc, tq and vg together: exactly the one move (`runs/TRACKER_MOVES_ALL.txt`).

## Scope 1: what the BEH lane should define (runs/hb/README.md)
For 0x00525CD0 CThingManager::OnLevelsUnload, define:
- `FABLE_RETAIL_STLP_MEM_FUN_PTR` (the existing zero-argument `mem_fun_t`);
- `FABLE_RETAIL_STLP_MEM_FUN1_PTR` (new);
- `FABLE_RETAIL_STLP_BIND2ND` (new);
- `FABLE_RETAIL_STLP_FOR_EACH_BODY` (fable_algorithm.h, the inline `for_each`).

Then include `stlport/fable_containers.h` and `stlport/fable_algorithm.h`, and use `std::for_each` / `std::mem_fun` / `std::bind2nd`.

Probe (x/p_mf1; I ported no BEH row): the landed row with only its row-local functor templates swapped for these.
- It compiles to retail's 69 instructions.
- Its gained `for_each<CThing**, binder2nd<mem_fun1_t<void,CThing,bool> > >` copy reads EQ at 0x00528720.

Header-set check:
- fable_containers.h is the def lane's (BRIEF_BEH50 routes the request here).
- member_binders.h is only included, not edited. It is in neither lane's named set.
- No other header changed.
- `binder2nd` stays defined once whichever header a TU includes first, because the tail include is guarded.
- `mem_fun1_t` is the plain STLport text: no FABLE_FASTCALL. A FABLE_FASTCALL attempt failed, because `rebuild_abi.h` is not always included
  at that point. FableWin's `YI` spelling is the /Gr default. Retail inlines the call, so a non-/Gr row's copy is only a NOADDR `YA` pick-any.

## Scope 2: findings / recipe
- **CCountedPointer<T>::Reset(0) carries its deleter's whole chain into the TU.** The deleter is DeleteData; it pulls in `??_G` of T, and
  through that `~T`. When `~T` is a landed out-of-line row (here `~vector<NInventory::CItem>` 0x005C1E30), declare it as an explicit
  specialization: `namespace std { template<> vector<X>::~vector(); }`. The pick-any copies then match retail (DeleteData 10 instructions,
  `??_G` 11) and the TU defines no `~vector` copy. Same fix in 0x00621A20 (no Reset there; the `~CCategory` path).
- **0x005BF9E3's full port is the OnSerialise 0x005BFD5E macro set**, with RELEASEDATA_DECL_ONLY for the inline `Reset(0)`:
  - PASS22 complete methods, SERIALISED_PASS27, PDEF + GETPDEF_INLINE, CDEFSTRINGTABLE / CRESOURCELIST / CDEFINITIONMANAGER, and
    fable_string.h + CGameDefinitionManager.h.
  - Without PDEF + GETPDEF_INLINE, the complete class needs CDefPointer. Without CRESOURCELIST / CDEFSTRINGTABLE, CDefinitionManager.h's
    size assert fails.
- **0x005C29CE needs `FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA`.** It is retail's ReleaseData, with Data zeroed before Info; the default text
  zeroes Info first, and that was HEAD's NEQ.
- **A truncated `// Leaf:` prefix fails strict leaf** (LEAF_MISMATCH), as 0x005C29CE did at HEAD. The full self spelling fixes it, and the
  self is unchanged.
- **T3 nf416 (0x00621A20) was keyed on exactly the `??_GCItem` / `__destroy_aux<CItem*>` copies** that the `~vector` declaration removes.
  The line said "no CItem model fixes it without changing the TU mode"; the fix is to not emit the copies at all.

## Census (R41-1; runs/vg/evidence/CENSUS.txt)
The census covered 1,703 landed rows with 0 CLFAIL: every source naming CItem, and every source including a header that names CItem,
directly or transitively.

It looked for nine symbols:
- the `~vector`, DeleteData, `??_G` and ReleaseData of `vector<NInventory::CItem>`;
- `??_GCItem`;
- `__destroy_aux<CItem*>`;
- the three `vector<CCharString>` twins.

Results:
- **`??_G vector<CItem>`** (vg's self): carried by 0x005BF9E3 (tc's copy, symeq-identical), 0x005C29CE (tc's copy, identical) and
  0x005C281C (identical). HEAD's 16-instruction 0x005BF9E3 copy is the only one that differs, and tc replaces it.
- **DeleteData:** all copies are identical to the self after tc.
- **The other carriers** (0x005BF91A, 0x005BF969, 0x005C1ECC, 0x005C07E4) read EQ for these symbols. One unrelated pre-existing NEQ was found:
  F42-2.

## Scope 3 and later: not done (context); HELD.tsv
- **The five `??1CItemVector` emitters.** I mapped the closed callee chain for the first two: 0x005C2996 push_back, then 0x005BF9B5
  (CCategory, Ego_r + FableWin QBE), then 0x005BFA69 (Ego_r + FableWin **IBE**, protected const, not QBE), then 0x005BFAC6 / 0x005BFC90. No
  T3 line keys that chain.
- **After R42-1, nf303 is keyed on 0x005BFAC6.** The emitter run must re-key it onto the next unported emitter, or pull it with the last one.
- **Not attempted:** DEF41's other NAME_FIXES, R40-3, nf308, the narrow ports, campaign runs 4-5, and the CWorld rows.

## Process disclosures
- **git:** none. The no-op shim was on PATH only for trkrun.sh / trk.py. land_check (pre and lcrest) ran without it.
- **Writes:** only under $A.
- **LANDING_IN_PROGRESS polling:**
  - Polled: every grade (grade_run2.sh), cl compile (cl1.sh), the census (per row), land_check / lcrest, gates.sh (pk_all + relsym) and
    hdrcheck2.
  - Not polled, all early probes: the direct pk_all calls on x/h_* (the three HEAD objects), x/p_mf1, x/p_ia1, x/p_rs1 and x/p_qc1. The flag
    was absent at every check I made.
  - Not polled, read-only: the includer compares (clang -E), symeq, llvm-nm, objdump, and the pk_all calls on census objects. The census pk
    loop did poll.
  - Not polled, rerun of a polled call: the second vtgate2 call on 0x00621A20 (with W exported, after the first failed on a missing W) and the
    final hb land_check pre + lcrest rerun. The flag was absent just before both.
- **Table witnesses:** every reloc_bindings line witnessed by 0x005BF9E3 / 0x005C29CE / 0x00621A20 is still a relocation of its new object
  (6 lines, 0 lost), so tc / tq need no rewitness or delete (runs/vg/evidence/CENSUS.txt).
- **Processes:** no pkill. Background jobs (the includer compare, grades, census, trackers, lcall) were waited on by PID and have all
  exited.
- **Cleanup at hand-back:** grade dirs, census objects, lc work dirs and tracker sandboxes deleted. x/ keeps the probe sources and small logs.
