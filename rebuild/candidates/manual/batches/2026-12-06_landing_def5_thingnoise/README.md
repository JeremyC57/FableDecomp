# DEF5: 104 R1-released def-class Allocs + the R5 implicit-ctor unit run (2026-12-06, Account A)

**R1 in practice** (owner 2026-12-06): the implicit-ctor form reproduced retail on every def row DEF5 tried (92 of the 93 `inline` POOL_DEF rows,
R3's 11 classes, R5): no ctor declared, `return new C;`, size pragma after the includes. VC7.1 /Os expands the implicit ctor as retail (base ctor
call, vftable store) and emits the implicit-ctor COMDAT, which reads EQ at retail's out-of-line copy. R3 resolves under R1 with no ctor opt-in.

**Headers:** 76 add-only overlays, each unchanged at HEAD since DEF5's base 82b7bd14e9: `_ALLOC` + `_DEF_VIRTUALS` (Transfer / Copy /
GetSizeofClass, both PDBs + the RTTI slot) on most classes; `_SUBDEF_BASE` on CKickableDef / CCreatureNavigationDef (retail RTTI direct base
CSubDefClassBase, and retail's Alloc calls `??0CSubDefClassBase@@QAE@XZ` 0x0044C0C0; same 0x25-byte base, no member moves; precedent
`FABLE_RETAIL_CSTEALTHDEF_SUBDEF`); `_IMPLICIT_MEMBERS` (x7) hiding the declared copy ctor / dtor / operator= with the default ctor (both PDBs
mark all four compiler-generated; a declared copy ctor suppresses the implicit default ctor); `_IMPLICIT_CTOR` on CThingNoiseDef. hdrcheck2
`=same` for every pre-existing macro except the four known `#error`-path artefacts (AUGMENTATION_PARTICLES, BRIAR_ROSE, HEARING, CHitLocationsDef.h
default; identical with FABLE_RETAIL_DEF_CLASS_BASE). Proof: all 1,275 landed includers regraded, MATCH 167 / RELOCATION_MATCH 1,108, all PASS.

**Run thingnoise_implicit (R5):** the unit 0x0045C5F6 (+ thin rows 0x00455EF0 / 0x0045C5DA) takes `FABLE_RETAIL_CTHINGNOISEDEF_IMPLICIT_CTOR` (one
`#define`); the unit object is identical before and after (15 COMDATs hash-equal incl. relocations, .drectve equal). land_check: pre OK, land 3 / 0
held, tracker 0 moves (as expected), pk 0 NEQ, rename OK, witness 0 missing (control 3/3).

**Batches b1-b10 (`../2026-12-06_landing_def5_b1`):** 104 rows (92 inline, R3's 11, R5's thin Alloc 0x0045C5C1), RELOCATION_MATCH strict headers +
strict leaf, tests passing, pk_all 0 NEQ, vftable slot check 0 mismatches (`??_G` = retail slot 0 on every row), ctor declared 0 times after
preprocessing. Object check: leaves in PDB name sets; externals bound or PDB, except compiler-generated `??_G<Class>@@UAEPAXI@Z` vftable entries
(spelling fixed by the PDB class name; BEH7 ruling 2). 12 new bindings; no address gains a second spelling. 0x0045006B CGuildMasterDef graded at
36 bytes (its null tail precedes `??_G` at 0x0045008F).
**Held:** 0x0045D613 CHeroPostcardGeneratorDef (Ego_r CParentDefClassBase 0x3D vs retail 0x39: packed vector members; not attempted).

## Rulings on DEF5's questions
- **R-DEF5-1: yes.** `_IMPLICIT_MEMBERS` may hide all four compiler-generated special members where both PDBs mark them so ("the way retail does").
- **R-DEF5-2: yes.** The `_SUBDEF_BASE` opt-ins: retail RTTI + retail's Alloc call target are two sources; default output unchanged.
- **R-DEF5-3: yes.** For vftable data COMDATs (not listed by pk_all), the slot-by-slot vftable check plus each `??_7` bound at its retail vftable is
  the proof.
