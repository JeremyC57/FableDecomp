# Agent DEF27 (2026-12-06/07): the def lane after DEF26 (worktree wt_DEF27)

## Status
| hand-back | rows | state |
|---|---|---|
| runs/lr | scope 1, the g_ListRegistry cascade as ONE unit (UNITS.tsv): ports 0x00536A30 CList::Die and 0x0053B7F0 ~CList onto the shared headers; respells 0x0053C8D0 std::find, 0x0053C7B9 list<CList*>::erase, 0x00535F38 __find<CList*>, 0x005357E0 ~_List_base<CCountedPointer<CAction>>, 0x0053CD46 ~vector<map<unsigned long,CUIState>>; 11 deletes + 4 adds; relabel x4; **FLAGS.tsv (/Gr x6)** | **READY pending R27-1 (catalog /Gr) and R27-2** (strict RM PASS x6 + MATCH x1 with /Gr; with catalog flags 0x0053CD46 DIFFERs; pk gained NEQ identical to landed 0x0042B707's copies; land_check pre PASS after the claim check) |
| runs/r4 | campaign run 4: 0x0047E07F ~CTCInGameMenu, R522-7 (g_frontEndNodeList -> GPreviousSelected) | **READY pending R27-3** (non-strict RM PASS as HEAD; pk 0 NEQ; land_check PASS after claim) |
| runs/r5 | campaign run 5: 0x0056BE00 CTCBoastUI::GlobalUpdate, 0x00625ED0 CTCQuickAccessMenu::GlobalUpdate, R522-7 (g_BoastList / g_QuickAccessList -> GPreviousSelected) | **READY pending R27-3** (non-strict RM PASS x2 as HEAD; pk gained NEQ identical to landed 0x00621C80's copy; land_check PASS after claim) |
| held | scope 3 (0x0062A180 and the CWorld rows) not attempted; CList ??_G / ??_E / ctor follow-ups | HELD.tsv |

## Landing order
**First: RULINGS_NEEDED R27-1 (CompilerFlags /Gr on runs/lr/FLAGS.tsv's six rows), R27-2, R27-3.** Then lr, r4, r5 (independent: no shared row, header or table line; each deletes a different 0x013B8A98 spelling). Before lr's
land_scripted: set build_candidates.ps1 `CompilerFlags = '/O2 /Oy /W3 /Gr'` on the six rows in runs/lr/FLAGS.tsv (land_scripted regrades
with the catalog flags; 0x0053CD46 DIFFERs without /Gr). EXPECTED_MOVES measured cumulatively lr -> r4 -> r5 (gen/trkruns.sh): lr 8 moves,
r4 / r5 none (0x013B8A98 keeps four other made-up spellings: campaign run 3 rest). With the by-hand derived slot pairs (runs/lr/HAND_TABLE_CHANGES_DERIVED.tsv) lr moves 30 (EXPECTED_MOVES_WITH_DERIVED.tsv); the witness tool (witness501s) reads HEAD sources from the repo, so the derivation is by hand from the strict objects' relocations and MIVT.txt.

## Headers
None changed (no overlay). Every opt-in used exists: NUISystem_CList.h (FABLE_RETAIL_CLIST, _PASS22_SLIDER_PROCESS_EVENT,
_QUICKACCESS_MAGIC_TEST_PASS27), NUISystem_CManager.h, NUISystem_CUIDef.h, CCountedPointer.h, stlport fable_containers.h / fable_algorithm.h.
No header outside my set was touched; CWorld.h (BEH lane) not needed (scope 3 not attempted).

## Findings
- **VC7.1 /Os chooses the ebp frame itself** for CList::Die / ~CList / std::find 0x0053C8D0 (`lea eax,[ebp+0Fh]` tag temporary): the landed
  HEAD rows' `#pragma optimize("y", off)` was not needed, and with it the TU's pick-any __find / erase / ~vector copies get frames that
  retail's FPO copies do not have. Without it every emitted copy that has a table address is EQ retail.
- **The cascade is wider than the HELD plan's list**: ~CList's TU emits the three CList vftables (197 slots); by-hand MI read
  (evidence/MIVT.txt): 22 slots CONFLICT with landed rows' made-up / wrong selves (QAE for UAE, ?Get@T@@, ?Set@T@@, CMulti_0053cfa6
  adjustors, ?CList_ScalarDeletingDestructor@@YI..). Listed in NAME_FIXES.tsv; the ~CComponent precedent (def21_cc) landed with its
  CONFLICTs listed the same way. FABLE_RETAIL_QUICKACCESS_MAGIC_TEST_PASS27 turns SaveState's slot into a SELF (CListState is a struct in
  both PDBs).
- **list<CCountedPointer<CAction>> destructor**: 0x005357E0 is a speed copy (`add esp,4`) called only from the /Os ~CList; retail has a
  second identical speed body 0x00535950 (unreferenced). Spelt ~_List_base (the /Os TU expands STLport's `~list() { }` and calls the base,
  NF239) and declared in ~CList's TU (STLP_LIST_BASE_OUTOFLINE) so no NEQ /Os copy is gained.
- **0x0053CD46's ~vector<map<..> > spelling is in FableWin** (STLport and Dinkumware mangle vector / map / less / allocator alike): one PDB
  set = proven, no descriptive line.
- gen/mkafter.py's relabel read was already header-free; gen/mkrun_payload.py now reads `// Flags:` into the payload `flags`.
- Race: run trkruns only after TABLE_CHANGES.tsv is final (first lr measurement predated it; re-measured).

## Checks run (per run evidence/)
Strict grades (headers + leaf) for lr, HEAD-equal strict HEADER_POLICY + non-strict RM for r4 / r5; grade with catalog flags (lr); relsym;
pk_all v HEAD with symeq of every gained NEQ; vtgate (+ vtgate2 on r4, by-hand MIVT for lr's MI vftables); ppcheck x3 runs;
STANDIN after relabel; ??_G / ??_E compare from the strict object; LEAF_DEFINED; main check against /home/user/FableDecomp (orig/, every
TABLE_CHANGES delete line, the binding / self lines at the run addresses, the eight headers used: all equal); land_check pre x3 (PASS after
the claim check). No header changed, so no hdrcheck2 / includer preprocess compare was needed.

## Process disclosures
No git (the shim only for trk.py's naming_status). Every grade / compile / land_check waited on LANDING_IN_PROGRESS (one landing happened
mid-session; my compile waited). Wrote only under $A. Killed one process of my own: a cl.exe (PID 21510) spinning on a bad relative /Fo path
from my first cl1.sh call (absolute paths since). Evidence files hold address + mnemonic only.
