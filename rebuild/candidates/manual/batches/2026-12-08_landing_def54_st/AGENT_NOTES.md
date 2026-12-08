# Agent DEF54 (2026-12-08): naming lane after DEF53 (worktree wt_DEF54)

## Status
Runs in `runs/` (land_scripted format: README.md, rows.txt, rows/, orig/, head/payload.json, RESULTS.tsv `ACCEPT`, SELF_SYMBOLS.tsv,
EXPECTED_MOVES.tsv, evidence/; st / ct also HEADERS/ (the same two add-only headers), ct TABLE_CHANGES.tsv, bb tests/). Shared:
runs/RETAIL_DISCARDED.tsv (= ./RETAIL_DISCARDED.tsv), runs/EXPECTED_MOVES_ALL.tsv, runs/binding_census/.

| run | rows | what | moves | lands |
|---|---|---|---|---|
| st | 4 | the String binding (DEF53 held/str, Q53-3): 0x0054DB10 self_symbols insert + port onto engine/NUISystem_CActionParamString.h; 0x0055FEC0 / 0x0055B040 / 0x0054DF50 String copies -> retail's /O2 body; engine/NUISystem_CClickable.h add-only opt-in | 0 | yes |
| ct | 1 | 0x0054DAE0 respelt to ??0CActionParamString@NUISystem@@QAE@AAVCWideString@@@Z (two PDBs), port onto the String header (INLINE_CTOR + INLINE_DTOR, pick-any COMDAT); TABLE_CHANGES delete of ??_7CActionParamString@@6B@ 01249520 | 2 | after st |
| bb | 1 | the base binding, last: 0x0041C88F respelt to ??_GCActionParam@NUISystem@@UAEPAXI@Z (Ego_d, one PDB); 23 /O2 copies on RETAIL_DISCARDED; TABLE_CHANGES delete of ??_7CActionParam@@6B@ 0122f83c | 2 | after st + ct |

**Landing order:** st -> ct -> bb. ct needs st's header opt-ins (it defines INLINE_DTOR) and st's binding for its String copy; bb's
exemption chains for 5 copies run through String copies that are EQ only once st is bound, and includes ct's object. Tracker (all three
stacked, x/trk_stctbb): exactly 4 moves (runs/EXPECTED_MOVES_ALL.tsv).

Held: scope 3 and 4 (HELD.tsv), not attempted (context).

## Scope 1: the String binding (st) and 0x0054DAE0's ctor name (ct)
- st = DEF53's held/str sources and headers unchanged; orig/ (this HEAD) is byte-identical to DEF53's orig/, and the main repo has the same
  four sources and three family headers. Regraded at this HEAD: RELOCATION_MATCH PASS ns HEAD and new; strict PASS for 0x0054DB10 /
  0x0055B040, HEADER_POLICY for 0x0055FEC0 / 0x0054DF50 at HEAD and new alike (parity).
- Q53-3 includer proof: all 108 includers of either header (closure over rebuild/ tools/ lift/ refs/ share_openfable/) preprocess
  identically with and without the overlay (clang -E -P; 0 errors), plus hdrcheck2 default=same / every pre-existing macro =same.
- ct: attempt 1 defined the ctor out of line on the default header form: the leaf matched, but the strong definition collides at link
  with the COMDAT copies landed objects already emit (new LNK2005, R52-1), and without INLINE_DTOR the TU also emits an out-of-line String
  ??_G (NEQ). The landed form uses st's INLINE_CTOR + INLINE_DTOR and a helper `NewActionParamString` (own name: no clash with the
  ?MakeOne@@YAPAXXZ helpers); the ctor is emitted as a pick-any COMDAT, the same copy (759f2add8cf7) as 0x0054DB10's object, EQ at 0x0054DAE0. The row-local unscoped ??_7CActionParamString@@6B@ 01249520 line loses its only witness: TABLE_CHANGES delete (the tracker then moves
  0x01249520 split_fixable -> agree_pdb). No other landed source names that spelling for 0x01249520.
