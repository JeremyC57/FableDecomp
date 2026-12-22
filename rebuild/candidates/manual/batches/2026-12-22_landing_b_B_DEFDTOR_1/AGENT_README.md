# B_DEFDTOR_1: ten def classes get their own destructors, and the four map destructors they call get their names

Account B link-first kit (B7), from sheets DEFDTOR_1 and DEFDTOR_2. Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/B_DEFDTOR_1.tsv`, `logs/HAND.tsv`, `logs/edits.patch`).
Built at edb058a67d, on one throwaway commit that held only the two new headers (the builder takes no new header; the commit was never pushed and is dropped; pre-checks and gate run on plain FullDecomp, `FILES.tsv` adds the headers). Gated at cbeacdba3a.

**Problem.** The destructor rows of these def classes had names of other functions (`CTCInventoryItem_OnDie` in seven rows, `CPatchTesselationEdgeStrip_dtor` in three), so nothing in a link defines the class's `??1`, and the deleting destructors had made-up names.

**Rows (27 renamed or respelt, 3 constructors edited).**

| Class | Destructor | Deleting destructor | vftable |
|---|---|---|---|
| CDegradableDef | 0x0045460A | 0x004545EE | 0x01232D1C |
| CHeroAbilityDef | 0x004560A9 | 0x0045608D | 0x01233974 |
| CSpecialAbilitiesAssassinRushDef | 0x004570B7 | 0x0045709B | 0x0123405C |
| CSpecialAbilitiesEnflameDef | 0x0045775A | 0x0045773E | 0x01234334 |
| CSpecialAbilitiesElectrocutedEffectDef | 0x00457ED6 | 0x00457EBA | 0x01234744 |
| CObjectFamilyDef | 0x0045855A | 0x0045853E | 0x01234A84 |
| CCombatSequenceDef | 0x004588E2 | 0x004588C6 | 0x01234BBC |
| CMaterialDef | 0x00455D44 | 0x00455D28 | 0x012336DC |
| COpinionSourceDef | 0x0045704A | 0x0045702E | 0x01233FF4 |
| NUISystem::CUILocaleGraphicsDef | 0x0045A133 | 0x0045A117 | 0x01235344 |

- `~_Rb_tree` of map<EOpinionReactionType, bool> 0x00451981, map<EOpinion, float> 0x00451A44, map<long, CBlendedParticleEffectSet> 0x0045185F, map<EWorldMapNameGraphic, unsigned long> 0x0045180F, and `clear` 0x0045110C of the first.
- 0x0045A113 `CUILocaleGraphicsDef::GetSizeofClass` takes its class in NUISystem and its virtual spelling (both PDBs). It is slot 20 of the vftable that 0x0045A117 now emits.
- 0x00456CFF (COpinionReactionMaskDef deleting destructor) keeps its name; its call to 0x00451981 takes the new one.

**Names.** The RTTI of each vftable names its class, slot 0 is the deleting destructor, and that is the only caller of the destructor. The destructors are compiler-generated (next section), so no row declares one: the rows make VC7.1 emit the implicit body.
The tree names follow from the Ego_r.pdb member types of the calling classes; no PDB lists the instances, so the five have a `DESCRIPTIVE.tsv` line (two replace the link-only lines of 0x0045185F and 0x00451A44).

**The ten compiler-generated destructors.** The owner's four conditions (EXTRA_RULES, 2026-12-19):
1. PDB flag: `tpi_flags.py '^(CDegradableDef|CHeroAbilityDef|...)$' <pdb>` prints these ten lines in each of Ego_r.pdb, FableWin.pdb and Ego_d.pdb: `~CDegradableDef void () [COMPGEN]`, `~CHeroAbilityDef void () [COMPGEN]`, `~CSpecialAbilitiesAssassinRushDef void () [COMPGEN]`, `~CSpecialAbilitiesEnflameDef void () [COMPGEN]`, `~CSpecialAbilitiesElectrocutedEffectDef void () [COMPGEN]`, `~CObjectFamilyDef void () [COMPGEN]`, `~CCombatSequenceDef void () [COMPGEN]`, `~CMaterialDef void () [COMPGEN]`, `~COpinionSourceDef void () [COMPGEN]`, `~CUILocaleGraphicsDef void () [COMPGEN]`.
2. Retail bytes: read in the exe, none of the ten stores the vftable of its own class. Each frees or destroys its members and goes on to the base destructor.

| Destructor | Bytes | Body |
|---|---|---|
| 0x0045460A | 31 | one free; the inlined base destructor stores 0x01230BA0 (CDefPointeeBase), then jumps to 0x009FC550 |
| 0x004560A9 | 56 | three frees, jump to 0x00430300 |
| 0x004570B7, 0x0045775A | 28 each | one free, jump to 0x00430300 |
| 0x00457ED6 | 39 | two frees, jump to 0x00430300 |
| 0x0045855A, 0x004588E2 | 25 each | one free, jump to 0x00430300 |
| 0x00455D44 | 95 | ~map 0x0045185F, five frees, jump to 0x00430300 |
| 0x0045704A | 41 | one free, ~map 0x00451981 and 0x00451A44, jump to 0x00430300 |
| 0x0045A133 | 33 | one free, ~map 0x0045180F, jump to 0x00430300 |

3. Match: all ten grade RELOCATION_MATCH in the implicit form, and gate steps 5, 6 and 7 are clean.
4. Name: the class is the RTTI class of the vftable whose slot 0 (the deleting destructor) calls the row, and `??1<class>@@UAE@XZ` is the PDB spelling. Ego_r.pdb and FableWin.pdb both list it for eight classes; for CObjectFamilyDef and CCombatSequenceDef only FableWin.pdb does (one PDB).

**Headers.**
- New: engine/COpinionSourceDef.h, engine/CSpecialAbilitiesElectrocutedEffectDef.h (Ego_r.pdb members).
- engine/NUISystem_CUILocaleGraphicsDef.h: add-only opt-in `FABLE_RETAIL_CUILOCALEGRAPHICSDEF_IMPLICIT_DTOR`, off by default: the declared destructor goes. Only 0x0045A133 and 0x0045A117 define it.
- engine/CTCCreatureOpinionOfHero.h: add-only opt-in `FABLE_RETAIL_COPINIONSET_COPY_DECL_ONLY`, off by default: the copy constructor of COpinionSet, declared only (retail calls 0x00477428). Only 0x0045702E defines it: its scaffold copies the class.
- 0x0045185F keeps a local CBlendedParticleEffectSet (four members, Ego_r.pdb): the class has no engine header and only its size counts here.

**Scaffolds.** Each deleting-destructor row holds one function in an unnamed namespace that copies and deletes an object, so VC7.1 emits the vftable and `??_G`. In 0x004588C6 it is an external function that copy-constructs in place, because the test calls it. It uses the implicit copy constructor, because the default constructors are landed strong rows.
0x004545EE copies the base class once, through a `__declspec(novtable)` helper class, before its size pragma, so that its `??_GCSubDefClassBase` equals the home 0x0044F620. The helper is scaffolding only: retail 0x004545EE stores no table itself (it calls 0x0045460A, which stores 0x01230BA0, CDefPointeeBase).

**Copies.** `logs/ALLCOPIES.txt`: the kit's objects gain 25 copies of landed homes, all IDENTICAL. No PK_DEBT line. Step 6b compares 31 landed copies outside the kit: 21 are IDENTICAL to their homes; 10 differ. Those are pre-existing and unchanged, and no code calls them (`DIFFCOPY_OK.txt`).

**Constructor rows.** Nine landed constructor rows emit a vftable and `??_G` copies of these classes, all but 0x004588A5 from local models. In 0x00457E90, 0x0045851D and 0x004588A5 the `??_G` copy also calls a destructor copy that differed from the home (43, 27 and 27 bytes; the homes 0x00457ED6, 0x0045855A and 0x004588E2 are 39, 25 and 25). In 0x0045851D and 0x004588A5 one line before the constructor, `#pragma optimize("s", on)`, makes both copies IDENTICAL to the homes. 0x00457E90 is speed code (16-byte aligned), so it takes the new header instead of its local class and the scaffold of 0x00457EBA under the size pragma. The rows match as before.
The other six (0x0045604D, 0x00457073, 0x00457716, 0x00455CD1, 0x00456FFE, 0x0045A0EE) are not changed: their differing `??_G` copy is not called from code. They are the next step for these classes.

