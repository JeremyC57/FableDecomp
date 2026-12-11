# C32W notes (2026-12-11)

Setup: C32V tools copied to tools/ and repointed to agentC32W (mkrun.sh now takes each definer's object from the PORTED owner's new
object first: x/rw_h*/lvw_new_ns, then HEAD objects in work/ldef or C32V's work). FIX9's in-place kit copied to fx/ (mkrun.sh, grade.sh,
sbx.py, mknew.py, pk.sh, q.py with FABLE_ROOT=worktree). New: fx/gen.py (owner source = HEAD comment block + code), fx/mkown.sh (owner
code = note + the held row's preprocessor prelude + helper), fx/qall.sh, fx/results.py, fx/pksum.sh, fx/rungates.sh (gates.py +
tracker sim on the new strict objects), fx/linkchk.py (full-definer /FORCE link with ported owners), fx/ldef.sh. Tracker baseline
trk/rec.json recomputed at the worktree HEAD.
GOTCHA: env.sh exports FABLE_ROOT=/home/user/FableDecomp; q.py (verify_and_land) then compiles against the main checkout's headers, not
the worktree. Export FABLE_ROOT=$W after sourcing it. The first wine call must be `wine cmd /c exit` (or wineserver up), else a cl.exe
child hangs on inherited pipes.

## R-LNK2005-HEADER: owner units (in-place form, runs/h*)
Precedent followed: GOTCHAS nf86 / nf88 / nf135 / nf387, the 0x008C7A70 form (shared body + anonymous-namespace helper marked
`Fidelity: scaffolding, not retail`). Helper kinds: address-of for non-virtual members / free functions / templates; for ctors a
placement-new helper at inline_depth(0) (0x00873A10 / NF542 form); for dtors and the virtual IsAlive a qualified call at inline_depth(0)
(0x00C56E60 / NF423 form; `&C::virtualf` would name a vcall thunk). Each owner takes the header text the held row uses (its prelude), so the
owner's pick-any copy is the held row's copy (pk_all EQ at the owner's address in C32V triage). No header changed in these units.

### Units h1..h15 (closed)
Fifteen in-place owner units, 36 landed rows regraded (35 owner ports + BAKED 0x0099A410) (vland --recheck-landed, strict and plain, HEAD and new): every new object is MATCH or
RELOCATION_MATCH strict and plain, test PASS, purity genuine; 0 new pk NEQ; tracker 0 new splits (h12: 0x013BCA14 split_unknown ->
split_fixable, already a split). 21 rows that were HEADER_POLICY under strict at HEAD now pass strict. Leaf respellings in SELF_SYMBOLS (h1 h6
h7 h10 h12 h15), manifest relabels (h10, h12). h12 also replaces BAKED 0x0099A410 with Codex's genuine row (PassPattern change in
CATALOG_CHANGES; counter 0x013BCA14 bound to Ego_d's `GNoInitClassesInitialised`; four NAME_FIXES for other rows' stand-ins).
GOTCHA (mine): a run_in_background command that itself ends in `&` reports "completed" at once; the h10 LEAF_MISMATCH files I first read were the previous grade (or half-written), not a gate flake. The foreground rerun (grade, results, pk, rungates) is the evidence of record.
GOTCHA: a replaced test that prints `<addr>_TEST PASS` needs the catalog PassPattern changed too (mknew.py now reads CATALOG_CHANGES.tsv).

### Run c1 (closed): 10 new rows READY
0x00698170 0x006AF7D0 0x0093FCD0 0x00941900 0x0099F600 0x0099F7A0 0x009A01C0 0x00A18FC0 0x00A36A80 0x00BCEE20. All gates pass with the ported
owners' new objects in the full-definer link (0 duplicates). BOUNDS 0x00A36D70 (C32V's ready line). Lands after h1 h2 h4 h5 h7 h8.

### Run w1 / w2 (triage, not handed back)
0x0062CBB0 held (tracker: 0x0062E840 standin -> split_fixable); five CScriptThing rows held (vtgate2 slot-owner debt, R-VT-SLOTDEBT).

### Run c2 (closed): 6 new rows READY, 1 held
0x009FB110 0x00A68690 0x00A68DE0 0x00871A80 0x007D2FF0 0x00DE4710 ready (BOUNDS 0x00871CB0, 0x00A69180). 0x00D67890 held: vtgate2 cannot find
the CEntityScriptBinding / CSpawnedFunc vftables (no RTTI for them in retail at all), ruling R-VT-NORTTI. Lands after h5 h9 h10 h11 h13.

### Run c3 (closed): 0x00766DD0 READY (R-HOSTMODEL item)
Test switch removed from the row source; the test keeps only Codex's link-subject branch and links the row object (links-row). All gates pass.

### R-PK-GSELF (not fixed; ruling asked: the debt spans 11 addresses, see RULINGS_NEEDED R-PK-GSELF-2)
0x004509F8 and 0x00CD22A4: byte-identical, unreferenced (exe scan) 28-B /Os scalar deleting dtors calling ~CCharString. One COMDAT name
cannot have two retail copies, so at least one self is wrong, but no evidence names either class. 0x007FF2F0 stays held (R-PK-GSELF-2).

### Not started (context budget)
pk_all (9, incl. 0x007FF2F0), 0x00A868C0 caller unit, tracker units (23), strong extra (4), tests (4 left), bounds (2), naming (4), Codex
holds (3), asm (0x00ADE080, 0x00BF4570). Remaining LNK2005: 0x008F12D0 (needs a CTCTavernGameCardBase.h GetCardDef opt-in with ppid proof,
then the 0x008F0B20 port).
