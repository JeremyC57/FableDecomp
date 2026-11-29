# NF495 notes (2026-11-29): the Codex binder row 0x009F57A0, the SDK name fix 0x00C6B490, the access-only unit wave

## Setup
- NF494's tools copied to tools/ (agentNF494 -> agentNF495, lock owner NF494 -> NF495 in every .py / .sh). Own sandboxes (setup489.sh:
  work/rsroot, work/trk, fakeS, a fresh symcache). access_fix490.py copied from agentNF490 (used only with `--dry`).
- New tools: tools/thin495.sh (Option S includer regrade: HEAD from rsroot, new from work/root_s, a root whose rebuild/src/compiled/00/c6
  and 01/22 and rebuild/include are real directories, so `../src/compiled/<owner>` resolves to the batch's NEW owner file; vland with
  LANDVERIFY_STRICT_LEAF=1, timeout 900).
- Wine warmed with a no-op call first. One heavy job at a time; every PID mine; nothing killed. No git, nothing written under the repo,
  no header edits, no __asm. Removal only through clean.py.

## Batch b1: the binder units of Codex row 0x009F57A0 (7 rows / 7 units, all ACCEPT)
The tracker gave the Codex row 7 new splits. Retail's ONLY caller of every one of the 7 targets is 0x009F57A0 itself (xref.py: one call site
each inside 0x009F57A0..0x009F5BD0), so each unit is the landed self alone (no landed caller binds the old spellings; census NONE).
- 00a03cb0 SetAsKeyboardCharacter (registered descriptive) -> ?SetAsCharPressed@CInputEvent@@QAEXGN@Z; 00a03ce0 SetAsKeyboardCharacterRepeat
  -> ?SetAsCharReleased@CInputEvent@@QAEXGN@Z. Both PDB name sets (spelled `_W` there: VC7.1 retail wchar_t is unsigned short `G`);
  check492: extent + bracket IN lib_input_event.obj, and Ego_r defines Pressed (index 16) before Released (17), the retail order
  0x00A03CB0 < 0x00A03CE0; the Codex row's verified operands put 0x00A03CB0 on the pressed branch. Both registry lines go (DESCRIPTIVE.tsv REMOVE).
- 00a5fac0 GetChar: `unsigned char*` -> `bool*` (R489-3 bool family), the ring entry field to bool too (CCharEvent: wchar_t Char, bool
  Pressed; engine/CInkeyBuffer.h already declares GetChar(wchar_t*, bool*)). objgate ALL_EQ.
- 00a66850 / 00a66b00 (`struct S { ...; void M(char*); }` placeholders, ?M@S@@QAEXPAD@Z) -> CKeyboard / CMouse::EventScanEnd QBE, and
  00a66b70 CMouse::EventScanStart UAE -> QBE: body ports onto engine/CKeyboard.h / engine/CMouse.h (landed opt-ins FABLE_RETAIL_CKEYBOARD /
  FABLE_RETAIL_CMOUSE, `mutable NoEventScansRunning` from the header, the landed 0x00A667C0 preamble; no local `mutable`). Identity:
  both PDB sets; Ego_r lib_keyboard.obj puts EventScanEnd between EventScanNext and UpdateMaintainedEvents (bracket IN), lib_mouse.obj
  opens with CMouse::EventScanEnd (16 bytes = retail; 0x00A66B00 sits just before the lib_mouse block), and the Codex row's verified
  operands are the three keyboard calls 0x00A667C0 / 0x00A66810 / 0x00A66850 and the three mouse calls 0x00A66B70 / 0x00A66BC0 /
  0x00A66B00. ?M@S@@QAEXPAD@Z is not scannable by name; its census is by target: no table line targets either address, only these two
  rows define it (self_symbols), only these two sources contain `M(char*`, and retail has no other caller. The /FORCE link shows the
  HEAD duplicate between the two placeholder rows going away (1 -> 0).
