# NF481 hand-back (2026-11-28): T1 caller respells, made-up scopes and data symbols

ENTRIES: 1,348 lines (caller row x wrong spelling), 1,092 caller rows, 957 targets. Kinds: B_scope_tail 558, B_all 464, B_data 262,
S_scope 51, A_tail 10, other 3. None of the caller rows is in T3_PORT_QUEUE columns 2/3; 797 of the targets are (those lines are the
target-keyed port lines this queue exists to resolve; NF316 Q3 / NF450).

## Step 1: triage by script (TRIAGE.tsv)
The NF438 / NF443 generator could not run here: it needs the libclang Python bindings, which are not on the lane, and
`pip install --target <my folder>` was refused by the session's permission classifier (RULINGS R481-4). I did not retry by another route.
The locator was rebuilt on `clang -Xclang -ast-dump=json` (tools/ast481.py), and the generator was rewritten for these shapes
(tools/gen481.py). Every line of ENTRIES was run through it (final run work/gen3; the batches were cut from gen2, which is the same
except for the objarg fix below).

| bucket | lines | meaning |
|---|---:|---|
| residue:special_member | 453 | ctor / dtor / operator / ??_G stand-ins or PDB targets: local models of shared-header classes, STLport stand-ins (port, R481-2) |
| residue:template_scope | 317 | template scopes, template arguments, function / member template instances (shared-header route) |
| generated | 122 | gen481 wrote a respell (gen4 = the current generator) |
| residue:vftable | 97 | vftable stand-ins (NF308 Q2 port) |
| residue:model_or_header | 78 | PDB class modelled in the row in another scope, or in an included header that lacks the member (header opt-in route) |
| residue:callsite_shape | 53 | call / reference shapes the generator does not rewrite yet (macro, non-call reference, overlapping edits, body stand-ins) |
| residue:parse | 47 | C-name / demangle cases not parsed |
| residue:identity_or_abi | 45 | calling convention / parameter count / static-ness cannot be the PDB function (R481-3) |
| prefail | 35 | generated, clang precheck failed (redefinitions, casts) |
| residue:access_friend | 33 | protected / private PDB data members (friend lines for data references: next step) |
| residue:types | 29 | enum / nested / return types the row cannot name |
| residue:head_parse | 28 | the HEAD row fails the clang locator |
| residue:other | 6 | other |
| screened | 5 | generated, dropped by a screen (reserved target, identity doubt) |


The prior generators' RESIDUE files cover 948 of my 1,348 lines (NF442 / NF443 / NF438 / NF450). Their reasons agree with mine: special
members 291, template scope 81, stand-in has a body 61, parameter count 57, static v non-static 31.

## Step 2: generator extensions (tools/gen481.py; tools/README.txt)
- **FREE / STATIC:** a free stand-in -> a namespaced free function, or a static member of the PDB class (same ABI; cdecl v fastcall only
  with no parameters).
- **MEMBER:** a stand-in member, or a one-argument `__fastcall` stand-in whose argument is the object, is called through a bodiless PDB
  class (r3) and `reinterpret_cast<Q*>(obj)->M(...)`. The fastcall form is thiscall-identical, and objgate proves it per row. This
  extension (gen3) added 28 rows, now batch b4.
- **DATA:** an extern of the PDB type, in its namespace or as a static of a bodiless class. Where the stand-in type differs, each use
  is a type pun (R481-1; all such rows are in b2).
- **Declaration modes:** VISIBLE, when an included header already declares P (the callee is requalified only); MODEL, where P is
  added to the end of the row's own model of Q (NF438's model edit; never a virtual).
- **q1 friend lines** for protected / private P, for calling classes and plain free callers.
- **Adaptation:** pointer -> reference arguments, integer -> enum (with the shared `engine/<E>.h` when the row lacks the enum,
  NF300 Q1), class pointer casts, `(&call)` for a reference result, and const_cast where the stand-in result was non-const.

