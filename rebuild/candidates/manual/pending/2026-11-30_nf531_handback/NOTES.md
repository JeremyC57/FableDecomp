# NF531 notes (2026-11-30)

Folder: /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentNF531 (A). Lock owner NF531.
Tools: NF530's tools/, hptools/, tracker/, hp18tools/ copied (agentNF530 -> agentNF531, W501_OWNER NF531); tools/job_link.sh = NF529's (link
binaries in work/<b>/link, only .txt summaries in evidence/link). New: tools/job_probe.sh (+ mkpair + strict vland HEAD v new: a probe passes
on the vland grade), tools/mkaddrs.py (work/addrs.tsv from base1 rec), tools/screen531.py (item 2 text screen -> work/screen2.tsv),
tools/gen531m.py (P4 `_Methods` scope moves), tools/guard531.py (header opt-in macros around a declaration), tools/fin531.py (RESULTS /
UNITS / SELF_SYMBOLS / head/payload.json), tools/rederive531.py (= NF529's rederive529.py).

## HEAD
Brief: 2195e15792 or later. Ref file at start: a83ec69c6a (11:45). base1 tracker (work/trk/base1, REPO_STABLE, agree_pdb 32,113) and every
I1 / P6a grade ran on a83ec69c6a. Coordinator "HEAD moved" -> 02f0f67a16 (NF529 landed: 19 rows). No orig/ file of mine changed (cmp), no
include file changed; reloc_bindings / self_symbols / catalog changed (NF529's rows). Re-derived on 02f0f67a16: see "HEAD move re-check".

## Item 1 (NF530-3): the seven T3-held slot targets -> batches I1 (3 rows) + I1b (0x00478827), each row its own unit: GATED
- Graded as one run of four (work/I1); 0x00478827 split afterwards into batches/I1b because its .drectve differs (NF531-1; the landed
  0x00469AB3 object carries the identical /alternatename line, work/drv). After the split: tracker base2 v u3_I1 3 CHANGED -> agree_pdb;
  base2 v u3_I1b 0x00478827 CHANGED -> agree_pdb + 0x00452E01 SPLIT_NARROWED 3 -> 2; 0 NEW_SPLIT; apply_table --dry I1 HAND add 3, I1b TABLE
  delete 1 + HAND add 1, misses 0, multi 21 = 21. The four lines below describe the joint run.
- Sorted by the sources: straight I1 0x009FBEF0 / 0x009FBF00 (engine/CResource.h, FABLE_RETAIL_DEF_CLASS_BASE, `return ResourceSize`, the landed
  0x009FBF10 form), 0x00458C46 (engine/CMeleeCombatAbilityDef.h under 0x00458C4A's opt-in set, `return sizeof(..)`; #pragma optimize after the
  includes, F519-3); 0x00478827 (engine/CAbilityTrackLevelDef.h, FABLE_RETAIL_DEF_CLASS_BASE + _VIRTUALS as 0x00478AE5, + engine/CPersistContext.h
  Transfer<T>: the callees become 0x00431102's and 0x00452E01's own selves). Not taken: 0x0046244C (header lacks operator=, F531-1),
  0x0045324F (a ctor call target, not a slot; F531-2), 0x008FCEC0 (self already PDB; fold; F531-3).
- vland strict (root_head both): HEAD MATCH x3 / HEADER_POLICY -> new MATCH x3, RELOCATION_MATCH, all PASS (HEAD tests self-contained;
  no tests/). objcmp leaf raw-equal 4 / 4 / 4 / 46 B. .drectve equal 3/4; 0x00478827 gains the VC7.1 /alternatename line of
  ??$Transfer<EHeroAbility> (RULINGS_NEEDED NF531-1).
- pk_all --leaf --addrs: source_a=yes x4; no gained copy besides each self (gained.txt).
- Definer link (EXPECT_link.txt first): X = emitters 0x00456851, 0x00458C4A, 0x00478855. unit 0 -> 0; control exactly +1 (planted strong
  ?GetUnloadableMemory@CResource@@UBEKXZ). As stated.
- name_gate: FAIL(1) x3 / FAIL(5) -> PASS x4.
- Slots (witness501s slots_obj on fresh HEAD emitter objects, derive v base1): 4 missing / other_spelling pairs -> 4 HAND adds (witnessed by
  the emitters). The derive also lists 0x0046244C's Copy pair: not added (R527-1: its self is still the stand-in).
- Table: TABLE delete of ?Transfer_00452e01 (0x00452E01; the new pair already recorded under 00469ab3, NF517). apply_table --dry at a83ec69c6a:
  TABLE {'delete': 1}, HAND {'add': 4}, misses 0, multi 21 = 21.
- Census (evidence/census.txt): every old spelling only in its own row and self-contained test; no rewitness.
- Tracker (EXPECTED_MOVES first): base1 v u_I1, REPO_STABLE: 4 rows rtti_identified -> agree_pdb; 0x00452E01 SPLIT_NARROWED 3 -> 2
  (split_unknown); 0 NEW_SPLIT; agree_pdb 32,113 -> 32,117. As stated.
- Layout (tools/layout523.py): HEAD has no class model (free functions on byte pointers / CVillagerInteractionsDef view): NO_DUMP on HEAD;
  new sizeof 0x1C / 0x7C / 0x48 = the header asserts (Ego_r); touched offsets +0x14 and +0x3C/+0x40/+0x44 equal to HEAD's raw offsets.
- T3: nf324 lines for 0x00458C46 / 0x00478827 / 0x009FBEF0 / 0x009FBF00 answered (T3_PULL.tsv close). nf287 0x0045324F, nf324 0x0046244C,
  nf386 0x0045473A, nf476 0x008FCEC0 stay.

## Item 2: P6 family CScriptGameResourceObjectScriptedThingBase -> batch P6a (9 rows, each its own unit): GATED, ready
- Screen (tools/screen531.py -> work/screen2.tsv): 558 rows with t3 empty + hdr_declares y; 475 pass (out: T3 file mention 70, HOLDS 8,
  hold 7, claim 4, not open 3, rtti_conflict 3, in_flight 2); `clean` (every non-self spelling already = pdb_target) 437.
- Coordinator split (NF532 started): klass >= "CF" is mine, < "CF" NF532's.
- Probe 0x007E7300 (vland MATCH, leaf raw-equal 15 B), then the family: the slot forwarders on an `Inner` view -> the header virtuals
  (FABLE_RETAIL_BASE_OBJECT + engine/CCountedPointer.h; the landed 0x007E72F0 / 0x007E7390 / 0x007E7450 form).
- vland strict: HEAD HEADER_POLICY x9 -> MATCH PASS x9. Leaf raw-equal 15 B x8, 17 B (0x007E7340). .drectve equal 9/9.
- pk: source_a=yes x9; gained only the pick-any ?Get@?$CCountedPointer<..ScriptedThingBase> (NOADDR, leaf n reach n: R524-1).
- Definer link: X = the ??_7 emitter 0x007E7640. unit 0 -> 0; control exactly +1 (planted strong MoveToThing). As stated.
- name_gate FAIL(3) x9 -> PASS x9. Table: the rows witness no reloc_bindings line (vtable tail calls); the emitter's slot pairs for the nine
  targets are other_witness (the NScript callers' lines): no table change, no HAND line.
- Census: each old int-parameter spelling only in its own row (+ self-contained test); no table line binds it.
- Tracker: base1 v u_P6a: 9 SPLIT_CLOSED split_fixable (2) -> agree_pdb (1); 0 NEW_SPLIT; agree_pdb 32,113 -> 32,122. As stated.
- Layout: HEAD's row-local class is a 12-byte truncated view (char pad[8]; Inner* f8) with no vfptr; the header class is 16 bytes (Ego_r 0x10):
  literal DIFF; the one touched offset (+0x08, PImp.Data) is equal (RULINGS_NEEDED NF531-2, as NF530-5).

## Item 2: P4 `_Methods` scope moves -> batch P4m (1 row ready, 2 held); stop rule met
- tools/gen531m.py: shape name/rest/methods (the self ?N@X_Methods@@.. and the PDB ?N@X@@.. differ only in scope), 18 rows with klass >= CF;
  remove the `struct X_Methods : X {..};` view, respell X_Methods -> X. 0x009F3470 / 0x009F3FF0 (inline Unlock helper in the view) and
  0x00789C90 (`#define X XLayout` carrier) set aside.
- vland probe p4m: 16/16 compile failures (C2039): the flattened default header branch has the fields only; the members are declared under the
  class's retail opt-ins. tools/guard531.py added each declaration's #if stack: 3 of 14 compile (one compile, 0x007899E0, hung past 900 s);
  the rest need the retail branch's prerequisites (a port, not a rename).
- 0x009F9DE0 CTexture::Unlock (FABLE_RETAIL_CTEXTURE + _LOCK): vland HEAD MATCH -> new MATCH PASS; leaf raw-equal 16 B; .drectve equal; pk
  source_a=yes, nothing gained; link (run 2, EXPECT stated) unit 0, control +1; name_gate FAIL(3) -> FAIL(1) (LOCAL_CLASS IDirect3DTexture9,
  HEAD's too); no table line; census: the old spelling only in this row; tracker base2 v u2_P4m: SPLIT_CLOSED split_fixable (2) -> agree_pdb,
  0 NEW_SPLIT; layout literal DIFF (HEAD flat packed view v the retail bitfields; sizeof 8 both, +0 equal: NF531-2).
- 0x009F2EC0 / 0x009F2F10 (CSurface, + FABLE_RETAIL_CSURFACE_COPYTOMEMORY_PASS26 for the inline Uninitialise, IDirect3DSurface9 completed
  before the include): vland MATCH, leaf raw-equal 65 / 66 B, .drectve equal; held on the definer link (+2: pick-any Uninitialise v the landed
  strong 0x009F2E20; NF531-3). held_rows/P4m, HOLDS.tsv.
- Stop rule: for the P4 `_Methods` shape only (18 rows, 1 ported). Item 2 as a whole stopped on budget, not on the stop rule: P6 has one
  measured family (P6a, 9 of 9) and the rest of the klass >= CF pool is unmeasured (FAMILY_YIELD.tsv pool-accounting line: 93 P6 retypes,
  53 + 12 non-member-form selves, 23 + 18 P4 restdiff / otherscope, 15 different-name, 19 non-clean).

## HEAD move re-check (02f0f67a16, then 4dcead7a1b at the re-run)
- orig/ of every batch row cmp-equal to the tree; no include file newer than base1; base2 tracker on 4dcead7a1b (REPO_STABLE, agree_pdb
  32,134). Re-run u2_I1 / u2_P6a / u2_P4m v base2: the same moves as on base1 (I1 4 CHANGED + 0x00452E01 SPLIT_NARROWED; P6a 9 SPLIT_CLOSED;
  P4m 1 SPLIT_CLOSED), 0 NEW_SPLIT. apply_table --dry re-run on 4dcead7a1b: I1 TABLE {'delete': 1}, HAND {'add': 4}, misses 0, multi 21 = 21.
  NF529's changed rows (0x0056E3E0, 0x0069DF50, 0x009EA230, 0x008571A0, the B1 ??_G rows incl. 0x004664FF ??_GCResource) are named by none
  of my rows; no reloc_bindings line of a CResource slot was added by that landing.

## Other queue lines the batches answer (not T3)
- NAME_FIXES_QUEUE.tsv: line 570 (0x007E7300 MoveToThing UAE spelling) and the mig5 line (0x007E7300 / 0x007E7320 / 0x007E73F0 among the STB
  slots: "the QAE spellings ... the UAE spellings in the header") are answered by P6a for those three addresses (the line also lists rows not
  in P6a: 0x007E7360 0x007E7390 0x007E7410 0x007E72F0 0x007E7310 0x007E73D0). land1011by (0x00452E01 callee spellings) loses its
  ?Transfer_00452e01 stand-in with I1.

## Hand-back
- Ready: batches/I1 (3 rows), batches/P6a (9 rows), batches/P4m (1 row); batches/I1b (1 row) ready subject to NF531-1. Held: held_rows/P4m
  (2 rows, HOLDS.tsv). tracker/EXPECT_I1.txt, EXPECT_trk*.txt are NF530's copied files (its own I1), not this run's.
- R484-1: NF530-5 covers P4m 0x009F9DE0 (names / types only); P6a differs in sizeof (truncated HEAD view): NF531-2.
- EXPECTED_MOVES.tsv (all three), T3_PULL.tsv (4 closes, I1), FAMILY_YIELD.tsv, FOLLOWUPS.tsv (F531-1..3), RULINGS_NEEDED.tsv (NF531-1..3).
  relabel.tsv / CATALOG.tsv empty (catalog names already right), DESCRIPTIVE.tsv / DATUM_WITNESSES.tsv header only (every name is in Ego_r
  and FableWin, CTexture::Unlock in Ego_r).
- The rows rest on: I1 0x00478827 on NF531-1 (drectve); P6a and P4m 0x009F9DE0 on NF531-2 (layout literal DIFF).