- 01224250 (`_$E1`, the GInkeyBuffer dynamic initializer): datum ?CUnprovenGlobal_013CB2F8@@3VCInkeyBuffer@@A -> ?GInkeyBuffer@@3VCInkeyBuffer@@A
  (Ego_r and FableWin name the initializer and atexit destructor `GInkeyBuffer`, Ego_d carves the PUB32, engine/CInkeyBuffer.h declares
  `extern CInkeyBuffer GInkeyBuffer;`). TABLE_CHANGES: one replace line (apply_table --dry on a copy: 0 misses, no new multi-target).
  **Option S includer:** 0x009F49E0 (??_GCInkeyBuffer, thin row) includes this file. Regraded from work/root_s with STRICT_LEAF=1:
  RELOCATION_MATCH PASS HEAD and new, and its new object DEFINES ?GInkeyBuffer@@3VCInkeyBuffer@@A (HEAD: the old name), so the grade is
  not vacuous (evidence/thin_rows_symbols.txt). land_scripted regrades it as an includer; no source change.
Gates (b1): vland HEAD = new (6 MATCH, 1 RELOCATION_MATCH, tests PASS, tests unchanged: they are standalone models); objgate ALL_EQ 7/7
(`.drectve` and COMDAT sets equal); r449d strict HP -> HP 6, HP -> PASS 1 (00a66b70); the two EventScanEnd rows stay HP only on
GENERIC_STRUCT module=CInputManager (the catalog Module; CATALOG.tsv relabels it; expected to clear, not rerun); name_gate NO_WORSE 7; pk OK (0 NEQ); /FORCE link
PASS (duplicates 1 -> 0, new unresolved 0, 7/7 new names defined); xrcheck: the datum OK (self lines are checked as graded self);
census (ref_scan491, 12 symbols, 35 rows compiled) NONE outside the unit for every old and new spelling; new-name census clean;
purity genuine 7/7; tracker dry run (units alone): 0 new splits, 7 changed, REPO_STABLE (evidence/codex/b1u.tsv).

## The Codex row 0x009F57A0: HOLD (strong duplicate; RULINGS_NEEDED Q1), ready otherwise (land_held/)
pkg/rows/009f57a0/009f57a0.cpp = pkg/work/input/009f57a0.cpp (SHA256SUMS). Prechecks PASS (clang). Grade: RELOCATION_MATCH PASS under
strict headers with /d2inlT70 (evidence/codex/vland_009f57a0_strict.log; two RELOC_NAME WARNs vanish with the catalog relabels); rowcheck:
graded symbol = leaf, 0 hard relocation issues, pk 6 EQ / 0 NEQ / 34 NOADDR, no vftable, no strong duplicate against self_symbols;
purity genuine (row and test); tracker with b1: 0 new splits, 12 changed, REPO_STABLE (evidence/codex/b1row.tsv).
**Hold:** the /FORCE link of row + the 7 units + the 6 landed definers (HEAD compiles, all MATCH / RELOCATION_MATCH) has one duplicate,
??0CInputEvent@@QAE@ABV0@@Z: the row's pick-any copy (the engine/CInputEvent.h FABLE_RETAIL_PASS31_CINPUTEVENT_COPY_BODY inline body;
retail inlines the copy at the joystick / character sites) against the landed strong owner 0x009E4850 (LNK4006). The planted control (a
second copy of 00a5fac0.obj) adds exactly one NEWDUP (evidence/codex/link/final3.txt), and the baseline without the row (units +
definers) has 0 duplicates: the row adds it (evidence/codex/link/base.txt; llvm-nm: only 0x009E4850 defines the copy constructor). This is 0x00850A80's shape (NF494 Q3: held).
land_held/ carries the payload and the oracle without bytes. The units do not depend on the row (0 new splits alone).

## Batch b2: the SDK name fix 0x00C6B490 (1 row, ACCEPT)
- `?ConvertFloat128BlockToIntInPlace@@YAXPAM@Z` -> `extern "C" ... salFrameFloatToIntInplace` (`// Leaf: _salFrameFloatToIntInplace`).
  Only the first comment line, the Leaf, the identity comment and the definition changed; the Retail-asm line, the helper macros and the
  file path stayed (the thin row includes it by path).
