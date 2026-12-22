# GEN_GDEL_1: ten deleting destructors take the class of their own vftable, and the slot functions of the same tables take their PDB names

Hand kit: each new source is compiled at the row path, and its leaf equals the landed leaf (bytes and relocation shape). The second kit of the family is GEN_GDEL_2; the two share no file. The six CSB rows of this family come in a kit of their own.

**What was wrong.** Each of the 10 rows is slot 0 of the vftable of ONE class (RTTI), but carried the name of the root class whose vftable its body stores (`??_GCReactionMatch@@UAEPAXI@Z` at five addresses, `??_GCCombatAbilityData@@` at three, `??_GCIVCountedPointeeBase@@` at two). The derived classes leave no store of their own. One name at several addresses breaks the link.

**Names.** All spellings are in a PDB name set; the RTTI table and slot give the class. Set per row (one PDB unless said):
- Deleting destructors, Ego_d.pdb: 0x0044FC80, 0x0044FCBA, 0x00550820, 0x005DF5D0, 0x0067A450, 0x0067A4B0, 0x0067A4D0. FableWin.pdb: 0x0044FC9D, 0x0067A490. FableWin.pdb and Ego_r.pdb: 0x0067A470.
- GetCombatAbilityDataType, slot 3 of the four combat tables, FableWin.pdb: 0x0044C45B (CCombatAbilityData, 0x01232484), 0x0044C4A0 (melee, 0x01232498), 0x0044C4CA (strafing, 0x012324AC), 0x0044C4F8 (projectile, 0x012324C0; Ego_r.pdb as well). The base row's name is proven by its spelling in FableWin.pdb, by slot 3 of the base class's RTTI table, and by both PDB type records, which put the function at vftable offset 0Ch; each derived name follows from slot 3 of that class's own table.
- 0x006FF040 and 0x006FF2C0 are slot 3 of the two SecondaryAxis tables: `TransferBinaryIn@CReactionMatch_SecondaryAxis...@@UAE...` (Ego_r.pdb and FableWin.pdb). They call `CReactionMatch::TransferBinaryIn` 0x006FEFB0 by its landed name.
- 0x00677620 was `CReactionMatch_AsymmetricPyramidRetail`'s constructor; it takes the PDB spelling its caller 0x00678760 already binds (Ego_r.pdb, FableWin.pdb). Its other caller 0x00677760 moves to the shared headers.

**Rows.**
- Include-only row (`THIN.tsv`; coordinator ruling 2026-12-22): 0x005DF5D0, unit of 0x005E0010. Its own function equals HEAD's, and its whole object equals the unit's new object symbol by symbol. pk_all finds no differing copy in it that HEAD's object did not have.
- Own source on the shared headers: the other nine deleting destructors and the four slot functions. The units of 0x0044FCD7, 0x0044FDD3, 0x0044FE12 and 0x00A3D570 emit the same functions, but also copies that differ from retail (0x0042D910, 0x0042D9A0, 0x0042D9E0, 0x0042DAB0, 0x0044C57D, 0x0044C59D, 0x009FBEC0, 0x00A3D500), so the rows do not include them. Those copies are HEAD debt and are not touched here.

**The old names in the new objects.** Each row stores the vftable of its root class, so VC7.1 also emits that table and the root's OWN deleting destructor under its own name (`??_GCReactionMatch@@` 0x00677520, `??_GCCombatAbilityData@@` 0x0044C45E, `??_GCIVCountedPointeeBase@@` 0x004664E0). These are other functions than the rows; all 14 copies of other deleting destructors in the 10 objects equal retail at their own address. HAND.tsv names the rename pair for each row; leafeq and pk_all judge every row as usual.

**Third table line (coordinator, after the first landing run).** 0x004664E0, `??_GCIVCountedPointeeBase@@UAEPAXI@Z`, had a table line only under the `??_E` spelling; three rows (0x00550820, 0x005DF5D0, 0x0070C900) reach its copy, so it gets the same kind of line.

**Two table lines.** 0x0044C45E and 0x00677520 are the two root classes' own deleting destructors. They have the right leaf but no line in self_symbols.tsv or reloc_bindings.tsv, so once the eight derived rows give the name up, nothing says where it lives (gate step 5 stopped 15 rows on `??_GCCombatAbilityData@@` and `??_GCReactionMatch@@` as copies without a home). The kit adds a reloc_bindings.tsv line for each (TABLE_CHANGES.tsv, last two lines); the rows themselves do not change.

**Compiler-generated copy constructor (owner decision 2026-12-22, EXTRA_RULES).** 0x0044FC80 and 0x0044C4A0 use a new guarded opt-in, FABLE_RETAIL_CCOMBATABILITYMELEEATTACKDATA_IMPLICIT_COPY, that leaves the copy constructor of CCombatAbilityMeleeAttackData undeclared. The four conditions:
1. PDB flag: Ego_r.pdb and FableWin.pdb both list `CCombatAbilityMeleeAttackData(const CCombatAbilityMeleeAttackData&)` as compiler-generated (`tpi_flags.py`).
2. Retail bytes: 0x00737370, 69 bytes, is a memberwise copy; its only vftable stores are the compiler's own, 0x01232484 and then 0x01232498.
3. Match: the copy these two objects emit equals 0x00737370 (pk_all), and the landed row 0x00737370 already is the implicit form.
4. Name: `??0CCombatAbilityMeleeAttackData@@QAE@ABV0@@Z`, the landed self of 0x00737370; the class is that of RTTI table 0x01232498.

