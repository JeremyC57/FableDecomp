# Agent DEF38 (2026-12-07): the def lane after DEF37 (worktree wt_DEF38)

## Status (runs/, land_scripted format, land_check pre run by me: PASS after the claim check unless noted)
| run | rows | state |
|---|---|---|
| runs/sa | 3: CTCInventoryAbilities slot owners 0x005EE418 FrameUpdate, 0x005F3DC6 Copy (narrow), 0x005FA39C OnItemSelected (port) | READY (R38-1) |
| runs/sb | 7: NInventory::CTCInventoryBase slot owners 0x0057A230, 0x004E7D43, 0x004E7D4D, 0x005BC66F (ports), 0x005BFB01, 0x005BDC77, 0x005BF4ED (narrow) | READY (R38-1), `--release-t3 nf378`, relabel.tsv |
| runs/sm | 1: 0x005FAF10 vfunc_0 -> CTCInventoryMap::GetScreenName const (in-place rename) | READY, relabel.tsv |
| runs/mg | 22: F37-1 header fix (both PASS22 models' AddItemToInventory order) + every landed includer regraded (2 more T3-held includers regraded outside the run) | READY (R38-2) |
| runs/ov | 1: 0x008B3350 vector<CCombatAction>::_M_insert_overflow onto stlport/fable_containers.h (existing opt-ins, no header change) | READY |
| runs/mt | 12: the four CTCInventoryExperience map ctor chains (map / _Rb_tree / _Rb_tree_base) respelt to STLport (explicit instantiations) | READY, relabel.tsv |
| runs/ie2 | 1: 0x0057832D: the four maps typed (made-up member types retired), CBase slot 0 = GetScreenName const (the `v00` thunk gone) | READY after mt (R38-1) |
| held | 0x005792BF list ctor, 0x005F3CFE dtor, the primary bases of 0x004E7CC3 / 0x00606D20, campaign runs 4-5 | HELD.tsv |

## Landing order
sa, sb (`--release-t3 nf378`), sm, mg, ov, mt, then ie2 (its add lines equal mt's new selves; its moves are measured after mt). sa / sb /
sm / mg / ov are mutually independent. Relabels (sb, sm, mt: headerless `address class name`) after `pre`. HAND_TABLE_CHANGES (sa / sb / sm:
the 11 R37-1 slot lines, = self) are optional (R38-3). T3_PULL: sb's nf378 line. No DESCRIPTIVE_NAMES lines (every name is a PDB or std::
spelling); no HEADER_REQUESTS.

## Moves (EXPECTED_MOVES per run, each measured with trkrun against the worktree; mg + ov measured together: none)
sa 3, sb 7, sm 1 (agree_unverified / standin -> agree_pdb, three split_unknown -> split_fixable: outside stand-in binders, F38-2), mg 0,
ov 0, mt 12 (8 -> agree_std, 4 maps -> split_fixable), ie2 4 (the maps -> agree_pdb, measured after mt).

## Headers
Only runs/mg changes a header: engine/NInventory_CTCInventoryBase.h (in my set). Not add-only (R38-2): the overload pair is reordered in
the `_PASS22_DTOR` branch and in the `_ORIGINAL_COMPLETE_METHODS_PASS22` list; comments fixed; line count unchanged. hdrcheck2:
COMPLETE_METHODS_PASS22=DIFF, default + every other macro =same; preprocess compare of the 29 files defining either macro: DIFF x29 (all
regraded). Not in BRIEF_BEH46's set. stlport/fable_containers.h / fable_map.h, CWorld.h, CThingManager.h, CTCInventoryMap.h untouched.
The overlay copy matches the repo's current header base (checked after the BEH46 landing).

## Findings / recipe
- The 11 R37-1 slot owners: every new self equals the slot symbol the landed ctor objects emit (runs/*/evidence/SLOT_SPELLINGS.txt, from
  the def37 VTMI evidence). Where a callee's self is a stand-in, the narrow port keeps that binder spelling (through a bodiless declaration
  or the row-local model) instead of typing the call, so no address gets a second spelling.
- Virtual respell without a layout change: give the row-local base the virtual (CTCBase slot 9 / a declared virtual dtor) so the vfptr
  replaces an explicit `__vftable` word or sits at +0 where `this` is the base address (0x005EE418, 0x005BDC77).
- 0x005BFB01: the PDB `const std::vector<NInventory::CItem>&` parameter needs only `namespace NInventory { class CItem; }` plus the shared
  vector; the body reads it through the row-local CItemVector (unqualified CItem inside NInventory members resolves to NInventory::CItem:
  spell `::CItem`).
- F37-1 is wider than the dtor: `_ORIGINAL_COMPLETE_METHODS_PASS22` made the CTCInventoryMagic ctor 0x0072DB90 emit the same swap (F38-1).
- 0x008B3350: BEH45's missing piece was FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE_FASTCALL; with it plus the two OUTOFLINE_UNINIT opt-ins the
  shared header's overflow is the row-local object, relocations included.
- The SExpSpendUndo maps' constructors do not need the record complete: `struct SExpSpendUndo;` is enough for a member map whose
  constructor is an explicit-specialization declaration (engine/CTCInventoryExperience.h cannot be included next to a row-local class).
- land_scripted compares RESULTS `new` with the full graded symbol: a run of unchanged rows (mg) needs the full mangled self, not the
  catalog leaf (gen/fullsym.py).
- Post-rename census (gen/census.py, 116 candidate rows, the 23 new selves): one carrier, 0x009F0320 (two unreachable /O2 pick-any
  copies of the CCharString map chain: runs/mt/DEBT.tsv, R38-4); no carrier of the 11 slot-owner spellings.
- The four mt map() spellings are in FableWin.pdb (one PDB), like 0x00579842's; the tree / base spellings are by template structure.
- land_check holds a run row named by any T3 line, even an unrelated one; a header run's includers under T3 (mg: 0x004B1D30 nf303,
  0x005BF91A nf289) go in evidence only.

## Process disclosures
No git (the no-op shim only inside gen/trkrun.sh's PATH; land_check ran without it). Writes only under $A. Every grade, compile and
land_check polled $S/LANDING_IN_PROGRESS (BEH46's landing was waited out by gh.sh / cl1.sh); hdrcheck2, pk_all, vtmi and relsym ran
without polling (they only read objects and the worktree); hdrcheck2 creates its system-header stubs under $S/stubinc (outside my workspace). No pkill; I waited on my own PIDs only. I wrote one
scratch file under /tmp by mistake (a `grep > /tmp/x1` redirect) and removed it at once. Grade dirs and tracker sandboxes deleted at
hand-back; x/ keeps small probes.
