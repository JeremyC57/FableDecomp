# NF513 notes (2026-11-30)

Setup: NF512's tools/ and tracker/ copied into this folder (agent paths and lock-owner strings respelled to agentNF513 / NF513);
HP18's tools in hp18tools/ (agent paths respelled). Base tracker run work/trk_base0 (tools/base512.sh, tracker/ns512.py regenerated
from today's tree): agree_pdb 31,907 (equals the NF512 landing README), split_fixable 4,145.
LANDVERIFY_WORK is set inside this folder for every compile (env.sh's default is the shared lane dir).

## Item 1: the CCreatureAction destructor-family census (R512-3) -- CENSUS_CCA.tsv, a table only (nothing generated, no locks)
- Census set by retail address, not class name (tools/cca513.py, evidence/i1/static.json): per class the RTTI vftable and its slots
  (rtti-vtables-full.tsv), every retail function that stores that vftable (capstone `mov [mem], imm32` over the functions whose bytes
  hold the address), reloc_bindings lines on the vftable or a store function, rows citing the vftable hex, catalog Module rows and text
  namers, plus 0x008AC330 (SitDown's slot 0, not one of the nine). 115 landed rows.
- Compile-only census (no locks): clang precheck 112 PASS, 3 FAIL outside toolchain headers (0x0078B640, 0x007ED170, 0x007ED870) then
  cl /Zs ZS_OK for those three (work/pre_i1.log, work/zs_i1.log; RHP7-2 / D1); tools/tcensus504.sh i1 (recheck.py + vland
  --recheck-landed, catalog flags): 115 / 115 PASS (13 MATCH, 102 RELOCATION_MATCH). tools/cen513.py reads every `??_7` / `??0` / `??1` /
  `??_G` / `??_E` symbol per object (def kind or UND) and maps the leaf's relocations with reloc_identity.check (evidence/i1/SYMS.tsv);
  tools/emit513.py the emitted tables' slot counts and how each emitter gets the class (EMITTERS.tsv); pk_all `--leaf` with an
  `--addrs` map (??_G / ??_E -> slot 0, ??1 -> the out-of-line ~X) on every object that defines a copy (PK_DTOR_COPIES.txt).
- Findings:
  - All nine slot-0 / ~X bodies are implicit destructors (no vptr store, DTOR_VTSTORE.tsv); the vftable stores are the ctors and copy
    ctors (and SitDown's Clone, which inlines its copy ctor). Every `??_7CCreatureAction_<X>@@6B@` emitter but one is a row-local model
    with a 1- or 2-slot table; the one exception, 0x0092DA20 (GetInBed's header branch), emits the full 70 slots (the reader control).
  - pick-any ??_G copies: EQ at slot 0 from the full ctor rows (54 B), NEQ (30 B) from the copy-ctor rows' short models in 6 classes.
  - Out-of-line ~X rows exist for GiveItemToThing 0x00628EE0 and ShowItemToThing 0x007ED750 (agree_pdb), HeroLoadRangedWeapon
    0x0078AB20 and PlayIntoLoopOutOfAnimation 0x0057A545 (stand-in CAggregate selves), and SitDown 0x008ABAA0 (the binder).
  - Ctor rows not agree_pdb: ShowItemToThing 0x007ED780, PlayIntoLoopOutOfAnimation 0x00842740 / 0x00842960, LearnExpression
    0x00843470, Drink 0x00843510, DowseFire 0x00843790, SitDown 0x008AB9D0.
  - CCreatureActionBase.h's retail branch declares 70 slots = retail 0x01259D24 (69 `virtual` lines + CBaseObject's 2). 7 inherited
    slots have stand-in selves in every class (shared line); own-slot gaps: GetInBed slot 3 0x00848DB0, PlayIntoLoop slot 57 0x0084A860.
  - SitDown's second source (evidence/i1/SITDOWN_2ND*.tsv): no vftable store in 0x008ABAA0, no caller in a SitDown slot, but in all 7
    callers the destroyed object is the one the caller built with 0x008AB9D0 (which stores SitDown's RTTI vftable): a construction
    link. Ruling R513-1.
- Order (fewest blockers): GetInBed 3, GiveItemToThing 3, HeroLoadRangedWeapon 3, DowseFire 3, PlayIntoLoopOutOfAnimation 4,
  LearnExpression 4, ShowItemToThing 4, Drink 4, SitDown 5 + identity. Route for GetInBed in the table's `route` line (port the two
  ctor rows onto the header's retail branch, respell slot 3, then the binder; header lane, R507-2 gates).
- Headers: GetInBed / PlayIntoLoop / SitDown / DowseFire retail-sized by assert; GiveItemToThing's branch has no assert;
  HeroLoadRangedWeapon's asserts are on its flat branch only; ShowItemToThing / LearnExpression / Drink have none (Ego_r layouts exist,
  RHP12-2). SitDown's retail branch and PlayIntoLoop's default declare a user dtor although retail's ~X is implicit (PlayIntoLoop has
  the IMPLICIT_DTOR opt-in). DowseFire's VIRTUAL_MODEL branch has byte-array members, so it cannot emit retail's ??_G.

## Item 2: the r449d leaf-referenced NEQ count (RHP17-3) -- R449D_NEQ.tsv, a count only
- The 68: HP18's r449d_nplayergui_count.tsv rows with head_warnings 0. Rerun of HP18's count tool on today's tree
  (evidence/i2/r449d_count_today.tsv): still 221 grow / 68 flip_from_clean, the same 68 addresses; all 68 still flip (0x00439070 lost
  only the CDrawStatUpdates line, which HP18 landed, and still gains 16 others).
- Leaf per row: the `// Leaf:` line (44) else the rec dump's self_leaf (24); never self_symbols.tsv. pk_all TSV columns checked in
  its FIELDS tuple: col 8 = leafref (col 7 is catalog_len).
- HEAD objects: clang precheck 69 / 69 PASS (work/pre_i2.log, the 68 + the control); tools/tcensus504.sh i2 (recheck.py + vland
  --recheck-landed, catalog flags, LANDVERIFY_WORK in this folder): 69 / 69 PASS (5 MATCH, 64 RELOCATION_MATCH). tools/pk513.sh: pk_all
  `--leaf=<leaf>` per object; every `# leaf` line names the row's self (69 / 69).
- Control: 0x007E2F00 (HOLDS R506-4: the Rotate copy at 0x00A13C60, NEQ and leaf-referenced) reads 1: the reader is not blind.
- **Total: 25 leaf-referenced NEQ copies in 10 of the 68 rows** (these 10 would become R502-2 holds if r449d mapped
  `NPlayerGui_<Class>.h`; the other 58 would be plain HEADER_POLICY debt, RHP6-1). Rows: 0x00649E8B 2, 0x0064BE45 1, 0x0064F93F 2,
  0x0064F9A7 2, 0x0064FA0F 2, 0x0064FA77 2, 0x0064FADF 2, 0x00651B04 4, 0x00652FA4 7, 0x00655EEA 1. Families: CVectorMap<ETCInterfaceType,
  CTCBase*>::LowerBound (0x004365B0 x4, 0x006804C0, 0x0040F020), bitset<276>::test 0x00410DE0 x3, vector<CEnginePrimitiveHandle>
  resize / erase (0x00443F90 x2, 0x00440D70 x2), the CDrawQuestInfo CCountedPointer converting ctors / ctors (0x00654B7B..0x00657176,
  one per element type), ~CCountedPointer<CQuestInfoElement> 0x0043E1C0, ~CIntelligentPointer<CParticleEmitter> at 0x00A01C10. All
  are pick-any copies. NEQ copies in all: 69 over the 68 (not leaf-referenced: 44).

## Coordinator message (mid item 3)
- HP19 landed f24492b634 (rows 0x00686240, 0x0057D8BE, 0x00441B90, 0x00442CC0; no header). None of them is in item 1's census set,
  item 2's 69 objects or item 3's census (grep of the three address lists): those caches stand. The tracker base is regenerated
  (mkns502 of today's naming_status.py) and both sides rerun for item 3's dry run. HP20 (lock owner HP20) holds the 11 CDraw* drawers'
  rows and 0x0056FAD7: none is mine; item 2 took no locks.
- Owner ruling (one-PDB names: use the name, note it, no descriptive line): G1's new self is in both sets, so no line either way.

## Item 3: batch G1, 0x006AFDE0's GetAirResistance respell (HP16 NAME_FIXES) -- 3 rows, ready on ruling R513-2
- PDB: ?GetAirResistance@CTCPhysicsBase@@QBEMXZ in Ego_r (egor_pdb_names line 14163) and FableWin (line 67183); Ego_d has no line.
  rebuild/include: 0 hits for the identifier (no declaration, no inline body, no macro).
- Real binders first (before any lock): tools/callers512.py 006afde0 -> 3 rel32 sites: 0x008E5670, 0x008E5FB0 (not slots) and
  0x00724010 (CTCPhysicsStandard slot). 0x008E5FB0 is a binder the table never recorded (R495-2). Compile-only census of every row
  whose text names the identifier (25 word hits) + the two `CTCPhysicsBase_GetAirResistance` substring rows (0x00662190 / 0x00670000):
  clang precheck 27 / 27 PASS, tcensus504 27 / 27 PASS; symbol hits (batches/G1/evidence/CENSUS_HITS_HEAD.tsv): 0x006AFDE0 defines
  QAE; 0x008E5670 and 0x008E5FB0 bind QAE UND; 0x00724010 binds ?GetAirResistance@CTCPhysicsStandard@@QAEMXZ UND; 0x00662190 defines
  the unrelated free ?CTCPhysicsBase_GetAirResistance@@YIMPBVCTCPhysicsBase@@@Z; no object has the QBE spelling. 0x008E5F00 declares
  the member but never calls it (no symbol). src/tier0/air_resistance.cpp is not a row: an early harness with a free __fastcall
  GetAirResistance (stale 0x00662030 comment, F513-5); it binds nothing here.
- R512-1 recall control: include declarations only (0); the namer grep list is the census list; both reloc_bindings witnesses
  (0x008E5670, 0x00724010) are in it. Old spelling census: exactly the unit's three objects. ref_scan505 (24 rows): old REFS
  0x008E5670 / 0x008E5FB0 only, new NONE.
- Stop rule: 0x00724010 reaches the member through its local `struct CTCPhysicsStandard : public CTCPhysicsBase` on the shared
  CTCPhysicsBase.h flat VIRTUALS view; the PDB spelling needs the member declared in the header's CTCPhysicsBase. Not locked, not
  edited; route in FOLLOWUPS F513-1 (a new add-only GETAIRRESISTANCE opt-in in GETMASS's form on both branches).
- Edits (batches/G1/rows): 0x006AFDE0 gains `// Leaf: ?GetAirResistance@CTCPhysicsBase@@QBEMXZ` and `const` on its declaration and
  definition (row-local model only); 0x008E5670 and 0x008E5FB0 declare the member const in their local CTCPhysicsBase models (R490-5:
  string-equals the PDB name). Tests unchanged (self-contained; no row include). Locks: HEAD tests prechecked (pre_i3.log) before
  claiming 0x006AFDE0 / 0x008E5670 / 0x008E5FB0; new rows clang PASS (pre_G1.log).
- Gates (tools/chain511.sh G1; logs work/*_G1*, evidence in batches/G1/evidence):
  - vland HEAD = new: 0x006AFDE0 MATCH, 0x008E5670 / 0x008E5FB0 RELOCATION_MATCH, both sides; WINS 3.
  - objgate (gate505) ALL_EQ for all three under the rename. Leaf raw-equal: 0x006AFDE0 RAW_EQUAL (leafraw511); the two binders have
    no Leaf line, so their rec self was compared directly (tools/leafeq513.py): RAW_EQUAL (bytes, characteristics, relocation list).
  - Layout (layout505): CTCPhysicsBase SAME, sizeof 60 -> 60 (a const letter on a non-virtual member).
  - Strict (r449d): HEADER_POLICY both sides, the same 6 SHARED_HEADER_AVAILABLE lines (RHP6-1; DEBT_BY_CLASS). pk_all `--leaf` on all
    three new objects (strict-debt rows): 0 NEQ copies leaf-referenced (only NOADDR C3DVector inlines, leafref n). The one pvr NEQ on
    0x008E5FB0 is its own leaf read at 0x004C7AC0, the other address of ?AddToRenderList@CThing@@QAEXXZ (HEAD too; F513-2).
  - name_gate NO_WORSE (0x006AFDE0 3 -> 2: the split FAIL goes). newname491: 0 conflicts. embren505: 0 derived names.
  - Callee differential and absolute PASS (rgate507; data included); `??_7` / `??_G` definers PASS with the planted control FLAGS.
    xrcheck / xr2 BAD only on the self row (F512-5: a self is no relocation of its own leaf); the two binders OK.
  - Definer link (stated first, evidence/deflink_expect_stated.txt): HEAD 0 dups, new 0 dups, QAE RESOLVED_TO_GONE, QBE defined by
    0x006AFDE0; the CTCPhysicsStandard spelling unresolved both sides (HEAD debt); plant +1 (LNK4006 on QBE), as stated.
  - Table: TABLE_CHANGES replace line 25142 QAE -> QBE (target 0x006AFDE0, witness 0x008E5670), re-derived from the new object
    (TABLE_DERIVED: GONE + add); 0x008E5FB0's binding is the same pair (no second line); line 35045 (0x00724010) unchanged. The four
    other sidecar bindings reproduce. No HAND_TABLE_CHANGES.
  - Hash-keyed lists: none name the three rows (datum_witnesses / einit_anchors / einit_thunks). SELF_SYMBOLS.tsv replaces line 8254.
    No T3 line (address or unit column) names any of the four addresses. No catalog change, no descriptive line (two-set name).
  - lint499 OK (accept 3, table 1); origcheck506 0 stale; head/payload.json = the HEAD recheck payload (equal to orig/).
- Tracker dry run (base regenerated after HP19: agree_pdb 31,909; ns512 from today's naming_status.py; A = tree, B = overlay):
  expected agree_pdb unchanged, 0x006AFDE0 still two spellings (QBE || the CTCPhysicsStandard stand-in), no other rec. (This
  expectation was not written to a file before the run: a departure.) Observed: exactly 1 changed rec, 0x006AFDE0 split_unknown ->
  split_fixable (T3 -> T1; the tracker now sees the PDB spelling because the self carries it, F513-3), still 2 spellings; 0 new splits;
  agree_pdb 31,909 = 31,909; split_unknown -1, split_fixable +1.

## After review (before hand-back)
- Item 2 recount: 24 distinct (row, symbol) leaf-referenced NEQ copies, all verdict NEQ (no NEQ_AMBIG), on 25 pk lines; still 10 rows.
- Item 1 shared slots measured: hp18tools/vtread.py on 0x0092DA20's 70-slot HEAD table reads 0 DIFF (DTOR 1, EQ 33, PDB2 36); the 7
  stand-in base slot selves read EQ by RTTI name, so they block no probe; in a definer link they stay unresolved (as at HEAD):
  ruling R513-3 (step 0 or carried debt). GetInBed's route rows checked by retail callers (CALLERS_GETINBED.tsv): 0x0092E300's only
  caller 0x0092DA20 and 0x0092E810's only caller 0x0092E7E0 are both in the 115-row census; slot 0 and slot 3 have no rel32 callers.
  HeroLoadRangedWeapon 0x0078AB20 and PlayIntoLoop 0x0057A545 are marked identity one-source (binder spellings only, R497-1).
  SITDOWN_2ND_WINDOW.tsv trimmed to the span from each ctor call to the 0x008ABAA0 call.
- G1: `.drectve` equal HEAD v new for all three objects, section lists equal (batches/G1/evidence/DRECTVE.txt). R512-1 namer grep
  written to batches/G1/evidence/NAMER_GREP.txt (25 rows, 1 tier0 file, 6 tests, 0 include hits). HOLDS line 49 (006afde0) is answered
  in part: what remains is 0x00724010 (F513-1).
- Tracker pair rerun after the coordinator's one-PDB commit (descriptive lines removed; base agree_pdb 31,932): the same single move,
  0x006AFDE0 split_unknown -> split_fixable, 1 changed rec, 0 new splits, agree_pdb 31,932 = 31,932 (trkcmp_G1b.txt).
- Tools: cen513 / emit513 / leafeq513 / pk513 load pk_all.py from hp18tools/ (HP18's tools, agent paths respelled); hand back
  hp18tools/ with tools/. work/ holds oracle.tsv files (recheck payload dirs) and is not part of the hand-back.

