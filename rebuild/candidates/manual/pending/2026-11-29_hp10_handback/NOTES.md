# HP10 (2026-11-29): slot lists base first, the two RHP9-2 headers, gen_port bounded, small items

## Setup
- Sandbox: `work/inc_head` (copy of rebuild/include at start; `diff -rq` against the repo at hand-back: equal), `work/inc_new`
  (edited), `work/inc_ctl` (planted vtable control), `work/inc_tok` (planted equiv token). `work/root_{head,new,ctl}` symlink the repo
  with rebuild/include, rebuild/build and work/ pointed into my folder (no .git link).
- Tools: HP9's tools copied with agentHP9 -> agentHP10 and the lock-owner screen HP9 -> HP10. New: `vtlib.py`, `rank_bases.py`,
  `slots.py`, `baseprobe.py` (clang probe of every base body), `vtproof.py` (VC7.1 `??_7` proof), `purecheck.py`, `objsyms.py`,
  `callee.py` (reloc_identity differential + absolute), `clangfail_groups.py`, `fieldmap_groups.py`; gen_port.py gains the overload
  choice (item 4) and a field-kind reason (item 3).
- Rules kept: no git, no rm, nothing written in the repo, no sleep; every grade under `timeout 900`; one VC7.1 job at a time; every
  compiled source passed a clang precheck (evidence/pre/) or, for 0x00DA7830 (clang fails outside the toolchain on its HEAD source too,
  the same error), `cl /Zs` in an earlier call (NF305 Q2). No `__asm` / `naked` / `_emit` in HEADERS.diff `+` lines or any unit row /
  test (grep: 0).

## Item 1: slot lists, base first -> SLOTS.md
- Ranked the bases (evidence/BASE_RANK.tsv). The five top bases with lists (CIVCountedPointeeBase, CAIStateGroupBase,
  CEnginePersistentPrimitiveBase, CEngineInternalPrimitiveBase, CResource; plus CScriptThing) already declare their whole list under an
  existing macro set; the VC7.1 probe proves every slot (EQ / PURE / DTOR / PDB2), a planted swap flags; those headers are not edited
  (RQ1). One base list was written: CCombatSequenceBase (7 short addresses beneath), whose retail slots 1 / 2 / 15 are _purecall but were
  declared non-pure: new opt-in `FABLE_RETAIL_CCOMBATSEQUENCEBASE_VIRTUALS` (HEAD probe 3 DIFF -> new all 19 retail). The rest of the
  bases are in SLOTS.md's not-done table (CEngineInternalPrimitiveOcclusionBase does not compile alone under its macro).
- 0x00B6CA20 end to end: new add-only `FABLE_RETAIL_CENGINELANDSCAPERENDERER_VIRTUALS` (overrides only), probe all-retail; unit
  UNITS/hp10_celr passes every gate (VERDICTS.tsv).
- The short bodies are the derived headers (generated flat); what they need is RQ2.

