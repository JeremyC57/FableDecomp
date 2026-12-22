# DEFDTOR_1: seven def classes: destructor and deleting destructor

## Names
- 0045460a ??1CDegradableDef@@UAE@XZ. Sources: Ego_r.pdb and FableWin.pdb (both COMPGEN), RTTI slot 0 of the one caller.
- 004560a9 ??1CHeroAbilityDef@@UAE@XZ. Sources: Ego_r.pdb and FableWin.pdb (both COMPGEN), RTTI slot 0 of the one caller.
- 004570b7 ??1CSpecialAbilitiesAssassinRushDef@@UAE@XZ. Sources: Ego_r.pdb and FableWin.pdb (both COMPGEN), RTTI slot 0 of the one caller.
- 0045775a ??1CSpecialAbilitiesEnflameDef@@UAE@XZ. Sources: Ego_r.pdb and FableWin.pdb (both COMPGEN), RTTI slot 0 of the one caller.
- 00457ed6 ??1CSpecialAbilitiesElectrocutedEffectDef@@UAE@XZ. Sources: Ego_r.pdb and FableWin.pdb (both COMPGEN), RTTI slot 0 of the one caller.
- 0045855a ??1CObjectFamilyDef@@UAE@XZ. Sources: Ego_r.pdb and FableWin.pdb (both COMPGEN), RTTI slot 0 of the one caller.
- 004588e2 ??1CCombatSequenceDef@@UAE@XZ. Sources: Ego_r.pdb and FableWin.pdb (both COMPGEN), RTTI slot 0 of the one caller.

## Rows to edit (14; symbols and opt-ins: rows.tsv)
- 0045460a (draft, NOT compiled: /opt/fable_lane/sr/sheets/DEFDTOR_1/src/0045460a.cpp): ~CDegradableDef: implicit destructor on the shared header (Degradations (+0x30) is freed, the vftable store is the inline ~CDefPointeeBase of the base).
- 004545ee (draft, NOT compiled: /opt/fable_lane/sr/sheets/DEFDTOR_1/src/004545ee.cpp): ??_G of the same class, slot 0 of vtable 0x01232d1c.
- 004560a9 (draft, NOT compiled: /opt/fable_lane/sr/sheets/DEFDTOR_1/src/004560a9.cpp): ~CHeroAbilityDef: implicit destructor on the shared header (the three vectors (+0x80, +0x70, +0x60) are freed).
- 0045608d (draft, NOT compiled: /opt/fable_lane/sr/sheets/DEFDTOR_1/src/0045608d.cpp): ??_G of the same class, slot 0 of vtable 0x01233974.
- 004570b7 (draft, NOT compiled: /opt/fable_lane/sr/sheets/DEFDTOR_1/src/004570b7.cpp): ~CSpecialAbilitiesAssassinRushDef: implicit destructor on the shared header (DashDistance (+0x80) is freed).
- 0045709b (draft, NOT compiled: /opt/fable_lane/sr/sheets/DEFDTOR_1/src/0045709b.cpp): ??_G of the same class, slot 0 of vtable 0x0123405c.
- 0045775a (draft, NOT compiled: /opt/fable_lane/sr/sheets/DEFDTOR_1/src/0045775a.cpp): ~CSpecialAbilitiesEnflameDef: implicit destructor on the shared header (RadiusOfEffect (+0x98) is freed).
- 0045773e (draft, NOT compiled: /opt/fable_lane/sr/sheets/DEFDTOR_1/src/0045773e.cpp): ??_G of the same class, slot 0 of vtable 0x01234334.
- 00457ed6 (draft, NOT compiled: /opt/fable_lane/sr/sheets/DEFDTOR_1/src/00457ed6.cpp): ~CSpecialAbilitiesElectrocutedEffectDef: implicit destructor on the new shared header engine/CSpecialAbilitiesElectrocutedEffectDef.h (HighlightColor (+0x54) and Color (+0x48) are freed).
- 00457eba (draft, NOT compiled: /opt/fable_lane/sr/sheets/DEFDTOR_1/src/00457eba.cpp): ??_G of the same class, slot 0 of vtable 0x01234744.
- 0045855a (draft, NOT compiled: /opt/fable_lane/sr/sheets/DEFDTOR_1/src/0045855a.cpp): ~CObjectFamilyDef: implicit destructor on the shared header (Objects (+0x3C) is freed).
- 0045853e (draft, NOT compiled: /opt/fable_lane/sr/sheets/DEFDTOR_1/src/0045853e.cpp): ??_G of the same class, slot 0 of vtable 0x01234a84.
- 004588e2 (draft, NOT compiled: /opt/fable_lane/sr/sheets/DEFDTOR_1/src/004588e2.cpp): ~CCombatSequenceDef: implicit destructor on the shared header (ActionList (+0x54) is freed).
- 004588c6 (draft, NOT compiled: /opt/fable_lane/sr/sheets/DEFDTOR_1/src/004588c6.cpp): ??_G of the same class, slot 0 of vtable 0x01234bbc.

## Settled: do not decide again
- Forms are landed ones: the destructor as 0x004E13DF and 0x00458111, the deleting destructor as 0x00456851, 0x0045896B and 0x004582BA. The size pragma stands behind the includes and is not trailing.
- Do not make the ??_G rows thin rows of the constructor rows: that route (gthin) is not approved, and most constructor rows model their vectors as structs without a destructor.
- The constructor rows are not edited. Their objects already emit a ??_G copy (definer index: 0045604d, 00457073, 00457716, 00457e90, 0045851d, 004588a5; the last three also a ??1 copy at speed) that calls the base destructor instead of the class's own. If the pre-check compares those copies with the new home, the README lists them as copies that were there before this kit; a port of the constructor rows to the headers is a separate kit.
- The tests of these rows include stand-in names; write them against the new class as the landed pairs do (0x004E13DF, 0x00456851).
- 0045460a: engine/CDegradableDef.h without FABLE_RETAIL_CDEGRADABLEDEF_ORIGINAL_FUNCTORS declares no destructor; do not define that macro.
- 00457ed6 and 00457eba: a local class model in two files of one kit is refused now (local_models.py), so the class moves into a NEW header: copy hdr/CSpecialAbilitiesElectrocutedEffectDef.h to rebuild/include/engine/ (the text of the landed constructor and Alloc rows, nothing else). The landed rows that model the class themselves are not edited.

## Read or inferred
- Read: all 14 rows, the seven headers, the retail disassembly of the seven destructors (freed offsets = header offsets), the constructor rows (vtables), the type records of both PDBs.
- Inferred: that the opt-ins used for the destructors (which declare the overrides) change nothing in the destructor bytes; without them the class is abstract, which also works for the seven destructors if an opt-in gets in the way.

STATUS: READY TO TRY (one pair first, 004588e2 with 004588c6; the other six follow the same text)

## Check against the present HEAD (SR26)
- No row, no used header and no table line changed since the sheet was written; no row is in A's in-flight list or in a kit. The seven ??1 and seven ??_G names have no other self and no other binder at HEAD.
- Corrected: the shared header above (both drafts use it), the catalog labels in tables.tsv (the destructor labels are right already and stay; the ??_G labels become `scalar deleting destructor').
- Differing copies in the constructor rows do not block the link (A, 13:37); they are at HEAD already, so the kit gains none. They stay out of the kit.
- Slot 0 of the seven tables resolves with the ??_G names of this kit.
CHECKED AT 5af3fec296