- SDK evidence (COFF symbol table and section sizes only; nothing copied into the repo or the hand-back): CODAApi.lib and CODAApiDbg.lib
  member SalFrame.obj (Sal\Win32\SalFrame.cpp) define _salFrameFloatToInt, _salFrameIntToFloat, _salFrameFloatToIntInplace,
  _salFrameIntToFloatInplace in that order; the release COMDATs are 315 / 237 / 307 / 219 bytes, and retail has 0x00C6B260 (315) /
  0x00C6B3A0 / 0x00C6B490 (307) / 0x00C6B5D0 in the same order. Registered one-source:gamecoda-sdk (DESCRIPTIVE.tsv replaces the style line).
- Thin row 0x00C6B260 regraded from work/root_s with LANDVERIFY_STRICT_LEAF=1: RELOCATION_MATCH PASS HEAD and new; its new object
  DEFINES _salFrameFloatToIntInplace and not the old name (evidence/thin_rows_symbols.txt).
- Gates: vland HEAD = new RELOCATION_MATCH PASS; strict PASS -> PASS (one STANDIN_LEAF WARN: the catalog label is still the old name,
  CATALOG.tsv); objgate ALL_EQ; name_gate NO_WORSE; pk: 0 NEQ (the raw run's "COPIES 3->2" is a pkgate438 artefact: it reads the NEW
  Leaf for the HEAD object too and fell back to the largest function; the rerun with the HEAD leaf gives the same 2 EQ copies as new,
  evidence/pk/H_00c6b490.pkall_rightleaf.tsv; pk_summary.txt is annotated, raw in pk_summary_raw.txt); link PASS (one object per TU);
  census NONE (the test's own static copy of the old name is a standalone model, unchanged); purity retail_asm (as HEAD; helpers in the
  shared libpk headers); tracker 0 new splits (evidence/tracker/b2.tsv).
- Siblings, not touched (out of scope): 0x00C6B3A0 = _salFrameIntToFloat and 0x00C6B5D0 = _salFrameIntToFloatInplace by the same dump.

## Batch b3: the access-only unit wave, table-binder rows (15 rows / 5 units, all ACCEPT)
Route: the unit_fix route by hand (unit_fix.py itself was not run: it takes no locks, compiles before any precheck and uses a 3600 s
vland). Selves from `access_fix490.py --dry --wide --unit-self --ns-scope --label-line --only <list>` (24 generated of the 25 candidate
rows; 00757440 skipped); compiled census (ref_scan491, 74 rows, no locks) of every old self spelling outside self + table witness; binders
from `access_fix490.py --dry --pairs` (caller, PDB, old, target); then lockpre491 -> chain491 -> finalize491 -> tchg491.
Of the 32 "table binder uses the old spelling" rows: 3 identity rows (004069e0 also a CUserProfileManager row, 006afde0, 0093d140), 1
virtual (006a4ba0) and 3 T3 rows (0070e520, 00917a10, 0095d310) were not taken; 4 units have a caller or witness reserved in
T3_PORT_QUEUE's address / unit column (00641260, 00697860, 007a74a0, 009be980; witnesses 0x005580B0 and 0x00BF8030 are named only in
reason text, which does not reserve them); 3 more have a T3-reserved census caller (006643c0, 006e0af0, 007ca670); 2 units are header
edits (R491-1: 004fca50 / 004fdbc0 / 004fe030 via engine/CWorldMap.h at 0x00507C30; 00bf6530 / 00bf65b0 via
candidates/background_tree_static_lod_compiled.h at 0x00BF8810), 00a02140 is R493-1 (0x00A02DF0 defines a pick-any copy of its new
name from engine/CHandleBasedMemoryPool.h); after lock + precheck 6 units were pulled (batches/PULLED.tsv): 4 R490-5 (a PDB-const body
calling a non-const member of a stand-in: 004b1340, 004c78f0 with binder 004c7bf0, 0081fb00, 009ccdf0) and 2 whose binder calls the
now-private member from another class (008f5fa0 via 0x0081E810, 009d52d0 via 0x009D5970: a friend line would be needed; not done).
Landed units: 00404970 GetFontNameAndScale QBE -> ABE (+ 00405020, 00404f60); 005559d0 HideList QAE -> IAE (+ 00556580, 005562a0);
00556810 UpdateUndefinedWarning QAE -> IAE (+ 00557000); 00557a10 UpdateKeyText QAE -> AAE (+ 005580b0, 00557bd0, 00557eb0, 005586a0);
00830360 ConstructFromParams QAE -> IAE (+ 00833800).
Gates: test prechecks 27 clang PASS + 4 `cl /Zs` (D1 / R486-2: 00404970 / 0081e810 `_assert`, 005562a0 toolchain only, 004b4aa0 own-file
clang error; work zs log in evidence/); HEAD / new prechecks after the locks; vland HEAD = new 15/15 RELOCATION_MATCH PASS (tests
unchanged); objgate ALL_EQ 15/15; r449d strict 13 HP -> HP, 2 RELOCATION_MATCH -> RELOCATION_MATCH; name_gate NO_WORSE 15; pk OK (0
new NEQ; 00833800's one NEQ copy is the same at HEAD); /FORCE link PASS (duplicates 1 -> 1: 0x00405020's local model DEFINES a strong copy
of GetFontNameAndScale beside 0x00404970 at HEAD and new alike, renamed together; R491-6: pk of that copy against 0x00404970 is EQ, and
the link shows no new duplicate); census (10 symbols) NONE outside the units; new-name census clean, no includers; TABLE_CHANGES 5
replace lines (apply_table --dry: 0 misses). Tracker: the raw dry run shows one NEW_SPLIT at 0x00557960 (CanRedefineAction, the
descriptive self v ...@NUISystem@@ bound by 0x00557EB0), but 0x00557EB0's HEAD object binds exactly that symbol too (relpairs old = new
for that target): reloc_bindings.tsv just never recorded it, and trk_sandbox re-records every unit relocation. Against a control run that
re-records the HEAD sources the same way (evidence/tracker/b3_vs_ctl.tsv): 0 new splits, 5 changed (3 agree_unverified -> agree_pdb,
005559d0 / 00556810 split_unknown -> split_fixable). land_scripted applies only TABLE_CHANGES, so the landing does not surface it; the
0x00557960 namespace disagreement is pre-existing debt (a T3 / NAME_FIXES item for whoever owns NUISystem::CKeyRedefiner).