## Item 2: 0x00747020 / 0x008F09C0 under RHP9-2
- Bare include (`#include "engine/<H>.h"` alone), HEAD v new: CTCStealth.h fails at HEAD (clang: 10 errors, the first CDefPointer.h's
  `define FABLE_RETAIL_DEF_CLASS_BASE` #error; VC7.1: C1189 on the same #error) and at new (5); CTCTavernGameCardBase.h fails at HEAD
  (clang 16) and new (4). Those failures are CDefPointer.h's #error, which the guard does not touch, so the test was rerun with
  FABLE_RETAIL_DEF_CLASS_BASE (the macro the rows define): HEAD still fails (CTCStealth.h 8 errors, `C3DVector` unknown;
  CTCTavernGameCardBase.h 14, CCard.h's size assert), new 2 / 0 (evidence/bare/RHP9_2_DEF_CLASS_BASE.txt). Preprocessed output differs,
  but the include failed at HEAD both ways, so by RHP9-2 the guard is accepted; no per-header opt-in is needed. HEADERS/ carries HP9's two blocks unchanged.
- Both rows regraded on today's tree (HP9's gen_port texts): MATCH PASS HEAD and new, strict MATCH both; objcmp exactly the self.
- Definer link (RHP8-6): namers 0x006AB5D0 (GetSneakingSpeed) and 0x007D5890 / 0x007D5FB0 / 0x007D6870 (SelectCard), compiled at HEAD,
  linked with the unit objects: HEAD 0 duplicates, new 0, planted copy of 0x00747020 +1 (evidence/link/rhp92*.out).
- Rival binder spelling at 0x00747020: `?GetMaxSneakingSpeed@CTCSneakMovement@@QBEMXZ` (witness 0x00664CB0) is in no PDB set. Rather
  than leave 0x00747020 narrowed, 0x00664CB0's local stand-in was respelled to the PDB `CTCStealth::GetSneakingSpeed` (RQ4) and the line
  goes (TABLE_CHANGES.tsv delete; re-derived from the new object: the new pair is `?GetSneakingSpeed@CTCStealth@@QBEMXZ` -> 0x00747020,
  already in the table with witness 0x006AB5D0). Tracker: 0x00747020 closes agree_pdb.

## Item 3: gen_port, bounded (RHP9-1) -> NO_FIX
- ROW_CLANG_FAIL, 51 rows by error text (evidence/ITEM3_CLANGFAIL.tsv): no member named 16; cannot initialize 13; unknown type 8
  (CCharString 5, CWideString 3); redefinition 3; access 3; incomplete type 3; reference bind 3; undeclared identifier 1; no matching
  function 1. Top group 31% < half: no fix.
- FIELD_NO_EXACT_MAP, 61 rows by field kind (gen_port re-run with the kind in the reason; evidence/ITEM3_FIELDMAP.tsv): ptr 28, scalar 19,
  record 13, lock-held 1. Top kind 46% < half: no fix. By real-side sub-shape: padding 26, opaque array 15, K models an inner piece 10,
  no member at the offset 8, bitfield 1.
- So no pilot. Sub-shapes and routes:
  - no member named (16): the body uses stand-in members that are not K data fields (methods, base or derived members). Route: a K-member
    map in gen_port that covers member functions and inherited members, else per-row ports.
  - cannot initialize (13): body locals typed with stand-in pointers (`P *`, `void *`, `SMusicEntry_* *`). Route: retype body locals
    stand-in -> real class in gen_port, behind the same field gate.
  - unknown type (8): a missing prerequisite include. Route: gen_port adds `fable_string.h` (CCharString) or the CWideString header to the
    port's prerequisites when the header names the type; mechanical, 8 rows.
  - redefinition / access / reference bind / incomplete / other (14): per-row ports.
  - padding (26): the header pads bytes the row reads; Ego_r has a member at the offset for 22 of them (CPlayerGui 13, CEnvironment 6,
    CTCHeroStats 4, CThingAICreature 3 ...). Route: per-class header field opt-ins from struct_layouts_egor.tsv (header work, RQ5).
  - opaque array (15): the real member is a composite stored as `unsigned char[N]` (CArray / vector / record). Route: type the member in
    the header, or let gen_port descend into the comment-carried real type.
  - inner piece (10): K's field sits inside a real record (vector `_M_start`, `Data.Raw`, tree header). Route: map by dotted path in gen_port.
  - no member (8) / bitfield (1): layout research.

## Item 4
- **0x00DA7830 (RHP9-4):** only the in-class MsgIsHitBy body respelled; the copy turns EQ at 0x004AAB30. Held on R502-2 (pre-existing NEQ
  leaf-referenced IsAlive copy; RQ3). Measured alternatives in evidence/da7830_variants: adding `operator->` to the local CCPPointerImp also
  turns the copy EQ but adds a non-PDB `??CCCPPointerImp` copy (rejected, R499-3b); three body-only IsAlive forms are 30 / 21 / 25 B
  against retail's 28 (none EQ). 0x004AAB30 is handed back as a pick-any self route (HOLDS.tsv), not as a unit.
- **Overload choice (0x009F2E50):** gen_port now keeps, among same-arity candidates, the declarations whose parameter types equal the
  PDB symbol's (llvm-undname). 0x009F2E50 and its twin 0x009F2E40 go AMBIGUOUS_DECL -> OK and pass every gate (UNITS/hp10_swizzle).
- **0x005EE24B (RHP9-3):** pk against retail. The leaf has no relocations. The new copies are `??A?$vector@J...` EQ at 0x0040F220 and
  size / begin NOADDR (std symbols), none leaf-referenced, so it passes; HP9's port lands (UNITS/hp10_5ee24b).

## Gates, by unit (details in VERDICTS.tsv)
- vland HEAD / new, non-strict and strict (LANDVERIFY_STRICT_HEADERS=1): every ACCEPT row grades MATCH / RELOCATION_MATCH PASS on both
  sides, non-strict and strict, except 0x00664CB0 and 0x00DA7830 (strict HEADER_POLICY both sides: not worse, DEBT.tsv).
- Bytes and symbol table HEAD v new (evidence/objcmp/): leaf raw-equal for every row; DEF delta exactly old self -> PDB self (and, for
  0x005EE24B, the stand-in CExpressionVector copies -> std vector copies); UND unchanged except 0x00664CB0's respelled callee. No unit
  object defines `??_7` / `??_R` (objsyms).
- `??_7` definers: CEngineLandscapeRenderer's table is proven with the VC7.1 probe, HEAD (control: 4 DIFF) v new (all retail); the five
  bases' headers are unchanged; landed definers unchanged because equiv finds 0 differing includers (below).
- equiv_check (copy v copy, S in my folder), text closure of the 4 edited headers = 321 rows (69 headers): HEAD v new 0 differ; a token
  planted in all 4 headers flags 311 of 321. The 10 that do not flag (0x008B0020 0x008B0440 0x008B04C0 0x008B4820 0x008B4F10
  0x00906380 0x00908A20 0x00908B50 0x009092C0 0x009093F0) open none of the 4 headers when preprocessed (cpp -H): their CCombatSequence_*
  headers include CCombatSequenceBase.h only under a macro they do not define, so their input cannot change. pin_asserts: 0 to pin.
- Callee (evidence/CALLEE.tsv): differential pairs_same for 0x00B6CA20 and 0x005EE24B; 0x00747020 / 0x008F09C0 / 0x009F2E50 / 0x009F2E40
  have no relocations; 0x00664CB0's pairs differ only in the respelled callee. Absolute: ??0CCharString -> 0x0099EBF0 is its landed self;
  0x00664CB0's new pair names 0x00747020's new self (landed with the unit); its LowerBound pair (0x004365B0) is unchanged and not landed.
- Old spelling (RHP6-2): every old self scope (CEngineLandscapeRenderer_Methods, C00747020, CQuestCardScreen, C009f2e50, C009f2e40)
  are named by no landed source or test but their own row and test, so the text census settles them. CTCInventoryAbilities_Retail is
  named by 11 other rows, but none declares GetNumAssignedReceivedExpressions; the one other row naming the member, 0x00651B04, was
  compiled and its object references only the PDB `?GetNumAssignedReceivedExpressions@CTCInventoryAbilities@@QBEJXZ` (compiled census).
  CTCSneakMovement (0x00664CB0's old callee scope) is named only by 0x00664CB0's row and test, both respelled.
- Definer link (RHP8-6), evidence/link/: celr (namers 0), rhp92 (4 namers), sw (6 namers), e (1 namer): 0 duplicates HEAD and new, each
  planted copy +1.
- Table lines: the unit rows witness exactly one reloc_bindings line, 0x00664CB0's stand-in line (TABLE_CHANGES delete); the targets'
  other lines (0x006AB5D0, 0x007D5890, 0x009FA140, 0x009FA180, 0x00651B04) already bind the new names.
- Hash-keyed lists: no unit address is in datum_witnesses / einit_anchors / einit_thunks.
- Tracker (evidence/tracker/hp10c.*, baseline and dry run back to back, REPO_STABLE, catalog relabels applied): 5 split_fixable ->
  agree_pdb (0x00747020, 0x008F09C0, 0x009F2E50, 0x009F2E40, 0x005EE24B), 0x00B6CA20 rtti_identified -> agree_pdb; **0 new splits,
  0 narrowed**. (hp10b ran while the repo moved, REPO_CHANGED, so it was rerun as hp10c.)
- T3: one line names a unit address: nf305 line 1079 (address column 0x00661CD0) names 0x00664CB0 in its reason only (binder 0x00713EE0
  calls 0x00664CB0's self, which this unit does not rename). No unit answers it and it reserves nothing.

## For the coordinator
1. Land HEADERS/ (4 files, add-only, 48 `+` lines, 0 removed) with UNITS/hp10_celr, UNITS/hp10_rhp92 (units hp10_ctcstealth = 0x00747020 +
   0x00664CB0 with its TABLE_CHANGES.tsv; hp10_tavernselect = 0x008F09C0), UNITS/hp10_swizzle (two units), UNITS/hp10_5ee24b. Apply
   CATALOG.tsv (3 addresses) before the tracker compare. UNITS/hp10_da7830 waits on RQ3.
2. NAME_FIXES.tsv and DESCRIPTIVE.tsv: empty. TABLE_CHANGES.tsv: 1 delete. DEBT.tsv: 4 lines. HOLDS.tsv: 2 rows.
3. Locks (LOCKS.txt, owner HP10): 8 rows, each one HP10 edited.

## Departures (recorded)
- 0x00664CB0 (the rival binder) and 0x009F2E40 (the Swizzle twin) were added beyond the brief's addresses (RQ4, RQ6).
- A `cl /Zs` of the bare CTCStealth.h include hung at 99% CPU after its fatal C1189; I killed that cl and its script (both started by me),
  and kept the logged C1189 and the clang results as the HEAD evidence. The VC bare include of CTCTavernGameCardBase.h was not run
  (clang shows the same #error at HEAD).
- gen_port (clang) and one clang precheck ran at the same time; no clang tool ran beside a VC7.1 compile.
- GOTCHA candidates: Wine is case-blind, so two probe objects whose names differ only in case collide (vtproof.py lowercases them);
  equiv_check writes `$S/stubinc_equiv`, so run it with S pointing into the agent folder.