## Step 3: census and table lines
`tools/ref_scan.py` (fixed copy, README) compiled every landed row whose source names an old identifier, the renaming rows left out:
rs1 for b1 to b3, rs2 for b4. `tools/tablefix481.py` turns REFS into table lines:
- `delete` only when no other landed object references the old symbol;
- `rewitness` onto a still-binding row outside the run, in HAND_TABLE_CHANGES;
- `add` P where the target had no PDB line;
- HOLD where the census was not conclusive and the witness is a batch row.

Rows locked by NF480 were not compiled. They are listed in REFS.tsv column 4 and never allow a delete.

b4: 24 old symbols, 22 NONE, 1 REFS, 1 TOO_MANY (that row is held). Census counts of the other batches: batches/<b>/evidence/REFS.tsv.

## Step 4: gates per batch (evidence/ in each batch; tools/chain481.sh)
- **vland:** `--recheck-landed`, HEAD and new under ONE LANDVERIFY_WORK path (runpair481). The grades must be equal,
  MATCH / RELOCATION_MATCH, with the test PASS on both sides.
- **objgate (gate438):** ALL_EQ. Every non-debug section is equal in data, characteristics and relocations under exactly the batch's
  renames; DEF sets are equal; the UND delta is exactly old -> PDB; `.drectve` tokens are equal, so no added /DEFAULTLIB (r450a).
- **name_gate:** HEAD v new with `--test`, sandboxed (namegate438). NO_WORSE: the stand-in split FAIL goes, and an r3 bodiless class
  adds at most one SHARED_HEADER_AVAILABLE.
- **pk (pkgate438):** pk_all + pickany_vs_retail, HEAD v new; 0 new NEQ, copy counts unchanged.
- **/FORCE link (linkgate438 + linkv481):** the batch's HEAD v new objects plus the targets' HEAD self objects as definers. Duplicates
  do not grow; no old name is left. A new unresolved name is allowed only when it is the rename of an old name that was already
  unresolved at HEAD (NF302 Q2): data targets with no row, or definers locked by NF480.
- **xrcheck438 + xr2_438:** every respelled callee resolves in the retail bytes to its target.
- **Census (ref_scan) + tablefix481:** as in step 3.
- **finalize481:** a row failing any gate goes to `<b>_hold/` with its reason, and its lock is released.

## Batches (batches/<n>/, land_scripted run dirs)
**Stopped on budget, not on the stop rule.** One batch is gated and finalized (b4). Three more are built, prechecked and ready to gate,
but ungated: batches/ungated_b1 (27 rows), ungated_b2 (30 rows, the data-pun batch, R481-1) and ungated_b3 (27 rows). The compiled
census is about 8 rows a minute on the shared machine, and b1's census alone is 446 rows. Their locks are released and their STATUS is
`not-reached`. To resume a batch, rename it back to `batches/<b>` and run `nohup bash tools/master481.sh <b> &`. That does the census,
chain481, tablefix, finalize (which releases the HOLD locks) and UNITS. Re-take the locks first, and re-diff orig/ against the repo.

| batch | rows gated | ACCEPT | HOLD | TABLE_CHANGES | HAND | notes |
|---|---:|---:|---:|---|---|---|
| b4 | 24 | 14 | 10 | 14 delete, 5 add | none | one-argument __fastcall stand-in -> thiscall member (gen3) |

**b4 holds** (batches/b4_hold/RESULTS.tsv; locks released):
- 6 DIFFER by one byte: the stand-in call compiled to a tail `jmp`, and the member call does not. These are 00646567, 008d68e0,
  008d6900, 008d69d0, 008d6a10 and 008f2ae0.
- 2 test LINK_FAIL: the HEAD test links the row object and stubs the old name, so it needs the q2 stub rename (0061b5f0, 006d8770).
- 1 SRC_FAIL (00692920).
- 1 census TOO_MANY, with the witness in the batch (00911f00).