- Object gate (binding_census/OBJECT_GATE_STRING.txt): every landed definer of the String ??_G (4 at HEAD + ct) and of the ctor spelling
  (3 at HEAD + ct), new objects, pk_all with the after tables: all EQ. Nothing exempt.

## Scope 2: the base binding (bb)
- Census redone at this HEAD (845 catalog sources, the same list as DEF53's; 0 CLFAIL); stacked objects x/stk/obj (st / ct / bb new objects
  substituted); pk_all with the after tables of st + ct + bb (x/trk_stctbb/after/sbx).
- Base: 54 EQ copies + the self; 23 NEQ, all reachable (q3chain.py) and all one shape (coordinator symeq 47f4026e5097), the /O2 form. That
  shape is byte-identical to retail 0x0054A480 (pk with the base spelling given that address: EQ, relocations included). DEF53's "20 + 2" plus
  ct's object = 23.
- Every family NEQ copy in the 78 stacked objects is a RETAIL_DISCARDED line (OBJECT_GATE_BASE.txt).

## Main HEAD and links
- BEH64 landed while DEF54 ran (marker 00:34-00:39). Main HEAD differs from wt_DEF54 in 17 BEH64 files; none names the family, includes a
  family-closure header or is a census source; no header or family table line changed (F54-9). pk against the main repo's bindings matches.
- R52-1 links (binding_census/LINK_*.txt): the six new objects with the other five family selves, both orders, v the HEAD objects: the same
  5 LNK2005 (?MakeOne@@YAPAXXZ, F51-4) at HEAD and new; nothing new.

## NEQ copies (does a landed object already emit it symeq-identical?)
- st: every NEQ copy in the four new objects is NEQ in that row's own HEAD object and symeq-identical (SYMDIFF.txt: only the String ??_G
  copies change, and 0x0054DB10's helper / CActionParam ctor). Yes for all.
- ct: the new object's only NEQ copy (under the simulated base binding) is the /O2 base ??_G, symeq 47f4026e5097 = the base copy that landed
  objects already emit (e.g. 0x0054DB10's, 0x005334A0's). Under the main repo's current bindings it is NOADDR (the base spelling is unbound
  until bb).
- bb: the self object holds no NEQ copy.
- pk against the main repo's current bindings (evidence/PK_MAIN.txt, FABLE_ROOT=/home/user/FableDecomp): same verdicts as the worktree for
  every row of st / ct / bb.

## Process disclosures
- Slip (F54-8): two scratch lists were redirected into the existing empty /home/user/FableDecomp/x/ by a command run from the repo root;
  moved to $A/x/ within a minute (both files were new; the directory is as before).
- git: none. shim/git is first on PATH in lcall.sh and trkrun.sh only; it answers `git show HEAD:` / `git ls-files` from the read-only
  worktree and exits 0 otherwise (F54-1).
- Tools changed (my copies only, under $A/gen): grade_run2.sh (overlay = the run's HEADERS, else an empty dir), mkafter.py (self_symbols
  insert, F54-2), gates / pkbind / pkmain (leaf from the row's `// Leaf:` line), incpp.sh (new: includer preprocess compare). No gate tool
  or land_check is patched.
- Processes: no pkill / kill; background jobs were my own grade / census / land_check chains, waited on by PID; none left running.
- Landing marker: polled by every gated script (grade_run2, gates, census2 per compile, cc1, lnk, wit, lcall, mkrun, rest). Not polled:
  clang pre-checks, closure, incpp, q3chain, symdiff, pk_all and objdump reads (read-only).
- Evidence: address + mnemonic only; LITERAL_DIFF lines stripped from saved grade files.

## Rulings
- Q54-1 (confirmatory; ct is landed-ready as built): ct's in-class COMDAT ctor form over the out-of-line form (R52-1), and its helper name
  NewActionParamString (no address; no descriptive_names line, as MakeOne).
- Flags to note at landing: F54-3 (0x0055B040 left out of st's SELF_SYMBOLS.tsv), F54-5 (two /d2inlT59 objects among the 23 exempt base
  copies, same shape), F54-8 (the stray-write slip, fixed).
