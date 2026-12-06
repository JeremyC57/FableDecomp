# Agent DEF22 (2026-12-06): the def lane after DEF21 (worktree wt_DEF22, HEAD d070efc448)

## Status
| hand-back | rows | state |
|---|---|---|
| runs/er | 0x00485468 owner respell: stand-in vector<void*>::erase -> STLport `vector<NUISystem::CComponent*>::erase` (/Os, 35 bytes = retail, pk 0 NEQ) | **READY** (first) |
| runs/fa | DEF19's held 0x00530F30 FindAllChildren / 0x00531000 FindAllChildrenOfType (slots 5 / 6), ruling 2 met (both gained copies already emitted identical by landed 0x0042BEAD) + R-LINKORDER-1 record, DEBT.tsv 2 | **READY** (independent) |
| runs/fd | DEF19's held 0x0054E980 CViewport::FakeChildDying (slot 89), R-LINKORDER-1 record, DEBT.tsv 2 | **READY after runs/er** |
| runs/us | 0x0052C7E0 CChangingStateComponent::Update ported onto NUISystem_CChangingStateComponent.h (strict RM PASS, QAE -> UAE) + binder respells of 0x005367F3 CList::Update / 0x0054BA20 CSlider::Update; TABLE_CHANGES 3 deletes | **HELD for RULINGS_NEEDED line 1** (all measured) |
| not attempted | 0x00531BA0 AddPositionChild (682-byte port); 0x0042B72B with 0x0042AC52's binder; 0x0053CB7F binder onto 0x0042B755; 0x0043F230; 0x0067CF40; campaign run 3; Ego_d default path in NUISystem_CScrollingViewport.h; 0x0062A180 | context (HELD.tsv) |

## Landing order
1. runs/er. 2. runs/fd (its erase copy's owner is er). 3. runs/fa any time. 4. runs/us after the ruling (both TABLE_CHANGES deletes witnessed
in the run). EXPECTED_MOVES measured cumulatively in that order (gen/mkafter.py + gen/trk.py + gen/moves.py; relabel.tsv applied to the
catalog copy): er 0x00485468 split_unknown -> agree_std; fa 0x00530F30 / 0x00531000 agree_unverified -> agree_pdb; fd 0x0054E980
agree_descriptive -> agree_pdb; us 0x00531EC0 split_fixable -> agree_pdb, 0x0052C7E0 split_pdb_multi -> agree_pdb, 0x0054BA20
agree_unverified -> agree_pdb. Derived slot lines (gen/slotx.py over the landed header-model vftable emitters 0x005334A0, 0x0052CCA0,
0x0054EA60, 0x0053E950, 0x0054C050): every slot naming a new self is SELF after the runs (CONFLICT at HEAD); one NEW line,
?Update@CComponent@NUISystem@@UAEXM@Z -> 0x00531EC0 witness 0x005334A0, is runs/us's HAND_TABLE_CHANGES add (moves unchanged with it).
Retail call scans for every touched target: evidence/retail_calls.txt per run; us's 22 caller/self rows re-graded in a post-land sandbox: 22 PASS.

## T3 lines ported
None (land_check pre stops only at the claim line for er / fa / fd; the per-row holds stage reports no T3 line, live lock or open claim).

## Headers
No header changed by any run (HEADERS/ empty; hdrcheck2 not applicable; ppcheck `same` for every row and test: worktree include tree =
repo include tree for these TUs).

## What DEF22 learned
- **Ruling 2's "already NEQ in a landed object" is measurable with symeq over a census.** For list<CComponent*> push_back / insert the
  landed 0x0042BEAD (CTCInventoryWeapons::AddComponentToAvailableWeaponsEntries, the push_back binding witness) emits both /O2 copies
  identical (catalog flags via recheck), push_back even leaf-referenced. The clang gate rejects some landed rows cl compiles: re-run
  CLANGFAIL census rows with NOGATE=1 (gen/nogate.sh), they all compiled.
- **A held row's "gained" leaf-called NEQ may already be in HEAD.** 0x0054E980's HEAD (row-local model) already emits the same
  112-byte `__find` copy (symeq b7fdac34b952), leaf-referenced (HEAD pk NEQ 1); ruling 3's premise did not hold. Compare HEAD's pk first.
- **An owner whose landed self is a stand-in does not define the bound symbol**, so the link-order record cannot pick it: 0x00485468's
  vector<void*> self made the retail-order link keep 0x0053B321's 43-byte NEQ copy. Respell the owner first (runs/er), then re-link.
- **Strong row-local member definitions break COMDAT selection**: 0x0047E196 defines vector<CComponent*>::erase out of class without
  `inline` (strong), so any link with another definer fails LNK2005 (pre-existing; RULINGS_NEEDED line 2).
- **gen/kept.py stops at the first `ret`**; for multi-exit bodies take the span from t.map (gen/mapsz.py: next symbol - this symbol).
- gen/cl1.sh cds into the worktree, so pass absolute paths: a relative source path left cl spinning once (not isolated further).
- **NUISystem_CComponent.h is the retail layout (Ego_r offsets + 8 from Name on).** 0x0052C7E0's old model named its +0x90 / +0x4C /
  +0x74 stores by Ego_r offsets (TargetColour / InitialPosition / InitialZoom); under the header they are ParentColour / ParentPosition /
  ParentZoom (the port matches all 40 instructions). cmpfull.sh masks `,0x0` immediates: compare full disassembly when stores of 0 matter.
- A wrong table line from a row-local model (here ?Update@CComponent@NUISystem@@UAEXM@Z -> 0x0052C7E0, witness 0x005367F3) surfaces as
  RELOC_CONFLICT only when a correct caller lands; respell the stand-in emitter in the same run and delete the line.

## Follow-ups
- 0x00405BA0: self `?Std_Move_Backward@@YIPAXPAX00@Z` is made up; reloc_bindings binds `?__copy_trivial@std@@YIPAXPBX0PAX@Z` there
  (witness 0x00485B6C) and fable_containers.h cites Ego_r / FableWin, but the name-set files did not grep it (one source found): not filed.
- Full ports of 0x005367F3 (NUISystem_CList.h) and 0x0054BA20 (NUISystem_CSlider.h) retire their row-local models (strict HEADER_POLICY).
- 0x0047E196's strong erase (RULINGS_NEEDED line 2).

## Process
No git (no-op shim for naming_status); wrote only under $A; every compile / grade / land_check waited on LANDING_IN_PROGRESS (gen scripts
loop on it; a landing ran during runs/us and mkrun waited it out). Read-only exceptions run while no landing was in progress: pk_all,
symeq, relsym, trk.py, link.exe experiments. Killed one PID, my own spinning cl (x/er/o1). One temp file (a link log) went to my session scratchpad
/tmp/claude-0/s/925506524995/scratchpad by mistake; its content was moved into runs/fd/evidence/LINK.txt and the file removed. Background jobs were mine.
