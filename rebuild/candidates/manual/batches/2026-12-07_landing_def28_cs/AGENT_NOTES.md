# Agent DEF28 (2026-12-07): the def lane after DEF27 (worktree wt_DEF28)

## Status
| hand-back | rows | state |
|---|---|---|
| runs/cs | scope 1: 16 of the 22 CList vftable CONFLICT slot owners ported onto engine/NUISystem_CList.h and respelt to their PDB names; 6 deletes; relabel x14 | **READY** (strict MATCH x11 + RM x5 PASS, no warning; relsym 0; pk gained 2 pick-any iterator copies symeq-identical to landed 0x0042B707; ppcheck same x16; land_check pre PASS after the claim check) |
| runs/cc | scope 1: CList(long) 0x0053B63E + CList(const CList&) 0x0053B717 ports, ??_G 0x0053CFA6, ??_E 0x0053CE87 / 0x0053CE8F; one unit; 2 add-only header opt-ins; 4 deletes + 1 add; relabel x4; **FLAGS.tsv /Gr x5** | **READY** (strict RM PASS x5; pk 0 NEQ with /Gr; hdrcheck2 =same; includers 589 rows 0 differing; MIVT by hand; land_check pre PASS after the claim check) |
| held | 0x0053CE97 / 0x0053CED4 (+ callee 0x0053CEAE), 0x00536C64 RestoreState; scopes 2-4 not attempted | HELD.tsv, RULINGS_NEEDED R28-1 |

## Landing order
cs, then cc (cc's EXPECTED_MOVES are measured after cs; they share no row, header or table line, but cc's MIVT note assumes cs). Both stop at
the claim check (coordinator adds the DEF28 claim line). For cc: run `pre` on the catalog flags, then set build_candidates.ps1
`CompilerFlags = '/O2 /Oy /W3 /Gr'` on its five rows (FLAGS.tsv, R27-1), relabel, land; the two header opt-ins (runs/cc/HEADERS,
HEADERS.diff) go in with cc.

## Headers
Changed (overlay $A/HEADERS = runs/cc/HEADERS): engine/NUISystem_CList.h (+FABLE_RETAIL_CLIST_COPY_CTOR) and
engine/NUISystem_CChangingStateComponent.h (+FABLE_RETAIL_CCHANGINGSTATECOMPONENT_COPY_CTOR; its sizeof assert pinned AT(49)). Both NUISystem
headers (DEF set since DEF25), not in BRIEF_BEH34's set (BEH33's + CTCInventoryItem.h / CTCStockItem.h). runs/cs uses no header change.

## Findings
- The CONFLICT owners were row-local models (`struct T`, padded classes, `CChangingStateComponent_<addr>`), so "respell" meant a port onto the
  shared header; every port compiled to retail on its first form except the CCountedPointer setters (below) and ScrollToLastChild (a named
  C2DVector local instead of a temporary fixes one fldz/fstp scheduling difference).
- vftable slot 158 is SetDefaultChild(long) and VC7.1 orders the two SetDefaultChild overloads itself: the header's declaration order is right.
- The CList constructor TU emits the three vftables, ??_G and both ??_E thunks byte-equal to retail (cmpfn), like ~CList's; it also emits the
  pick-any ~vector<map<..> > copy, which matches 0x0053CD46 only under /Gr (R27-1 again).
- ??_ECList@NUISystem@@WBI@AEPAXI@Z is in no PDB set (Ego_d's debug layout puts CActionParam at +0x20: WCA@); it is the compiler's spelling
  for the retail layout, landed the same way for CFrontEndList (0x0054DA60, no descriptive line). No descriptive line added.
- The setters 0x0053CE97 / 0x0053CED4: VC7.1 /Os never expands the header's `CCountedPointer& operator=` (tail jump to ??4); retail did, in size
  code. Held (R28-1).
- After cs + cc, ~CList's three vftables keep CONFLICT only at slots 154 / 155 / 160 (the held rows).
- Tool note: land_check pre must run WITHOUT the git shim on PATH (it reads HEAD with `git show`; with the shim every row reads
  "no unique HEAD path"). The shim is only for trk.py.

## Checks run (per run evidence/)
Strict grades (headers + leaf) new / HEAD; non-strict new; relsym; pk_all v HEAD (+ symeq for cs, catalog-flag pk for cc); MIVT by hand (cc);
cmpfn of ??_G / ??_E / ctor; ppcheck; hdrcheck2 + transitive includer preprocess compare (cc headers); EXPECTED_MOVES via gen/trkruns.sh after
relabel; orig/ and the used headers / table lines compared with /home/user/FableDecomp (equal); land_check pre (PASS after the claim check, re-run last on the final run dirs); EXPECTED_MOVES re-measured with the
derived slot lines applied (identical); main-repo equality of the 21 rows + 3 vftables in four tables, the deleted spellings and 8 headers (0 diffs).

## Process disclosures
No git (the shim only for trk.py). BEH34's landing marker appeared at 01:15: my symeq compile (cl1.sh) waited on it, but the cc /Gr regrade
already running finished during the landing, and hdrcheck2 and the tracker runs (no marker check) were started while it existed. All of
that read only the private worktree wt_DEF28 (unchanged by a landing); the final cs / cc regrade and land_check pre ran after the marker was gone. Wrote only under $A. Killed one process tree of my own (my first lcall.sh, started with the shim on PATH; it had already exited).
Evidence files hold address + mnemonic only.