**Headers (guarded, default off).**
- engine/CReactionMatch.h, FABLE_RETAIL_CREACTIONMATCH_RETAIL_VIRTUALS: the empty inline destructor, and slots 3 and 4 pure (retail's table 0x0125B6D0 has __purecall there).
- engine/CCombatAbilityMeleeAttackData.h, ..._IMPLICIT_COPY: see above.
- engine/CCombatAbilityStrafingData.h and engine/CCombatAbilityProjectileAttackData.h, FABLE_RETAIL_CCOMBATABILITY_INLINE_DTORS: the empty destructor written out. Only 0x007355F0 uses it. Both PDBs flag these destructors compiler-generated, and the rows themselves use the implicit form; but in that unit an implicit one is compiled under /O2, and the retail copies are size-optimized.

**Repaired emitters (gate step 6b).** Landed units that emitted their own copy of one of the new selves with other code. They keep their names and their own functions keep their bytes. DECLDIFF.tsv (kit input) names every symbol that differs from HEAD's object, 36 in all, and the build stops on any other. `logs/declcopies.log` grades each added or changed copy.
- 0x0044C4AB, 0x0044C4D5, 0x0070C900, 0x006782B0: the class models declared the destructors out of line; now they are inline or implicit.
- 0x00737370, 0x007355F0: the same, and the class definitions stand under `#pragma optimize("s", on)`. VC7.1 compiles an out-of-line copy under the setting where the function is defined (TH1's measurement), and retail has these copies size-optimized: 29 bytes, and `6A 03 58 C3` / `6A 04 58 C3` for GetCombatAbilityDataType 0x0044C4CA / 0x0044C4F8, which 0x007355F0 now emits as well. The units' own functions stay under /O2.
- 0x004C84B0: see the next paragraph.

**0x0044B890 and 0x004C84B0.** 0x0044B890 takes its PDB name (Ego_r.pdb, Ego_d.pdb) `?TransferBinaryIn@?$CPersistTraits@_K@@QAEXAAVCMemoryDataInputStream@@AA_K@Z`. Its body is the header inline of engine/fable_runtime_persistence_binary.h (FABLE_RETAIL_ENTITY_SAVE_BINARY_U64_READER), whose pick-any copy the four landed units 0x00521620, 0x00524290, 0x00524EC0 and 0x0057F9E9 emit. 0x004C84B0 had its own strong definition of the same function; it now includes that header, so its copy is the same pick-any copy. Its own function does not change.

**Scaffolding.** The unit of 0x00550820 holds the scaffolding class CConcreteState_00550820, not retail: VC7.1 emits the deleting destructor of an abstract class only when something constructs a class derived from it. Nothing else defines the name, and no vftable of it exists in retail.

**Tests.** Unchanged: the rows' behaviour tests are standalone.

**Definer comparison (gate step 6b, both directions).** Run on the built objects with `strongdef_check.py` and `comdat_cmp.py`; log `logs/kit_6b.log`.
- New selves: 18. Landed units that define one of them: 24 copies:

| row | new self | selection here | landed definer | selection there | code identical | used there |
|---|---|---|---|---|---|---|
| 0x00550820 | `??_GC3DAnimationStateBase@@UAEPAXI@Z` | pick-any | 0x005502E0 | pick-any | yes | yes |
| 0x00550820 | `??_GC3DAnimationStateBase@@UAEPAXI@Z` | pick-any | 0x0064E978 | pick-any | yes | yes |
| 0x00550820 | `??_GC3DAnimationStateBase@@UAEPAXI@Z` | pick-any | 0x0070D940 | pick-any | yes | yes |
| 0x00550820 | `??_GC3DAnimationStateBase@@UAEPAXI@Z` | pick-any | 0x00A3BF10 | pick-any | yes | yes |
| 0x00550820 | `??_GC3DAnimationStateBase@@UAEPAXI@Z` | pick-any | 0x00A3C3B0 | pick-any | yes | yes |
| 0x00550820 | `??_GC3DAnimationStateBase@@UAEPAXI@Z` | pick-any | 0x00A3D570 | pick-any | yes | yes |
| 0x00550820 | `??_GC3DAnimationStateBase@@UAEPAXI@Z` | pick-any | 0x00A9F0D0 | pick-any | yes | yes |
| 0x005DF5D0 | `??_GCAnimComponentBase@@UAEPAXI@Z` | pick-any | 0x005DD670 | pick-any | yes | yes |
| 0x005DF5D0 | `??_GCAnimComponentBase@@UAEPAXI@Z` | pick-any | 0x005DF6B0 | pick-any | yes | yes |
| 0x005DF5D0 | `??_GCAnimComponentBase@@UAEPAXI@Z` | pick-any | 0x005DF750 | pick-any | yes | yes |
| 0x005DF5D0 | `??_GCAnimComponentBase@@UAEPAXI@Z` | pick-any | 0x005DF790 | pick-any | yes | yes |
| 0x005DF5D0 | `??_GCAnimComponentBase@@UAEPAXI@Z` | pick-any | 0x005DF8E0 | pick-any | yes | yes |
| 0x005DF5D0 | `??_GCAnimComponentBase@@UAEPAXI@Z` | pick-any | 0x005E0010 | pick-any | yes | yes |
| 0x005DF5D0 | `??_GCAnimComponentBase@@UAEPAXI@Z` | pick-any | 0x005E0030 | pick-any | yes | yes |
| 0x0044FC80 | `??_GCCombatAbilityMeleeAttackData@@UAEPAXI@Z` | pick-any | 0x0044FCD7 | pick-any | yes | yes |
| 0x0044FC80 | `??_GCCombatAbilityMeleeAttackData@@UAEPAXI@Z` | pick-any | 0x0044FD16 | pick-any | yes | yes |
| 0x0044FC80 | `??_GCCombatAbilityMeleeAttackData@@UAEPAXI@Z` | pick-any | 0x0044FD55 | pick-any | yes | yes |
| 0x0044FC80 | `??_GCCombatAbilityMeleeAttackData@@UAEPAXI@Z` | pick-any | 0x0044FD94 | pick-any | yes | yes |
| 0x0044FCBA | `??_GCCombatAbilityProjectileAttackData@@UAEPAXI@Z` | pick-any | 0x0044FE12 | pick-any | yes | yes |
| 0x0044FC9D | `??_GCCombatAbilityStrafingData@@UAEPAXI@Z` | pick-any | 0x0044FDD3 | pick-any | yes | yes |
| 0x0044B890 | `?TransferBinaryIn@?$CPersistTraits@_K@@QAEXAAVCMemoryDataInputStream@@AA_K@Z` | pick-any | 0x00521620 | pick-any | yes | yes |
| 0x0044B890 | `?TransferBinaryIn@?$CPersistTraits@_K@@QAEXAAVCMemoryDataInputStream@@AA_K@Z` | pick-any | 0x00524290 | pick-any | yes | yes |
| 0x0044B890 | `?TransferBinaryIn@?$CPersistTraits@_K@@QAEXAAVCMemoryDataInputStream@@AA_K@Z` | pick-any | 0x00524EC0 | pick-any | yes | yes |
| 0x0044B890 | `?TransferBinaryIn@?$CPersistTraits@_K@@QAEXAAVCMemoryDataInputStream@@AA_K@Z` | pick-any | 0x0057F9E9 | pick-any | NO | no |

- Functions of other landed rows that the kit's objects emit: 188:

| row | function | selection here | home | selection of the home | code identical | origin |
|---|---|---|---|---|---|---|
| 0x0044C4A0 | `??0CCombatAbilityMeleeAttackData@@QAE@ABV0@@Z` | pick-any | 0x00737370 | pick-any | yes | new |
| 0x0044C4A0 | `??_GCCombatAbilityMeleeAttackData@@UAEPAXI@Z` | pick-any | 0x0044FC80 | pick-any | yes | new |
| 0x0044C4A0 | `?GetCombatAbilityDataType@CCombatAbilityData@@UBE?AW4ECombatAbilityDataType@@XZ` | pick-any | 0x0044C45B | pick-any | yes | new |
| 0x0044C4AB | `??_GCCombatAbilityStrafingData@@UAEPAXI@Z` | pick-any | 0x0044FC9D | pick-any | yes | new |
| 0x0044C4CA | `??_GCCombatAbilityStrafingData@@UAEPAXI@Z` | pick-any | 0x0044FC9D | pick-any | yes | new |
| 0x0044C4CA | `?GetCombatAbilityDataType@CCombatAbilityData@@UBE?AW4ECombatAbilityDataType@@XZ` | pick-any | 0x0044C45B | pick-any | yes | new |
| 0x0044C4D5 | `??_GCCombatAbilityProjectileAttackData@@UAEPAXI@Z` | pick-any | 0x0044FCBA | pick-any | yes | new |
| 0x0044C4F8 | `??_GCCombatAbilityProjectileAttackData@@UAEPAXI@Z` | pick-any | 0x0044FCBA | pick-any | yes | new |
| 0x0044C4F8 | `?GetCombatAbilityDataType@CCombatAbilityData@@UBE?AW4ECombatAbilityDataType@@XZ` | pick-any | 0x0044C45B | pick-any | yes | new |
| 0x0044C72B | `??0?$_Vector_base@VCWideString@@V?$allocator@VCWideString@@@std@@@std@@QAE@ABV?$allocator@VCWideString@@@1@@Z` | pick-any | 0x00430004 | pick-any | yes | HEAD had it |
| 0x0044C72B | `??1?$_Vector_base@VCWideString@@V?$allocator@VCWideString@@@std@@@std@@QAE@XZ` | pick-any | 0x0040F2C0 | pick-any | yes | HEAD had it |
| 0x0044C72B | `??2@YAPAXIPAX@Z` | pick-any | 0x00405C10 | pick-any | NO | HEAD had it |
| 0x0044C72B | `??_GCWideString@@QAEPAXI@Z` | pick-any | 0x0040EC50 | pick-any | NO | HEAD had it |
| 0x0044C72B | `??_GCWideString@@QAEPAXI@Z` | pick-any | 0x0043DD40 | pick-any | NO | HEAD had it |
| 0x0044C72B | `??_GCWideString@@QAEPAXI@Z` | pick-any | 0x0043F960 | pick-any | NO | HEAD had it |
| 0x0044C72B | `??_GCWideString@@QAEPAXI@Z` | pick-any | 0x004852D1 | pick-any | NO | HEAD had it |
| 0x0044C72B | `??_GCWideString@@QAEPAXI@Z` | pick-any | 0x005D8135 | pick-any | NO | HEAD had it |
| 0x0044C72B | `??_GCWideString@@QAEPAXI@Z` | pick-any | 0x00A606F0 | pick-any | NO | HEAD had it |
| 0x0044FC80 | `??0CCombatAbilityMeleeAttackData@@QAE@ABV0@@Z` | pick-any | 0x00737370 | pick-any | yes | new |
| 0x0044FC80 | `?GetCombatAbilityDataType@CCombatAbilityData@@UBE?AW4ECombatAbilityDataType@@XZ` | pick-any | 0x0044C45B | pick-any | yes | new |
| 0x0044FC80 | `?GetCombatAbilityDataType@CCombatAbilityMeleeAttackData@@UBE?AW4ECombatAbilityDataType@@XZ` | pick-any | 0x0044C4A0 | pick-any | yes | new |
| 0x0044FC9D | `?GetCombatAbilityDataType@CCombatAbilityData@@UBE?AW4ECombatAbilityDataType@@XZ` | pick-any | 0x0044C45B | pick-any | yes | new |
| 0x0044FC9D | `?GetCombatAbilityDataType@CCombatAbilityStrafingData@@UBE?AW4ECombatAbilityDataType@@XZ` | pick-any | 0x0044C4CA | pick-any | yes | new |
| 0x0044FCBA | `?GetCombatAbilityDataType@CCombatAbilityData@@UBE?AW4ECombatAbilityDataType@@XZ` | pick-any | 0x0044C45B | pick-any | yes | new |
| 0x0044FCBA | `?GetCombatAbilityDataType@CCombatAbilityProjectileAttackData@@UBE?AW4ECombatAbilityDataType@@XZ` | pick-any | 0x0044C4F8 | pick-any | yes | new |
| 0x004C84B0 | `?IsGameStatePersisted@CThing@@QBE_NXZ` | pick-any | 0x004C8280 | strong | yes | HEAD had it |
| 0x004C84B0 | `?IsLevelLess@CThing@@QBE_NXZ` | pick-any | 0x004C7930 | pick-any | yes | HEAD had it |
| 0x004C84B0 | `?TransferBinaryIn@?$CPersistTraits@C@@QAEXAAVCMemoryDataInputStream@@AAC@Z` | pick-any | 0x004CBD50 | pick-any | yes | HEAD had it |
| 0x004C84B0 | `?TransferBinaryIn@?$CPersistTraits@F@@QAEXAAVCMemoryDataInputStream@@AAF@Z` | pick-any | 0x004CBC70 | pick-any | yes | HEAD had it |
| 0x004C84B0 | `?TransferBinaryIn@?$CPersistTraits@_K@@QAEXAAVCMemoryDataInputStream@@AA_K@Z` | pick-any | 0x0044B890 | pick-any | yes | HEAD had it |
| 0x004C84B0 | `?test@?$bitset@$0BBC@@std@@QBE_NI@Z` | pick-any | 0x00410DE0 | pick-any | yes | HEAD had it |
| 0x00550820 | `??_GCIVCountedPointeeBase@@UAEPAXI@Z` | pick-any | 0x00B49AD0 | pick-any | yes | HEAD had it |
| 0x00550820 | `??_GCIVCountedPointeeBase@@UAEPAXI@Z` | pick-any | 0x00B49AF0 | pick-any | yes | HEAD had it |
| 0x00550820 | `??_GCIVCountedPointeeBase@@UAEPAXI@Z` | pick-any | 0x00B8FFE0 | pick-any | yes | HEAD had it |
| 0x00550820 | `??_GCIVCountedPointeeBase@@UAEPAXI@Z` | pick-any | 0x00B90000 | pick-any | yes | HEAD had it |
| 0x00550820 | `??_GCIVCountedPointeeBase@@UAEPAXI@Z` | pick-any | 0x00BB1850 | pick-any | yes | HEAD had it |
| 0x00550820 | `??_GCIVCountedPointeeBase@@UAEPAXI@Z` | pick-any | 0x00BB1870 | pick-any | yes | HEAD had it |
| 0x00550820 | `??_GCIVCountedPointeeBase@@UAEPAXI@Z` | pick-any | 0x00BB1890 | pick-any | yes | HEAD had it |
| 0x00550820 | `??_GCIVCountedPointeeBase@@UAEPAXI@Z` | pick-any | 0x00BB6CA0 | pick-any | yes | HEAD had it |
| 0x00550820 | `??_GCIVCountedPointeeBase@@UAEPAXI@Z` | pick-any | 0x00BBBB80 | pick-any | yes | HEAD had it |
| 0x00550820 | `??_GCIVCountedPointeeBase@@UAEPAXI@Z` | pick-any | 0x00BC3B20 | pick-any | yes | HEAD had it |
| 0x00550820 | `??_GCIVCountedPointeeBase@@UAEPAXI@Z` | pick-any | 0x00BC99C0 | pick-any | yes | HEAD had it |
| 0x00550820 | `??_GCIVCountedPointeeBase@@UAEPAXI@Z` | pick-any | 0x00BCE340 | pick-any | yes | HEAD had it |
| 0x005DF5D0 | `??_GCIVCountedPointeeBase@@UAEPAXI@Z` | pick-any | 0x00B49AD0 | pick-any | yes | HEAD had it |
| 0x005DF5D0 | `??_GCIVCountedPointeeBase@@UAEPAXI@Z` | pick-any | 0x00B49AF0 | pick-any | yes | HEAD had it |
| 0x005DF5D0 | `??_GCIVCountedPointeeBase@@UAEPAXI@Z` | pick-any | 0x00B8FFE0 | pick-any | yes | HEAD had it |
| 0x005DF5D0 | `??_GCIVCountedPointeeBase@@UAEPAXI@Z` | pick-any | 0x00B90000 | pick-any | yes | HEAD had it |
| 0x005DF5D0 | `??_GCIVCountedPointeeBase@@UAEPAXI@Z` | pick-any | 0x00BB1850 | pick-any | yes | HEAD had it |
| 0x005DF5D0 | `??_GCIVCountedPointeeBase@@UAEPAXI@Z` | pick-any | 0x00BB1870 | pick-any | yes | HEAD had it |
| 0x005DF5D0 | `??_GCIVCountedPointeeBase@@UAEPAXI@Z` | pick-any | 0x00BB1890 | pick-any | yes | HEAD had it |
| 0x005DF5D0 | `??_GCIVCountedPointeeBase@@UAEPAXI@Z` | pick-any | 0x00BB6CA0 | pick-any | yes | HEAD had it |
| 0x005DF5D0 | `??_GCIVCountedPointeeBase@@UAEPAXI@Z` | pick-any | 0x00BBBB80 | pick-any | yes | HEAD had it |
| 0x005DF5D0 | `??_GCIVCountedPointeeBase@@UAEPAXI@Z` | pick-any | 0x00BC3B20 | pick-any | yes | HEAD had it |
| 0x005DF5D0 | `??_GCIVCountedPointeeBase@@UAEPAXI@Z` | pick-any | 0x00BC99C0 | pick-any | yes | HEAD had it |
| 0x005DF5D0 | `??_GCIVCountedPointeeBase@@UAEPAXI@Z` | pick-any | 0x00BCE340 | pick-any | yes | HEAD had it |
| 0x00666310 | `??$GetDef@VCCombatTypeDef@@@CDefinitionManager@@QBE_NJPAV?$CDefPointer@$$CBVCCombatTypeDef@@@@@Z` | pick-any | 0x00669640 | pick-any | yes | HEAD had it |
| 0x00666310 | `??$GetSubDef@VCCreatureDef@@@CDefClassBase@@QBE_NPAV?$CDefPointer@$$CBVCCreatureDef@@@@@Z` | pick-any | 0x00485815 | pick-any | yes | HEAD had it |
| 0x00666310 | `??$GetTC@VCTCCreatureModeManager@@@CThing@@QAE_NPAPAVCTCCreatureModeManager@@@Z` | pick-any | 0x005CC447 | pick-any | NO | HEAD had it |
| 0x00666310 | `??$SetDynamicCast@$$CBVCDefClassBase@@@?$CDefPointer@$$CBVCCreatureDef@@@@QAEXABV?$CDefPointer@$$CBVCDefClassBase@@@@@Z` | pick-any | 0x00485657 | pick-any | NO | HEAD had it |
| 0x00666310 | `??0CAnimInit@@QAE@EKJW4EAnimUpdateMode@@_NKJ@Z` | pick-any | 0x005B33F4 | strong | yes | HEAD had it |
| 0x00666310 | `??1?$CDefPointer@$$CBVCCreatureDef@@@@QAE@XZ` | pick-any | 0x004854AF | pick-any | NO | HEAD had it |
| 0x00666310 | `??1?$CDefPointer@VCDefClassBase@@@@QAE@XZ` | pick-any | 0x0048550C | pick-any | NO | HEAD had it |
| 0x00666310 | `?Release@?$CDefPointer@$$CBVCCreatureDef@@@@QAEXXZ` | pick-any | 0x00485015 | pick-any | NO | HEAD had it |
| 0x00666310 | `?Release@?$CDefPointer@VCDefClassBase@@@@QAEXXZ` | pick-any | 0x00485033 | pick-any | NO | HEAD had it |
| 0x00666310 | `?test@?$bitset@$0BBC@@std@@QBE_NI@Z` | pick-any | 0x00410DE0 | pick-any | yes | HEAD had it |
| 0x006696B0 | `??1?$CDefPointer@VCDefClassBase@@@@QAE@XZ` | pick-any | 0x0048550C | pick-any | NO | HEAD had it |
| 0x006696B0 | `?Release@?$CDefPointer@VCDefClassBase@@@@QAEXXZ` | pick-any | 0x00485033 | pick-any | NO | HEAD had it |
| 0x00677620 | `??_GCReactionMatch_AsymmetricPyramid@@UAEPAXI@Z` | pick-any | 0x0067A490 | pick-any | yes | new |
| 0x00677760 | `??_GCReactionMatch_MRPyramid@@UAEPAXI@Z` | pick-any | 0x0067A4B0 | pick-any | yes | new |
| 0x00677760 | `??_GCReactionMatch_MoralityRenownBlob@@UAEPAXI@Z` | pick-any | 0x0067A4D0 | pick-any | yes | new |
| 0x006782B0 | `??2@YAPAXIPAX@Z` | pick-any | 0x00405C10 | pick-any | yes | HEAD had it |
| 0x006782B0 | `??_GCReactionMatch_AsymmetricPyramid@@UAEPAXI@Z` | pick-any | 0x0067A490 | pick-any | yes | new |
| 0x006782B0 | `??_GCReactionMatch_MRPyramid@@UAEPAXI@Z` | pick-any | 0x0067A4B0 | pick-any | yes | new |
| 0x006782B0 | `??_GCReactionMatch_SecondaryAxisCentredMRShifted@@UAEPAXI@Z` | pick-any | 0x0067A470 | pick-any | yes | new |
| 0x006782B0 | `??_GCReactionMatch_SecondaryAxisMRShifted@@UAEPAXI@Z` | pick-any | 0x0067A450 | pick-any | yes | new |
| 0x006782B0 | `?push_back@?$list@PAVCReactionMatch@@V?$allocator@PAVCReactionMatch@@@std@@@std@@QAEXABQAVCReactionMatch@@@Z` | pick-any | 0x0067BCC0 | pick-any | yes | HEAD had it |
| 0x00678760 | `??0?$_Vector_base@MV?$allocator@M@std@@@std@@QAE@IABV?$allocator@M@1@@Z` | pick-any | 0x00450E3A | pick-any | NO | HEAD had it |
| 0x00678760 | `??0COpinionSet@@QAE@XZ` | pick-any | 0x004538EB | pick-any | NO | HEAD had it |
| 0x00678760 | `??0CReactionMatch_Sphere@@QAE@W4EOpinionReactionType@@ABVCOpinionSet@@M@Z` | pick-any | 0x0067C2F0 | strong | NO | HEAD had it |
| 0x00678760 | `??1?$vector@MV?$allocator@M@std@@@std@@QAE@XZ` | pick-any | 0x0041971E | pick-any | yes | HEAD had it |
| 0x00678760 | `??2@YAPAXIPAX@Z` | pick-any | 0x00405C10 | pick-any | yes | HEAD had it |
| 0x00678760 | `?Compare@?$CBasicString@D@@KIJPBD0@Z` | pick-any | 0x00411570 | pick-any | yes | HEAD had it |
| 0x00678760 | `?TransferIn@?$CPersistTraits@M@@QAEXAAVCPersistContext@@AAVCStringParser@@AAM@Z` | pick-any | 0x0040F7E0 | pick-any | yes | HEAD had it |
| 0x00678760 | `?push_back@?$list@PAVCReactionMatch@@V?$allocator@PAVCReactionMatch@@@std@@@std@@QAEXABQAVCReactionMatch@@@Z` | pick-any | 0x0067BCC0 | pick-any | yes | HEAD had it |
| 0x0067A4B0 | `??_GCReactionMatch_AsymmetricPyramid@@UAEPAXI@Z` | pick-any | 0x0067A490 | pick-any | yes | new |
| 0x0067A4D0 | `??_GCReactionMatch_AsymmetricPyramid@@UAEPAXI@Z` | pick-any | 0x0067A490 | pick-any | yes | new |
| 0x0067A4D0 | `??_GCReactionMatch_MRPyramid@@UAEPAXI@Z` | pick-any | 0x0067A4B0 | pick-any | yes | new |
| 0x006EA2C0 | `??1?$CDefPointer@$$CBVCCombatAbilityStrafeDef@@@@QAE@XZ` | pick-any | 0x006EF810 | pick-any | yes | HEAD had it |
| 0x006EA2C0 | `??1?$CDefPointer@VCDefClassBase@@@@QAE@XZ` | pick-any | 0x0048550C | pick-any | NO | HEAD had it |
| 0x006EA2C0 | `??R?$less@_K@std@@QBE_NAB_K0@Z` | pick-any | 0x00526120 | pick-any | yes | HEAD had it |
| 0x006EA2C0 | `?Release@?$CDefPointer@$$CBVCCombatAbilityStrafeDef@@@@QAEXXZ` | pick-any | 0x006EE420 | pick-any | yes | HEAD had it |
| 0x006EA2C0 | `?Release@?$CDefPointer@VCDefClassBase@@@@QAEXXZ` | pick-any | 0x00485033 | pick-any | NO | HEAD had it |
| 0x006F0F60 | `??1?$CDefPointer@VCDefClassBase@@@@QAE@XZ` | pick-any | 0x0048550C | pick-any | NO | HEAD had it |
| 0x006F0F60 | `?Release@?$CDefPointer@$$CBVCCombatAbilityStrafeDef@@@@QAEXXZ` | pick-any | 0x006EE420 | pick-any | yes | HEAD had it |
| 0x006F0F60 | `?Release@?$CDefPointer@VCDefClassBase@@@@QAEXXZ` | pick-any | 0x00485033 | pick-any | NO | HEAD had it |
| 0x00700200 | `?fabs@@YAMM@Z` | pick-any | 0x00415A10 | pick-any | yes | HEAD had it |
| 0x00701010 | `??$PeekTC@$$CBVCTCCreatureOpinionOfHero@@@CThing@@QBE_NPAPBVCTCCreatureOpinionOfHero@@@Z` | pick-any | 0x00660F06 | pick-any | NO | HEAD had it |
| 0x00701010 | `??1?$vector@MV?$allocator@M@std@@@std@@QAE@XZ` | pick-any | 0x0041971E | pick-any | yes | HEAD had it |
| 0x00701010 | `?GetAttitudeType@COpinionReactionManager@@QBE?AW4EOpinionAttitudeType@@ABVCThing@@PBVCTCOpinionSource@@@Z` | pick-any | 0x00681500 | pick-any | yes | HEAD had it |
| 0x00701010 | `?LowerBound@?$CVectorMap@W4ETCInterfaceType@@PAVCTCBase@@V?$CKeyPairCompareLess@W4ETCInterfaceType@@PAVCTCBase@@@@@@QBEPBU?$pair@W4ETCInterfaceType@@PAVCTCBase@@@std@@ABW4ETCInterfaceType@@@Z` | pick-any | 0x004365B0 | pick-any | yes | HEAD had it |
| 0x00701010 | `?test@?$bitset@$0BBC@@std@@QBE_NI@Z` | pick-any | 0x00410DE0 | pick-any | yes | HEAD had it |
| 0x00701590 | `??$PeekTC@$$CBVCTCCreatureOpinionOfHero@@@CThing@@QBE_NPAPBVCTCCreatureOpinionOfHero@@@Z` | pick-any | 0x00660F06 | pick-any | NO | HEAD had it |
| 0x00701590 | `??0COpinionSet@@QAE@XZ` | pick-any | 0x004538EB | pick-any | yes | HEAD had it |
| 0x00701590 | `??1?$vector@MV?$allocator@M@std@@@std@@QAE@XZ` | pick-any | 0x0041971E | pick-any | yes | HEAD had it |
| 0x00701590 | `?LowerBound@?$CVectorMap@W4ETCInterfaceType@@PAVCTCBase@@V?$CKeyPairCompareLess@W4ETCInterfaceType@@PAVCTCBase@@@@@@QBEPBU?$pair@W4ETCInterfaceType@@PAVCTCBase@@@std@@ABW4ETCInterfaceType@@@Z` | pick-any | 0x004365B0 | pick-any | yes | HEAD had it |
| 0x00701590 | `?test@?$bitset@$0BBC@@std@@QBE_NI@Z` | pick-any | 0x00410DE0 | pick-any | yes | HEAD had it |
| 0x0070C900 | `??_GC3DAnimationStateBase@@UAEPAXI@Z` | pick-any | 0x00550820 | pick-any | yes | new |
| 0x0070C900 | `??_GCIVCountedPointeeBase@@UAEPAXI@Z` | pick-any | 0x00B49AD0 | pick-any | yes | new |
| 0x0070C900 | `??_GCIVCountedPointeeBase@@UAEPAXI@Z` | pick-any | 0x00B49AF0 | pick-any | yes | new |
| 0x0070C900 | `??_GCIVCountedPointeeBase@@UAEPAXI@Z` | pick-any | 0x00B8FFE0 | pick-any | yes | new |
| 0x0070C900 | `??_GCIVCountedPointeeBase@@UAEPAXI@Z` | pick-any | 0x00B90000 | pick-any | yes | new |
| 0x0070C900 | `??_GCIVCountedPointeeBase@@UAEPAXI@Z` | pick-any | 0x00BB1850 | pick-any | yes | new |
| 0x0070C900 | `??_GCIVCountedPointeeBase@@UAEPAXI@Z` | pick-any | 0x00BB1870 | pick-any | yes | new |
| 0x0070C900 | `??_GCIVCountedPointeeBase@@UAEPAXI@Z` | pick-any | 0x00BB1890 | pick-any | yes | new |
| 0x0070C900 | `??_GCIVCountedPointeeBase@@UAEPAXI@Z` | pick-any | 0x00BB6CA0 | pick-any | yes | new |
| 0x0070C900 | `??_GCIVCountedPointeeBase@@UAEPAXI@Z` | pick-any | 0x00BBBB80 | pick-any | yes | new |
| 0x0070C900 | `??_GCIVCountedPointeeBase@@UAEPAXI@Z` | pick-any | 0x00BC3B20 | pick-any | yes | new |
| 0x0070C900 | `??_GCIVCountedPointeeBase@@UAEPAXI@Z` | pick-any | 0x00BC99C0 | pick-any | yes | new |
| 0x0070C900 | `??_GCIVCountedPointeeBase@@UAEPAXI@Z` | pick-any | 0x00BCE340 | pick-any | yes | new |
| 0x007355F0 | `??0?$CCountedPointer@VCCombatAbilityData@@@@QAE@PAVCCombatAbilityData@@@Z` | pick-any | 0x007374F0 | pick-any | yes | HEAD had it |
| 0x007355F0 | `??1?$CDefPointer@$$CBVCCombatAbilityStrafeDef@@@@QAE@XZ` | pick-any | 0x006EF810 | pick-any | yes | HEAD had it |
| 0x007355F0 | `??1?$CDefPointer@VCDefClassBase@@@@QAE@XZ` | pick-any | 0x0048550C | pick-any | NO | HEAD had it |
| 0x007355F0 | `??2@YAPAXIPAX@Z` | pick-any | 0x00405C10 | pick-any | yes | HEAD had it |
| 0x007355F0 | `??_GCCombatAbilityProjectileAttackData@@UAEPAXI@Z` | pick-any | 0x0044FCBA | pick-any | yes | new |
| 0x007355F0 | `??_GCCombatAbilityStrafingData@@UAEPAXI@Z` | pick-any | 0x0044FC9D | pick-any | yes | new |
| 0x007355F0 | `?DeleteData@?$CCountedPointer@VCCombatAbilityData@@@@SIXPAX@Z` | pick-any | 0x00736DF0 | pick-any | yes | HEAD had it |
| 0x007355F0 | `?GetCombatAbilityDataType@CCombatAbilityData@@UBE?AW4ECombatAbilityDataType@@XZ` | pick-any | 0x0044C45B | pick-any | yes | HEAD had it |
| 0x007355F0 | `?GetCombatAbilityDataType@CCombatAbilityProjectileAttackData@@UBE?AW4ECombatAbilityDataType@@XZ` | pick-any | 0x0044C4F8 | pick-any | yes | new |
| 0x007355F0 | `?GetCombatAbilityDataType@CCombatAbilityStrafingData@@UBE?AW4ECombatAbilityDataType@@XZ` | pick-any | 0x0044C4CA | pick-any | yes | new |
| 0x007355F0 | `?Release@?$CDefPointer@$$CBVCCombatAbilityStrafeDef@@@@QAEXXZ` | pick-any | 0x006EE420 | pick-any | yes | HEAD had it |
| 0x007355F0 | `?Release@?$CDefPointer@VCDefClassBase@@@@QAEXXZ` | pick-any | 0x00485033 | pick-any | NO | HEAD had it |
| 0x007355F0 | `?clear@?$_Rb_tree@W4ECombatAbilityDataType@@U?$pair@$$CBW4ECombatAbilityDataType@@U?$pair@V?$CCountedPointer@VCCombatAbilityData@@@@VCCombatAbility@@@std@@@std@@U?$_Select1st@U?$pair@$$CBW4ECombatAbilityDataType@@U?$pair@V?$CCountedPointer@VCCombatAbilityData@@@@VCCombatAbility@@@std@@@std@@@3@U?$less@W4ECombatAbilityDataType@@@3@V?$allocator@U?$pair@$$CBW4ECombatAbilityDataType@@U?$pair@V?$CCountedPointer@VCCombatAbilityData@@@@VCCombatAbility@@@std@@@std@@@3@@std@@QAEXXZ` | pick-any | 0x007397C0 | pick-any | yes | HEAD had it |
| 0x00737370 | `??2@YAPAXIPAX@Z` | pick-any | 0x00405C10 | pick-any | yes | HEAD had it |
| 0x00737370 | `??_GCCombatAbilityMeleeAttackData@@UAEPAXI@Z` | pick-any | 0x0044FC80 | pick-any | yes | new |
| 0x00905600 | `??0C2DBoxI@@QAE@ABVC2DCoordI@@J@Z` | pick-any | 0x00434740 | pick-any | yes | HEAD had it |
| 0x00905600 | `??1?$CDefPointer@VCDefClassBase@@@@QAE@XZ` | pick-any | 0x0048550C | pick-any | NO | HEAD had it |
| 0x00905600 | `??2@YAPAXIPAX@Z` | pick-any | 0x00405C10 | pick-any | yes | HEAD had it |
| 0x00905600 | `?LowerBound@?$CVectorMap@W4ETCInterfaceType@@PAVCTCBase@@V?$CKeyPairCompareLess@W4ETCInterfaceType@@PAVCTCBase@@@@@@QBEPBU?$pair@W4ETCInterfaceType@@PAVCTCBase@@@std@@ABW4ETCInterfaceType@@@Z` | pick-any | 0x004365B0 | pick-any | yes | HEAD had it |
| 0x00905600 | `?Release@?$CDefPointer@VCDefClassBase@@@@QAEXXZ` | pick-any | 0x00485033 | pick-any | NO | HEAD had it |
| 0x00905600 | `?erase@?$vector@PAVCThingMap@NThingMap@@V?$allocator@PAVCThingMap@NThingMap@@@std@@@std@@QAEPAPAVCThingMap@NThingMap@@PAPAV34@0@Z` | pick-any | 0x00436A80 | pick-any | yes | HEAD had it |
| 0x00905600 | `?push_back@?$vector@PBVCThing@@V?$allocator@PBVCThing@@@std@@@std@@QAEXABQBVCThing@@@Z` | pick-any | 0x0049C450 | pick-any | yes | HEAD had it |
| 0x00905600 | `?test@?$bitset@$0BBC@@std@@QBE_NI@Z` | pick-any | 0x00410DE0 | pick-any | yes | HEAD had it |
| 0x00905690 | `??0C2DBoxI@@QAE@ABVC2DCoordI@@J@Z` | pick-any | 0x00434740 | pick-any | yes | HEAD had it |
| 0x00905690 | `??1?$CDefPointer@VCDefClassBase@@@@QAE@XZ` | pick-any | 0x0048550C | pick-any | NO | HEAD had it |
| 0x00905690 | `??2@YAPAXIPAX@Z` | pick-any | 0x00405C10 | pick-any | yes | HEAD had it |
| 0x00905690 | `?LowerBound@?$CVectorMap@W4ETCInterfaceType@@PAVCTCBase@@V?$CKeyPairCompareLess@W4ETCInterfaceType@@PAVCTCBase@@@@@@QBEPBU?$pair@W4ETCInterfaceType@@PAVCTCBase@@@std@@ABW4ETCInterfaceType@@@Z` | pick-any | 0x004365B0 | pick-any | yes | HEAD had it |
| 0x00905690 | `?Release@?$CDefPointer@VCDefClassBase@@@@QAEXXZ` | pick-any | 0x00485033 | pick-any | NO | HEAD had it |
| 0x00905690 | `?erase@?$vector@PAVCThingMap@NThingMap@@V?$allocator@PAVCThingMap@NThingMap@@@std@@@std@@QAEPAPAVCThingMap@NThingMap@@PAPAV34@0@Z` | pick-any | 0x00436A80 | pick-any | yes | HEAD had it |
| 0x00905690 | `?push_back@?$vector@PBVCThing@@V?$allocator@PBVCThing@@@std@@@std@@QAEXABQBVCThing@@@Z` | pick-any | 0x0049C450 | pick-any | yes | HEAD had it |
| 0x00905690 | `?test@?$bitset@$0BBC@@std@@QBE_NI@Z` | pick-any | 0x00410DE0 | pick-any | yes | HEAD had it |
| 0x009056F0 | `??0C2DBoxI@@QAE@ABVC2DCoordI@@J@Z` | pick-any | 0x00434740 | pick-any | yes | HEAD had it |
| 0x009056F0 | `??1?$CDefPointer@VCDefClassBase@@@@QAE@XZ` | pick-any | 0x0048550C | pick-any | NO | HEAD had it |
| 0x009056F0 | `??2@YAPAXIPAX@Z` | pick-any | 0x00405C10 | pick-any | yes | HEAD had it |
| 0x009056F0 | `?LowerBound@?$CVectorMap@W4ETCInterfaceType@@PAVCTCBase@@V?$CKeyPairCompareLess@W4ETCInterfaceType@@PAVCTCBase@@@@@@QBEPBU?$pair@W4ETCInterfaceType@@PAVCTCBase@@@std@@ABW4ETCInterfaceType@@@Z` | pick-any | 0x004365B0 | pick-any | yes | HEAD had it |
| 0x009056F0 | `?Release@?$CDefPointer@VCDefClassBase@@@@QAEXXZ` | pick-any | 0x00485033 | pick-any | NO | HEAD had it |
| 0x009056F0 | `?erase@?$vector@PAVCThingMap@NThingMap@@V?$allocator@PAVCThingMap@NThingMap@@@std@@@std@@QAEPAPAVCThingMap@NThingMap@@PAPAV34@0@Z` | pick-any | 0x00436A80 | pick-any | yes | HEAD had it |
| 0x009056F0 | `?push_back@?$vector@PBVCThing@@V?$allocator@PBVCThing@@@std@@@std@@QAEXABQBVCThing@@@Z` | pick-any | 0x0049C450 | pick-any | yes | HEAD had it |
| 0x009056F0 | `?test@?$bitset@$0BBC@@std@@QBE_NI@Z` | pick-any | 0x00410DE0 | pick-any | yes | HEAD had it |
| 0x00905A20 | `??0C2DBoxI@@QAE@ABVC2DCoordI@@J@Z` | pick-any | 0x00434740 | pick-any | yes | HEAD had it |
| 0x00905A20 | `??1?$CDefPointer@VCDefClassBase@@@@QAE@XZ` | pick-any | 0x0048550C | pick-any | NO | HEAD had it |
| 0x00905A20 | `??2@YAPAXIPAX@Z` | pick-any | 0x00405C10 | pick-any | yes | HEAD had it |
| 0x00905A20 | `?LowerBound@?$CVectorMap@W4ETCInterfaceType@@PAVCTCBase@@V?$CKeyPairCompareLess@W4ETCInterfaceType@@PAVCTCBase@@@@@@QBEPBU?$pair@W4ETCInterfaceType@@PAVCTCBase@@@std@@ABW4ETCInterfaceType@@@Z` | pick-any | 0x004365B0 | pick-any | yes | HEAD had it |
| 0x00905A20 | `?Release@?$CDefPointer@VCDefClassBase@@@@QAEXXZ` | pick-any | 0x00485033 | pick-any | NO | HEAD had it |
| 0x00905A20 | `?erase@?$vector@PAVCThingMap@NThingMap@@V?$allocator@PAVCThingMap@NThingMap@@@std@@@std@@QAEPAPAVCThingMap@NThingMap@@PAPAV34@0@Z` | pick-any | 0x00436A80 | pick-any | yes | HEAD had it |
| 0x00905A20 | `?push_back@?$vector@PBVCThing@@V?$allocator@PBVCThing@@@std@@@std@@QAEXABQBVCThing@@@Z` | pick-any | 0x0049C450 | pick-any | yes | HEAD had it |
| 0x00905A20 | `?test@?$bitset@$0BBC@@std@@QBE_NI@Z` | pick-any | 0x00410DE0 | pick-any | yes | HEAD had it |
| 0x00905C30 | `??0C2DBoxI@@QAE@ABVC2DCoordI@@J@Z` | pick-any | 0x00434740 | pick-any | yes | HEAD had it |
| 0x00905C30 | `??1?$CDefPointer@VCDefClassBase@@@@QAE@XZ` | pick-any | 0x0048550C | pick-any | NO | HEAD had it |
| 0x00905C30 | `??2@YAPAXIPAX@Z` | pick-any | 0x00405C10 | pick-any | yes | HEAD had it |
| 0x00905C30 | `?LowerBound@?$CVectorMap@W4ETCInterfaceType@@PAVCTCBase@@V?$CKeyPairCompareLess@W4ETCInterfaceType@@PAVCTCBase@@@@@@QBEPBU?$pair@W4ETCInterfaceType@@PAVCTCBase@@@std@@ABW4ETCInterfaceType@@@Z` | pick-any | 0x004365B0 | pick-any | yes | HEAD had it |
| 0x00905C30 | `?Release@?$CDefPointer@VCDefClassBase@@@@QAEXXZ` | pick-any | 0x00485033 | pick-any | NO | HEAD had it |
| 0x00905C30 | `?erase@?$vector@PAVCThingMap@NThingMap@@V?$allocator@PAVCThingMap@NThingMap@@@std@@@std@@QAEPAPAVCThingMap@NThingMap@@PAPAV34@0@Z` | pick-any | 0x00436A80 | pick-any | yes | HEAD had it |
| 0x00905C30 | `?push_back@?$vector@PBVCThing@@V?$allocator@PBVCThing@@@std@@@std@@QAEXABQBVCThing@@@Z` | pick-any | 0x0049C450 | pick-any | yes | HEAD had it |
| 0x00905C30 | `?test@?$bitset@$0BBC@@std@@QBE_NI@Z` | pick-any | 0x00410DE0 | pick-any | yes | HEAD had it |
| 0x0097EF60 | `??0?$CIntelligentPointer@$$CBVCThing@@@@QAE@ABV0@@Z` | pick-any | 0x00654D58 | pick-any | yes | HEAD had it |
| 0x0097EF60 | `??0?$CIntelligentPointer@$$CBVCThing@@@@QAE@ABV0@@Z` | pick-any | 0x007C2930 | pick-any | yes | HEAD had it |
| 0x0097EF60 | `??0?$CIntelligentPointer@$$CBVCThing@@@@QAE@ABV0@@Z` | pick-any | 0x0090DEA0 | pick-any | yes | HEAD had it |
| 0x0097EF60 | `??0?$CIntelligentPointer@$$CBVCThing@@@@QAE@ABV0@@Z` | pick-any | 0x00910BB0 | pick-any | yes | HEAD had it |
| 0x0097EF60 | `??0?$CIntelligentPointer@$$CBVCThing@@@@QAE@ABV0@@Z` | pick-any | 0x00911600 | pick-any | yes | HEAD had it |
| 0x0097EF60 | `??0?$CIntelligentPointer@$$CBVCThing@@@@QAE@ABV0@@Z` | pick-any | 0x00926660 | pick-any | yes | HEAD had it |
| 0x0097EF60 | `??0?$CIntelligentPointer@$$CBVCThing@@@@QAE@ABV0@@Z` | pick-any | 0x00930D20 | pick-any | yes | HEAD had it |
| 0x0097EF60 | `??0?$CIntelligentPointer@$$CBVCThing@@@@QAE@ABV0@@Z` | pick-any | 0x00935500 | pick-any | yes | HEAD had it |
| 0x0097EF60 | `??0?$CIntelligentPointer@$$CBVCThing@@@@QAE@ABV0@@Z` | pick-any | 0x00935A40 | pick-any | yes | HEAD had it |
| 0x0097EF60 | `??0?$CIntelligentPointer@$$CBVCThing@@@@QAE@ABV0@@Z` | pick-any | 0x00936860 | pick-any | yes | HEAD had it |
| 0x0097EF60 | `??1?$CDefPointer@VCDefClassBase@@@@QAE@XZ` | pick-any | 0x0048550C | pick-any | NO | HEAD had it |
| 0x0097EF60 | `?Release@?$CDefPointer@VCDefClassBase@@@@QAEXXZ` | pick-any | 0x00485033 | pick-any | NO | HEAD had it |
| 0x0097F3A0 | `??1?$CDefPointer@VCDefClassBase@@@@QAE@XZ` | pick-any | 0x0048550C | pick-any | NO | HEAD had it |
| 0x0097F3A0 | `?Release@?$CDefPointer@VCDefClassBase@@@@QAEXXZ` | pick-any | 0x00485033 | pick-any | NO | HEAD had it |

## Landing
- Queue subject: `land: ten deleting destructors take the class of their own vftable, the combat and reaction tables get their real slot names, and seven units that emitted copies of their own are repaired (GEN kit GEN_GDEL_1)`
- Body: `Each deleting destructor is slot 0 of one RTTI class table but carried its root class's name, one name at several addresses. Seven landed units that emitted differing copies are repaired; every row keeps its bytes.`
