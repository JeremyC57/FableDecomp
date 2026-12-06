# Landing DEF22 (2026-12-06): er (/Os vector erase owner), fd (CViewport::FakeChildDying), fa (FindAllChildren / OfType); us held

| record | rows | kind |
|---|---|---|
| this (er) | 0x00485468 made-up `vector<void*>::erase` -> STLport `?erase@?$vector@PAVCComponent@NUISystem@@...` (explicit instantiation from fable_containers.h, `FABLE_RETAIL_STLP_COPY_TRIVIAL_OUTOFLINE`, /Os, 35 bytes = retail; all 5 retail callers type `vector<CComponent*>`) | respell |
| `..._def22_fd` | 0x0054E980 `?FakeChildDying@CViewport@NUISystem@@UAEXPAVCComponent@2@@Z` (slot 89), DEF19's held port; relabel | port |
| `..._def22_fa` | 0x00530F30 FindAllChildren, 0x00531000 FindAllChildrenOfType, DEF19's held ports | port x2 |

Coordinator checks: no header changed. land_check pre PASS x3; land 1 + 1 + 2, 0 held. pk: er 0 NEQ; fd and fa FAIL only on the copies their
DEBT.tsv lists (DEF19 rulings 2-3, by the /Os-owner recipe of landing_def20_cp): fa's STLport `list<CComponent*>` push_back (45 v 26) and
insert (53 v 37), not leaf-called, owners 0x0042B6B8 / 0x0042AB8A, already emitted byte-identical by landed 0x0042BEAD; fd's gained
`vector<CComponent*>::erase` (42 v 35, owner er) and the leaf-called `__find` (112 v 100), which is not gained (HEAD's 0x0054E980 and landed
0x00541120 emit the identical copy; owner 0x00535FE4 landed, MATCH). Each run has the retail-order VC7.1 link that keeps the owners' copies
(evidence/LINK.txt). Witness OK x3; er first failed its control on `?__copy_trivial@@YIPAXPBX0PAX@Z` -> 0x00405BA0 (witness 0x00485468, the
only one), stale now that the row calls the already-bound `?__copy_trivial@std@@YIPAXPBX0PAX@Z`; deleted by hand (HAND_TABLE_CHANGES_applied).
Hand step: the 0x0054E980 descriptive_names line (`?RemoveChild@CScrollingViewport...`, one-source) deleted (the address now carries its PDB
spelling; `..._def22_fd/descriptive_names_removed.tsv`). Tracker exactly the 4 expected moves (agree_pdb 33,618, agree_std 5,473).

## Rulings on RULINGS_NEEDED.tsv
1. **us held: port CList::Update 0x005367F3 onto NUISystem_CList.h first.** Adding an empty CChangingStateComponent layer to its row-local model
   changes the class shape, so under R522-7 it is a port, not a binder respell, and a new landing does not keep a strict HEADER_POLICY grade.
   NUISystem_CList.h already carries CList::ChangePosition (landing_def20_cp). Then us lands as one unit with it (0x0052C7E0, 0x0054BA20, the
   three deletes and the 0x00531EC0 slot line).
2. **Yes: move 0x0047E196 SaveGame's strong row-local `vector<CComponent*>::erase` onto the shared STLport vector.** A duplicate-symbol link
   error is a defect in the landed build, whatever the grade says (`PRIORITY def23`).

Worktree HEAD at hand-back d070efc448; landed on 061edc849f.
