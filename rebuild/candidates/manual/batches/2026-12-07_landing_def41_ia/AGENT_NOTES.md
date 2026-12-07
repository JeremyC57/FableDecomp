# Agent DEF41 (2026-12-07): the def lane after DEF40 (worktree wt_DEF41)

## Status (runs/, land_scripted format; land_check pre run on each: PASS after the claim check, ia / vg with their T3 release)
| run | rows | what | state |
|---|---|---|---|
| runs/ia | 4 | vector<NInventory::CItem>::operator= 0x005C1F42 ported onto fable_containers.h (Ego_r + FableWin self), its callers 0x006255B0 (CCategory::operator=, onto CCategory.h) and 0x005BFB96 (R40-1 stand-in dropped), and 0x00625820 (`__copy<CCategory*>`, which retires T3 nf374's 0x006255B0 line) | READY; T3_PULL nf374; 7 deletes + 3 adds; relabel |
| runs/va | 3 | vector<pair<long, CDefPointer<const CHeroAbilityDef> > >::operator= 0x005FA1BA (allocator form, Ego_r + FableWin), _M_clear 0x005FA018 (with the `__destroy_aux` binder), _M_allocate_and_copy 0x005F9A3C (member template) | READY; 3 deletes + 2 adds; relabel |
| runs/vb | 1 | 0x005C281C (nf303's "CTCMapwho OnDie row") respelt to CCountedPointer<vector<NInventory::CItem> >::DeleteData (Ego_r + FableWin) | READY; 1 delete; relabel |
| runs/vg | 1 | 0x005C1F03 (nf303's key) respelt to FableWin's ??_G of vector<NInventory::CItem> (one PDB) | strict RM PASS; HELD by nf303 (R41-1) |
| held | | the five ??1CItemVector emitters, R40-3, scopes 2-5 | HELD.tsv |

All nine rows grade RELOCATION_MATCH PASS under strict headers + strict leaf: full ports, none narrow (no row fails strict headers at all).

## Landing order
1. ia: pull T3 nf374's 0x006255B0 line (ia/T3_PULL.tsv) before `pre`. Land ia whole: a partial land leaves 0x006255B0 or 0x005BFB96 calling the
   deleted `??4CItemVector@@`.
2. va, vb: independent of each other and of ia (no shared row, no header change).
3. vg after ruling R41-1 (re-key nf303), else with the last ??1CItemVector emitter port.
Relabels (ia, va, vb, vg; headerless) after `pre`. No HAND_TABLE_CHANGES (every table line is witnessed inside its run). No header changes, so
no HEADERS/ and no HEADER_REQUESTS. No DESCRIPTIVE_NAMES: the new selves are PDB spellings (005c1f42, 005fa1ba, 005c281c: Ego_r + FableWin;
005c1f03: FableWin, one PDB) or STLport instances (00625820, 005fa018, 005f9a3c). vg's internal helper `EmitItemVectorDeletingDestructor`
(anonymous namespace) names no retail address (the 0x005C1390 precedent's helper has no descriptive line either).

## Moves (trkrun per run and all four together: runs/EXPECTED_MOVES_ALL.tsv, 10 net; runs/TRACKER_MOVES_ALL4.txt)
ia 4 (0x005C1F42 agree_unverified -> agree_pdb, 0x006255B0 split_fixable -> agree_pdb, 0x00625820 split_unknown -> agree_std, and the callee
0x005C144A split_unknown -> agree_std), va 4 (0x005FA1BA split_unknown -> split_fixable: 0x005F3DC6's made-up binder stays; 0x005FA018 /
0x005F9A3C and the callee 0x005F9A7D split_unknown -> agree_std), vb 1, vg 1. The combined run gives exactly the sum. Without vg (held, R41-1) the net is 9 moves (0x005C1F03 stays standin).

## Gates (per run, evidence/)
- relsym: 0 problems except ia's one: the STLport `??$_M_allocate_and_copy@...` call of 0x005C1F42 is 0x005C144A's landed self but not yet a
  table line; ia's add line binds it (clears at land).
- pk_all v HEAD: no new NEQ anywhere; 0x005C1F42 goes from 1 NEQ to 0 (3 EQ). vtgate: no vftables in any object. ppcheck same x9.
- Carrier census (runs/CENSUS_ALL.txt): 768 landed rows in three lists (direct and transitive includers of NInventory_CTCInventoryBase.h /
  CCategory.h / CTCInventoryAbilities.h / CTCInventoryQuests.h or naming CCategory / CHeroAbilityDef, plus 50 rows naming NInventory + CItem
  outside those), 0 CLFAIL. `??$__copy@PAVCCategory@...`: carriers 0x00621A20 / 0x00621C80 / 0x00621720, all symeq-identical to ia's leaf.
  DeleteData: carriers 0x005C29CE / 0x005BF9E3, both already NEQ at 0x005C281C at HEAD (FLAGS F41-1, pre-existing). ??_G vector<CItem>:
  vb's copy identical to vg's leaf; 0x005BF9E3's 16-instruction copy becomes NEQ when vg lands (FLAGS F41-2, R41-1). No carrier for the
  vector operator= / _M_clear / _M_allocate_and_copy selves.
- land_check pre (claim stage) + lcrest on all four; ia with REL=nf374, vg with REL=nf303 (evidence/land_check_rest_release_*.txt).

## Findings / recipe
- **STLport vector::operator= with every helper out of line** (retail's vector<NInventory::CItem> / vector<pair<...>> TUs): FABLE_RETAIL_STLP_VECTOR_C +
  _VECTOR_ALLOCATE_COPY_DECL + _VECTOR_CLEAR_DECL + _COPY_NOINLINE (random-access `__copy`, fastcall) + _DESTROY_AUX_FASTCALL_DECL +
  _DESTROY_DISPATCH_FORCEINLINE + FABLE_STLP_OUTOFLINE_UNINIT_COPY, `#pragma optimize("s", on)`. Matched first try on both; no `optimize("y", off)`.
- `_M_allocate_and_copy` is a member template in STLport 4.6 (`??$_M_allocate_and_copy@...`); a landed non-template self (0x005F9A3C) must be
  respelt in the same run as any operator= port that calls it.
- CCountedPointer<T>::DeleteData rows (the stored deleter) come out of engine/CCountedPointer.h directly; when T's dtor is a landed out-of-line row,
  an explicit-specialization declaration of the dtor keeps the call. The TU also emits a pick-any ??_G of T.
- A non-virtual class's ??_G (here vector<NInventory::CItem>) is emitted by an explicit `p->~T()` in an internal helper (0x005C1390 precedent).
- A T3 line keyed on a callee's binder (nf374 at 0x006255B0, binder 0x00625820) can be retired by porting the binder in the same run.
- Callee selves missing from self_symbols.tsv (0x005C144A, 0x005C132C): read the row's `// Leaf:`; relsym does not see them, so add table lines.

## Not done (context): see HELD.tsv
The five ??1CItemVector emitters (each needs 0x005BFA69 or other T3-keyed callees first), nf308 primary bases, the narrow rows' full ports, campaign
runs 4-5, 0x0062A180 + CWorld rows. 0x0057A28B (R40-3): no new form tried.

## Process disclosures
No git (the no-op shim only on trkrun.sh / trk.py's PATH; land_check ran without it). Writes only under $A. Every grade, compile, gate, census and
land_check call ran behind the LANDING_IN_PROGRESS poll (the scripts poll; I checked the flag directly once, absent). Did not poll (all read-only):
clang -E ppcheck, symeq, llvm-nm, objdump compares, the two vtgate.py passes over the new objects, the direct pk_all calls on 00625820 and on the
third-census objects. No pkill; background jobs (grades, trackers, census, lcall) were waited on by PID and all
exited. Grade dirs (runwork lvw_*), census objects, lc work dirs, tracker sandboxes, probe objects and the vtgate name cache deleted at hand-back;
x/ keeps small probe sources and logs.