**b4 gates:**
- vland HEAD = new, RELOCATION_MATCH PASS;
- objgate ALL_EQ, `.drectve` equal;
- name_gate 24 / 24 NO_WORSE;
- pk BAD 0;
- /FORCE link: duplicates 0 -> 0, new names defined 21, PASS;
- xrcheck OK.

**Tracker dry run** (tools/trackdry481.sh b4; the table copy is in work/trk):
- apply_table: 0 misses, multi-target 1 -> 1, no new multi-target symbol;
- status changes: split_fixable -> agree_pdb 16, nothing else;
- agree_pdb 31,026 -> 31,042; T1 1,760 -> 1,744.

## Names
- Every new name is the tracker's pdb_spelling for the target: T1, i.e. already proven by two sources and bound by the target's self
  row or other callers. No best guesses: BEST_GUESS.tsv is not needed.
- NAME_FIXES.tsv: none found. REJECTED.tsv: none. Rows that would need a different identity are skipped-ruling (R481-3), not respelled.
- Screens: 0x00B93DF0 is skipped. NF443 found its PDB name UnloadBoneConfigs unproven (one source), so caller 00b32820 is held.
  Callers whose target is in a pending RESERVED.tsv are dropped: 006eb9f0, 0075e460, 004fd020, 0055ddf0.

## Debt booked (one T3 family line each, for the coordinator)
- r3: every MEMBER / STATIC / DATA row with a bodiless declaration of a class that has an engine header (SHARED_HEADER_AVAILABLE warn;
  name_gate stays NO_WORSE because the stand-in split FAIL goes).
- MODEL: rows whose existing local model of a shared-header class gained the PDB member declaration.
- R481-1: data puns (ungated_b2).
- R481-6: MODEL edits (rows listed in RULINGS_NEEDED; b4: 004088e0, 007fc6f0, 007fc710).

## Coordinator rules applied (2026-11-28, mid-run)
- Census and definer HEAD compiles take no locks. The 48 definer / held-row locks I had taken were released; At hand-back NF481
  holds only the 14 ACCEPT rows of b4. predef481.sh no longer locks.
- R480-1: callers whose target is Codex-reserved are held. The screen already dropped every caller whose target is in any pending
  RESERVED.tsv (006eb9f0, 0075e460, 004fd020, 0055ddf0).
- The data route and the made-up-scope route are standalone scripts: tools/data_route481.py and tools/scope_route481.py.

## Housekeeping
- The first name_gate run wrote $S/wine/ng/{0042f75e,005beb57,00691560,00b54e30,00405350,006ebdd0}, outside my folder, before I stopped
  it. clean.py refuses to remove them (R481-5).
- Locks: NF481 holds exactly the 14 ACCEPT rows of b4. Every other lock (definers, holds, ungated batches) is released. Pilot p0
  (7 rows, all gates PASS) was folded into the batches and its folder removed.
- No git, no writes under /home/user/FableDecomp. Repo tools ran from work/rsroot, with symlinked sources and copied catalog / oracles.

## Next (resume)
1. **Destructor calls through free / cfast stand-ins** (`@Sub_dtor_<va>@4` -> `??1X@@UAE@XZ`, about 40 non-template lines): a qualified
   `reinterpret_cast<X*>(p)->X::~X()` on a bodiless `class X { public: virtual ~X(); };`. NF423 says the qualified call emits no `??_G`.
2. **DATA friend lines** for protected / private static data (31 lines): the locator needs the enclosing function of each reference.
3. **Nested edits** (an objarg call whose argument is a respelled global: 00b86a10).
4. **D1 `cl /Zs` prechecks** for the 3 rows whose landed test fails clang only in VC7.1 headers (004a3200, 006be080, 008330d0), and the 3
   rows whose test fails clang (006ac910, 006c9350, 00eed6b0).
5. **31 prefail rows** (evidence/gen481_PRECHECK_FAIL.tsv): mostly a PDB class that the row or a header defines in another form.
   Skip them in the generator, or use VISIBLE once the locator sees that definition.
