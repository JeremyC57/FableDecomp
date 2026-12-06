# BEH7: run pca + 52 R1-released inline CAIStateGroup Allocs (2026-12-06, Account A)

**R1 in practice** (owner 2026-12-06, "do them the way retail does if possible"): the implicit-ctor form reproduces retail every time it was
tried: the class declares no ctor, the row is /Os (`#pragma optimize("s",on)`) and `return new C;`; cl inlines the implicit ctor as retail does
(`call <base ctor> ; mov [esi],vftable`). BEH7's extra gates (beyond RELOCATION_MATCH): the emitted vftable checked slot by slot against the
spelling bound at each retail slot address (`tools/vtgate.py`); intermediate bases on their header's real-member branch so the base ctor stays out
of line (else cl inlines down to CAIStateGroupBase(): same bytes, wrong call target, caught by strict-leaf RELOC_CONFLICT); gained pick-any copies
EQ / EQ_AMBIG / NOADDR only.

**Headers:** 10 CAIStateGroup_*.h overlays, add-only, unchanged at HEAD since BEH7's base 698a071f5a: `_ONHEROPUSH_ISRUNNABLE`;
`<CLASS>_R1_IMPLICIT_CTOR` (an `#ifndef` around the existing ctor declaration) for StandStill, MinionKidCalledToMother, SetupWares, MinionWander;
`<CLASS>_ALLOC_DECLS` for SeekPerceivedThing, BirdGroundWander, HandyMan, NymphAttack, EarthTroll. hdrcheck2 default / pre-existing macros `=same`;
31 landed includers PASS (MATCH 3, RELOCATION_MATCH 28).

**pca** (land_check pre / land / tracker / pk / rename / witness, `checks/`): 0x008B7F80 -> `??0CCreatureAction_PlayCombatAnimation@@QAE@AAVCThingCreatureBase@@0ABVCCharString@@_N@Z`
(BEH6's owner respell) with its binders 0x009091D0 (Enflame: Target typed CThingCreatureBase per Ego_r / FableWin), 0x009092C0 / 0x009093F0
(PhysicalShield: the row-local CRetailString replaced by FABLE_RETAIL_CCHARSTRING); leaves raw-equal; strict HEADER_POLICY x4 before and after (not
worse, WARNs 34 -> 31); pk 0 NEQ; table: 3 stand-in lines deleted. 0x008B7F80 ends with one spelling. Tracker exactly the 1 expected move,
agree_pdb 33,386. **T3_PORT_QUEUE nf297 (0x008B7F80) and nf293 entry 26 (0x008BB6F0) removed**: nf297 asked for the remaining binders, nf293 for
0x009092C0 to stop passing the stand-in CRetailString; 0x008BB6F0's own pointer-form self is queued separately (`PRIORITY beh7`).

**Batches b1-b7 (`../2026-12-06_landing_beh7_b1`):** 52 inline Allocs, RELOCATION_MATCH strict, tests passing, pk 0 NEQ, vftable gate OK (incl. the
MazeBase 0x0128C1AC / TrollBase 0x0128C008 vftables the intermediate-base rows emit). Object check: leaves in PDB name sets; externals bound or landed
Leafs, except the compiler-generated `??_G<Class>@@UAEPAXI@Z` slot-0 entries (spelling fixed by the PDB class name; NOADDR, byte-equal to retail).
No address gains a second spelling.

## Rulings on BEH7's questions
1. The `R1_IMPLICIT_CTOR` `#ifndef` wrapper is accepted as the add-only R1 form for now; dropping the declaration with the landed out-of-line ctor
   rows (e.g. 0x008FDE1B) belongs to the R1 opt-in follow-up (`pending/2026-12-06_alloc_factories/README.md`).
2. Slot-0 `??_G` entries that read NOADDR where the landed slot-0 row defines a stand-in: accepted; the 20 respells are queued (`PRIORITY beh7`).
3. Rows whose vftable slot points at a landed stand-in: held (13, `HELD.tsv`); their respells are queued.
4. A vftable slot pointing at an unlanded function under its PDB spelling (0x008FFB64 KidWanderNearKids slot 12): accepted.
5. nf293 entry 26: pulled (above); the 0x008BB6F0 self respell is queued.