**EXPECTED_MOVES (29).**
- split_unknown to agree_descriptive: 0x00450F50, 0x00450FAC, 0x0045110C, 0x004511F3, 0x0045180F, 0x0045185F, 0x00451981, 0x00451A44.
- rtti_identified to agree_pdb: 0x004545EE, 0x00455D28, 0x0045608D, 0x0045702E, 0x0045709B, 0x0045773E, 0x00457EBA, 0x0045853E, 0x004588C6.
- split_unknown to agree_pdb: 0x0045460A, 0x00455D44, 0x004560A9, 0x0045704A, 0x004570B7, 0x0045775A, 0x00457ED6, 0x0045855A, 0x004588E2, 0x0045A133.
- agree_unverified to agree_pdb: 0x0045A113, 0x0045A117.
Nothing gets worse.

**Tests.** Three tests linked the row under its old name and are replaced: 0x0045855A, 0x004588E2, 0x004588C6. The new ones still link the row's object and check more: the freed pointer, the `this` of the base destructor and the path without storage; for 0x004588C6 both values of the delete flag, through slot 0 of the vftable the row emits.
The other rows' tests are unchanged. They do not link the row: each checks a copy of the body, with stand-in names.

## Landing

- Queue subject: land: B_DEFDTOR_1, ten def classes get their own destructors and the four map destructors they call their names, 27 rows and 3 constructor rows
- Body: 27 rows, three constructor rows edited, two new headers, one add-only opt-in each in engine/NUISystem_CUILocaleGraphicsDef.h and engine/CTCCreatureOpinionOfHero.h, three tests replaced. No order with other kits.
