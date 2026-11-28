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

Round 1 (landed by the coordinator): b4, 14 ACCEPT of 24.

Round 2, finalized (gate chain: vland HEAD = new under one path, objgate ALL_EQ with .drectve, name_gate NO_WORSE, pk, /FORCE link
verdict with the NF302 Q2 allowance, xrcheck438 + xr2_438, compiled census -> tablefix -> finalize -> tablefix):

| batch | rows gated | ACCEPT | HOLD | TABLE_CHANGES | HAND | ACCEPT gates | link |
|---|---:|---:|---:|---|---|---|---|
| b3 | 27 | 21 | 6 | 3 add, 18 delete | 7 rewitness | objgate ALL_EQ 21; name_gate NO_WORSE 21; pk OK 21; xrcheck OK 25 | PASS |
| b1 | 27 | 17 | 10 | 2 add, 10 delete | 7 rewitness | objgate ALL_EQ 17; name_gate NO_WORSE 17; pk OK 17; xrcheck OK 17 | PASS |
| b2 | 10 | 10 | 0 | 8 delete | 3 rewitness | objgate ALL_EQ 10; name_gate NO_WORSE 10; pk OK 10; xrcheck OK 11 | PASS |
| b6 | 32 | 28 | 4 | 11 add, 31 delete | 1 rewitness | objgate ALL_EQ 28; name_gate NO_WORSE 28; pk OK 28; xrcheck OK 32 | PASS |
| b5 | 18 | 16 | 2 | 4 delete | 15 rewitness | objgate ALL_EQ 16; name_gate NO_WORSE 16; pk OK 16; xrcheck OK 19 | PASS |