## Not reached
- The 73 "virtual, no RTTI label" rows (R490-4 inherited-slot route): not started (context budget; per the brief's hand-back rule).

## Locks
- Kept as NF495 for the landing: b1 (7), b2 (1), b3 (15) rows.
- Released: 009f57a0 (held Codex row), 00c6b260 / 009f49e0 (regraded includers, unchanged sources), every pulled b3 row.
- Never touched: HP1 / HP2 locks, the header-item rows, NF494's held rows, 0x00850A80.

## For the coordinator
- Land order: b1 and b2 independently (no shared target or table line); b3 independent of both.
- b1: apply TABLE_CHANGES (one datum replace); SELF_SYMBOLS.tsv updates 6 selves (01224250's self `_$E1` is unchanged);
  descriptive_names.tsv: remove the 00a03cb0 / 00a03ce0 lines (DESCRIPTIVE.tsv REMOVE); CATALOG.tsv relabels (expected, not run: the strict check's
  GENERIC_STRUCT on 00a66850 / 00a66b00 should clear once the Module is CKeyboard / CMouse, and the Codex row's RELOC_NAME WARNs too).
  land_scripted regrades 0x009F49E0 (includer of 0x01224250) with the Option S rule.
- b2: descriptive_names.tsv line replaced (DESCRIPTIVE.tsv); catalog relabel (CATALOG.tsv); 0x00C6B260 regrades as the includer.
- b3: TABLE_CHANGES (5 replace lines); SELF_SYMBOLS.tsv (5 selves).
- 0x009F57A0: land_held/ (payload.json, oracle.tsv without bytes) once Q1 is ruled; it lands only with b1.

## Late fixes
- b1 RESULTS / SELF_SYMBOLS: 0x01224250's old / new = `_$E1` (its graded symbol HEAD and new; finalize491 had left them empty: no HEAD
  self_symbols line). b3: the binders 0x00557000 / 0x00833800 likewise carry their graded symbol (no HEAD self_symbols line).
- FOLLOWUPS.tsv: the SDK sibling NAME_FIXES candidates and the R489-1 / T3 caller lines the b3 tracker run shows.