- b3 00401b80: objgate NOT_EQ; xrcheck ['BAD']
- b3 0083be20: census TOO_MANY: the witness 0083be20 is in the batch and the line can be neither deleted nor rewitnessed
- b3 0083d6f0: census TOO_MANY: the witness 0083d6f0 is in the batch and the line can be neither deleted nor rewitnessed
- b3 0087b910: vland HEAD ('RELOCATION_MATCH', 'PASS') v new ('SRC_FAIL', 'PASS'); new grade SRC_FAIL PASS; objgate NO_OBJECT; pk None; xrcheck ['BAD']
- b3 008d9220: objgate NOT_EQ; name_gate WORSE (8 -> 9 FAIL lines); xrcheck ['BAD']
- b3 00b9e570: name_gate WORSE (6 -> 7 FAIL lines)
- b1 00497f80: vland HEAD ('RELOCATION_MATCH', 'PASS') v new ('RELOCATION_MATCH', 'LINK_FAIL'); new grade RELOCATION_MATCH LINK_FAIL; NF281 D1: the generated friend line names a stand-in (class not in pdb_class_keys / made-up free func
- b1 005eefb7: NF281 D1: the generated friend line names a stand-in (class not in pdb_class_keys / made-up free function); held, self-name or class port first
- b1 007ebbc0: name_gate WORSE (9 -> 10 FAIL lines)
- b1 0088ed20: vland HEAD ('RELOCATION_MATCH', 'PASS') v new ('DIFFER(147v128)', 'PASS'); new grade DIFFER(147v128) PASS; objgate NOT_EQ; xrcheck ['BAD']
- b1 008d03a0: vland HEAD ('RELOCATION_MATCH', 'PASS') v new ('DIFFER(59v54)', 'PASS'); new grade DIFFER(59v54) PASS; objgate NOT_EQ; xrcheck ['BAD']
- b1 009093f0: census TOO_MANY: the witness 009093f0 is in the batch and the line can be neither deleted nor rewitnessed; NF281 D1: the generated friend line names a stand-in (class not in pdb_class_keys / made-up free function); held,
- b1 00985420: vland HEAD ('RELOCATION_MATCH', 'PASS') v new ('DIFFER(13v13)', 'PASS'); new grade DIFFER(13v13) PASS; objgate NOT_EQ; xrcheck ['BAD']; NF281 D1: the generated friend line names a stand-in (class not in pdb_class_keys / 
- b1 00aeefe0: name_gate WORSE (12 -> 13 FAIL lines)
- b1 00bb6980: objgate NOT_EQ; census TOO_MANY: the witness 00bb6980 is in the batch and the line can be neither deleted nor rewitnessed; NF281 D1: the generated friend line names a stand-in (class not in pdb_class_keys / made-up free 
- b1 00e02e50: census TOO_MANY: the witness 00e02e50 is in the batch and the line can be neither deleted nor rewitnessed
- b6 006be080: new multi-target symbol in the tracker dry run: ?GetDVDMusicDir@NResourceDirectoryNames@@ would bind 0041a3f0 (this row; the target self row and tracker pdb_spelling agree) while landed caller 0042ded5 binds it to 0041a3
- b6 006c9350: vland HEAD ('RELOCATION_MATCH', 'PASS') v new ('RELOCATION_MATCH', 'LINK_FAIL'); new grade RELOCATION_MATCH LINK_FAIL; census TOO_MANY: the witness 006c9350 is in the batch and the line can be neither deleted nor rewitne
- b6 00865e20: class friend on a disputed self name: the row (self FinishAction@CCreatureAction_Die, tracker rtti_conflict; RTTI names CCombatAction_GenericResponseToDecapitation) befriends CCreatureAction_Die into a protected member; 
- b6 00891220: vland HEAD ('RELOCATION_MATCH', 'PASS') v new ('DIFFER(126v125)', 'PASS'); new grade DIFFER(126v125) PASS; objgate NOT_EQ; xrcheck ['BAD', 'BAD']
- b5 00595582: vland HEAD ('RELOCATION_MATCH', 'PASS') v new ('RELOCATION_MATCH', 'LINK_FAIL'); new grade RELOCATION_MATCH LINK_FAIL
- b5 0072ab40: class friend on an unproven self name: the row (self OnSerialise@CTCSpecialAbilities, tracker agree_unverified, no pdb_spelling) would befriend itself into the PRIVATE static of CTCSummonSpell; identity research first (R

**Tracker dry run** (tools/trackdry481.sh b3 b1 b2 b6 b5; baseline agree_pdb 31,044, T1 1,742):

```
b3 TABLE_CHANGES: {'delete': 18, 'add': 3} misses 0
b3 TABLE_CHANGES: multi-target before 1 after 1 new []
b3 HAND_TABLE_CHANGES: {'rewitness': 7} misses 0
b3 HAND_TABLE_CHANGES: multi-target before 1 after 1 new []
b1 TABLE_CHANGES: {'delete': 10, 'add': 2} misses 0
b1 TABLE_CHANGES: multi-target before 1 after 1 new []
b1 HAND_TABLE_CHANGES: {'rewitness': 7} misses 0
b1 HAND_TABLE_CHANGES: multi-target before 1 after 1 new []
b2 TABLE_CHANGES: {'delete': 8} misses 0
b2 TABLE_CHANGES: multi-target before 1 after 1 new []
b2 HAND_TABLE_CHANGES: {'rewitness': 3} misses 0
b2 HAND_TABLE_CHANGES: multi-target before 1 after 1 new []
b6 TABLE_CHANGES: {'delete': 31, 'add': 11} misses 0
b6 TABLE_CHANGES: multi-target before 1 after 1 new []
b6 HAND_TABLE_CHANGES: {'rewitness': 1} misses 0
b6 HAND_TABLE_CHANGES: multi-target before 1 after 1 new []
b5 TABLE_CHANGES: {'delete': 4} misses 0
b5 TABLE_CHANGES: multi-target before 1 after 1 new []
b5 HAND_TABLE_CHANGES: {'rewitness': 15} misses 0
b5 HAND_TABLE_CHANGES: multi-target before 1 after 1 new []
status changes: {('split_fixable', 'agree_pdb'): 47}
total 64184 {'agree_unverified': 4259, 'agree_std': 5065, 'agree_pdb': 31091, 'split_fixable': 4323, 'split_unknown': 6229, 'rtti_identified': 2357, 'agree_descriptive': 2015, 'standin': 8601, 'rtti_c
```

### Round 1 b4 details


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

## Round 2 (2026-11-28, coordinator list: ungated b3 / b1 / b2 as R481-1, q2 stubs, destructor calls, data friends, cl /Zs)

### What changed in the generator (gen9 .. gen14; tools/README.txt "ROUND 2")
- **R481-1 split** (scalar / pointer: the PDB type, no cast; class with a shared header: class-port residue; else the pun). The
  round-1 pun batch `ungated_b2` is superseded and removed. Its 30 rows went to: the new b2 (10 rows, no casts), the class-port list
  for NF482 (`evidence/CLASS_PORT_FOR_NF482.tsv`: 18 pointer-global rows whose uses go through members of an incomplete PDB class, plus
  gIME 00405350), and 00b86a10 (nested edit: residue).
- **Destructor calls** (`p->Q::~Q()` on a bodiless `class Q { public: virtual ~Q(); };`). 33 lines have a destructor PDB spelling. 3 are
  generated (b6: 004554aa, 0045791a, 009f1540). The rest: 9 destructor-identity suspects (R481-7); 9 CInputProcess* deleting
  destructors (0048b3b0 .. 0048b6c0) whose stand-in is not declared in the row file (a header / implicit member: the locator cannot
  place a declaration); 7 virtual destructors on the row's own model (R481-6: port); 2 spellings not parsed; one each of nested class,
  header opt-in and calling convention. `tools/dtorsym481.py` checks after the gates
  that the new object adds no ??_G / ??_E / ??_7.
- **Data friend lines** (q1 for protected / private static data): the locator records the enclosing function of every reference.
  29 new data lines. **NF281 D1** is now enforced for every friend line (data and functions): the befriended class must be a PDB
  class (pdb_class_keys.tsv), and a free-function friend must be the row's own agree_pdb self name. 10 already-batched rows failed
  that check and were pulled before landing (`batches/PULLED.tsv`: b1 00497f80 005eefb7 009093f0 00985420 00bb6980 are forced HOLD
  after gating; b5 00403a10 00802370 00a69830 and b6 0055aef0 0094ca80 were taken out before gating). Three LANDED b4 rows carry
  such friend lines (R481-10). A class friend must also be the row's own proven class: the row's tracker status is agree_pdb (or
  rtti_identified) and its pdb_spelling / self name is a member of that class. Two ACCEPT rows failed this and were forced to HOLD
  (b5 0072ab40: agree_unverified, befriends CTCSpecialAbilities into CTCSummonSpell's private static; b6 00865e20: rtti_conflict).
  The seven class friends that remain (b5 006aa2e0, 00a044b0, 00a07980, 00a64530 [rtti_identified], 00a64590, 00a64e20, 00bceb40)
  all pass.
- **Array v scalar data**: a row `extern char g_x[];` bound to the PDB `char` gets `(&Q::M)` (`const_cast<char*>` when the PDB element
  is const): R481-8.
- **One bodiless declaration per class**: a second declaration of the same class in a row is folded into the first (two data members
  of CMemoryAllocatorBase in 00a64530 / 00a64590 / 00a64e20 no longer redefine the class). Duplicate member inserts are deduped.
- **Forward declarations**: a top-level `class Q;` with the PDB class-key no longer blocks the bodiless definition (R481-9).
- **Template-instance stand-ins** (`?GetPItem@?$CIntelligentPointer@V...`): residue (the generator had hard-coded one instance type
  into a template body in 00658ec3; caught on review, never batched).
- **xr2_438** crashed on a SRC_FAIL row and left the batch's xrcheck unrevised (b3); fixed, and `tools/refin481.sh` redoes a gated
  batch's tail. finalize481 now re-claims the lock of every ACCEPT row (a re-finalize had turned a released HOLD row into ACCEPT).

### Prechecks
- clang: every batch row and test (work/pre9.log, pre10.log, pre_t56.log, pre_q2*.log, pre_b6add.log).
- **cl /Zs (ruling D1)**, `tools/zsrun481.sh`, log work/zs_t56.log, all ZS_OK: tests 008330d0, 004a3200, 006be080, 00b2c4e0 (clang
  fails only in VC7.1 `<ostream>` / `<functional>`) and 006c9350 (clang "template specialization requires template<>", which
  VC7.1 accepts; the test is the unchanged HEAD test, so the HEAD error is the same error: NF305 Q2 by analogy). Control: a broken
  file gives ZS_FAIL rc=2 (C2065 / C2059), a good one ZS_OK (work/zs_ctl.log).
- 006ac910 / 00eed6b0 (round-1 test-FAIL rows) are not in any round-2 batch (their lines are residue in gen13), so they were not run.

### q2 (test stub renames)
- 0061b5f0 (b4 test-link hold) moved to b6 with `tests/0061b5f0_test.cpp`: the test's `CTCInventoryQuests_HelperA` stub is now
  `void CTCInventoryQuests::DeactivateSelectedTestQuest(void)`, declared in the test's class. clang PASS.
- 006d8770 (the other b4 test-link hold) is an identity suspect (R481-7), not a stub problem.
- The data testhits in b2 / b5 are self-contained copies (they define the global and their own copy of the function; vland links the
  test alone first), so no q2 is needed for them.

### Census: scope-token candidates (tools/ref_scan.py, round 2)
- The round-1 census picked every landed source naming the member's identifier (`OnCreate`, `Initialise`, `ChangeState` ...), so b6's
  inventory stand-ins came back TOO_MANY (154 .. 1,181 sources) and held 13 rows. A source can only reference `?M@S1@S2@@...` if its
  text also names every scope Si, unless Si is visible through a shared header (any token in rebuild/include): those scopes are not
  required, so the candidate set stays a superset. Only token pasting could hide a scope; no row does that for these stand-in names.
- Empirical check: every address the round-1 census found (REFS lines of b1 7, b3 8, b2 3, b4 1) is in the new candidate set.
- Validation on formerly TOO_MANY symbols: the round-1 scanner (tools/ref_scan_v1.py) with --cap 1000 compiled all 417 identifier
  candidates of GetThingInPrimarySlot@CarryingMethods (126), WriteToFile@CChunkedFileSuperChunkBase (138) and
  ChangeState@CChangingStateComponent_0054c270 (154): NONE for all three, the same as the scope-token census
  (evidence/census_validation_REFS.tsv). Quote-includes in landed sources all resolve under rebuild/include (one exception, math.h).
- With it, TOO_MANY falls from 15 to 1 symbol in b6 (TransferIn, a free function with no scope), 4 -> 3 in b1, 3 -> 2 in b3.
  tools/recensus481.sh reran the census for b6, b3 and b1 and redid their tails (refin481.sh).

### Tracker dry run (final) and the one hold it caused
- Result: split_fixable -> agree_pdb 47, nothing else; agree_pdb 31,044 -> 31,091; T1 1,742 -> 1,695; apply_table 0 misses; no new
  multi-target symbol (evidence/trackdry_final.txt).
- The first final run showed ONE new multi-target symbol: b6 row 006be080 binds `?GetDVDMusicDir@NResourceDirectoryNames@@` to
  0041a3f0 (its self row and the tracker agree), but landed caller 0042ded5 binds the same name to 0041a3d0 (self GetHDMusicDir; five
  identical "Data\Sound\" getters named by TU position). 006be080 is held (batches/PULLED.tsv) and the question is R481-11.

## Names
- Every new name is the tracker's pdb_spelling for the target: T1, i.e. already proven by two sources and bound by the target's self
  row or other callers. No best guesses: BEST_GUESS.tsv is not needed.
- NAME_FIXES.tsv: none found. REJECTED.tsv: none. Rows that would need a different identity are skipped-ruling (R481-3 / R481-7), not
  respelled.
- Screens: 0x00B93DF0 is skipped (NF443: UnloadBoneConfigs is one-source), so caller 00b32820 is held. Callers whose target is in a
  pending RESERVED.tsv are dropped by tools/sel481.py (R480-1).
- Self-name findings from the D1 check (for whoever ports those rows; not used here): 00802370's PDB self name is
  `?StatRegisterClass@CTCTargetingPlayer@@SIXXZ` and 00403a10's is `?GetAsCharArray@CCharString@@QBEPBDXZ` (tracker pdb_spelling);
  both reach their own class's private data, so the friend line disappears once the self name is ported.

## Debt booked (one T3 family line each, for the coordinator)
- r3: every MEMBER / STATIC / DATA row with a bodiless declaration of a class that has an engine header (SHARED_HEADER_AVAILABLE warn).
  Where that warn is a NEW name_gate FAIL line the row is held (b1 007ebbc0, 00aeefe0; b3 00b9e570); where the stand-in's split FAIL
  goes at the same time, name_gate stays NO_WORSE and the row lands with this debt line.
- MODEL (R481-6): rows whose existing local model gained a non-virtual PDB member declaration (none adds a virtual; checked by grep):
  b4 004088e0 007fc6f0 007fc710; b1 00439e00 008a0820 00e03810; b3 004017b0 0040d350 004af670 00581765 00594fdb 00664680 006ebdd0
  008c4810 008f5060 00a44840; b5 00403c20 004bc410 00595582 0074a190 0082d0d0 009914e0 0099e5a0 0099f0a0 009a78d0; b6 0061b5f0.
- R481-8 / R481-9 forms (b5 address-of data, b6 forward-declared bodiless destructor classes), if the coordinator accepts them.

## Coordinator rules applied (2026-11-28)
- Census and definer HEAD compiles take no locks; predef481.sh does not lock.
- R480-1: callers whose target is Codex-reserved are held (sel481.py drops them; pass 25 .. 31 RESERVED.tsv).
- Rows NF482 locks are skipped (sel481.py; ref_scan reports them as locked_not_compiled). All port-blocked lines go to NF482: the
  class-port list is `evidence/CLASS_PORT_FOR_NF482.tsv` (19 rows).
- The data route and the made-up-scope route are standalone scripts: tools/data_route481.py and tools/scope_route481.py.
- Census objects are cached by source hash (work/symcache; tools/ref_scan.py, symcache_seed481.py): b2's census compiled 31 of 34.

## Housekeeping
- The first name_gate run (round 1) wrote $S/wine/ng/{0042f75e,005beb57,00691560,00b54e30,00405350,006ebdd0}, outside my folder.
  clean.py refuses to remove them; left as ruled (R481-5).
- Round 2 slip: two shell redirections wrote /tmp/x7 and /tmp/a1 (my own row lists, no repo content); removed at once by literal path
  (LESSONS.md).
- `batches/ungated_b2` (the round-1 pun batch) is removed: every one of its 30 rows is in the new b2, in the class-port list, or is
  residue (00b86a10, nested edit). b4_hold no longer lists 0061b5f0 (moved to b6; b4_hold/MOVED.txt).
- No git, no writes under /home/user/FableDecomp. Repo tools ran from work/rsroot / work/trk with symlinked sources and copied
  catalog / oracles / table.
- An empty directory tree named `D:\Documents\FableTLC/rebuild/build/landverify` appeared inside my folder at 22:41 (a repo tool's
  Windows default work path, created relative to the cwd); no files in it. Removed with clean.py.

## Next (resume)
1. **Held rows by family** (batches/*_hold/RESULTS.tsv): one-byte DIFFERs from tail `jmp` stand-ins (b4); objgate NOT_EQ from type
   adaptation (b1 0088ed20, 008d03a0, 00985420; b3 00401b80, 008d9220); name_gate WORSE from a new SHARED_HEADER_AVAILABLE warn (b1
   007ebbc0, 00aeefe0; b3 00b9e570: include the engine header instead of the bodiless class when that header declares P); census
   TOO_MANY with the witness in the batch (rerun the census with a larger --cap); NF281 D1 friend rows (self-name / class port first).
2. **Residue-next** in STATUS.tsv: prefail rows (evidence/gen481_PRECHECK_FAIL.tsv), callsite shapes the locator cannot place (CXXConstructExpr,
   macro bodies), nested edits (an objarg call whose argument is a respelled global: 00b86a10).
3. **Destructor-identity suspects** (R481-7) once identity research rules.
4. **q2 tests ready for the next round** (work/q2/): 006c9350 (b6 hold, test LINK_FAIL: the `TransferIn` stub gains
   `CPersistTraitsSLONG::TransferIn`; clang fails on the same pre-existing `template<>` line as HEAD, cl /Zs ZS_OK, work/zs_q2c.log) and
   00595582 (b5 hold, test LINK_FAIL: the test model gains the protected `m_pInstance` plus a test-only accessor; clang PASS). Both rows
   also need their census line resolved (006c9350: `TransferIn` is a scope-less free name, still TOO_MANY).
5. 006ac910 / 00eed6b0 still want a `cl /Zs` test precheck when a later generator run produces lines for them.
