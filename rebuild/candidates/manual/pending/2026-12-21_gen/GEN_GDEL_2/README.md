# GEN_GDEL_2: fourteen deleting destructors take the class of their own vftable, and eleven slot functions of the same tables take their PDB names

Hand kit: each new source is compiled at the row path, and its leaf equals the landed leaf (bytes and relocation shape). The first kit of the family is GEN_GDEL_1; the two share no file.

**What was wrong.** Each of the 14 rows is slot 0 of the vftable of ONE class (RTTI), but carried the name of the root class whose vftable its body stores: `??_GCIVCountedPointeeBase@@UAEPAXI@Z` at twelve addresses, `??_GCMovableResource@@` at two. The derived classes leave no store of their own. One name at several addresses breaks the link.

**Names.** All 25 spellings are in a PDB name set; the RTTI table and slot give the class.
- Deleting destructors, FableWin.pdb: 0x00B49AD0, 0x00B49AF0, 0x00B8FFE0, 0x00B90000, 0x00BB1850, 0x00BB1890, 0x00BB6CA0, 0x00BBBB80, 0x00BC3B20, 0x00BCE340, 0x00BE8D90, 0x00BF8C60. Ego_d.pdb: 0x00BB1870, 0x00BC99C0.
- Slot functions, FableWin.pdb: 0x00B8FFC0, 0x00B8FFD0 (CEnginePersistentPrimitiveBase, slots 3 and 4), 0x009D50F0 (CMovableResource, slot 2), 0x00BE8D50, 0x00BE8D60, 0x00BE8D70, 0x00BE8D80 (CLandscapeBackgroundSubNodeBase, slots 5 to 8). Ego_r.pdb and FableWin.pdb: 0x009D5100, 0x00B3A990, 0x00BACEB0, 0x00BAD670.

**Rows.** All 14 deleting destructors are built on the shared headers (0x00BC99C0 and 0x00BCE340 derive a class that has no header from the header's base; 0x00BB6CA0 and 0x00BBBB80 do the same for CEngineInternalPrimitiveWeatherMask and CEngineInternalPrimitiveDecal, which exist only as flattened layouts under include/engine/_quarantine, with the vptr as a data member, and so cannot give a class table). An abstract class gets a derived scaffolding class (`CConcrete..._<address>`, empty bodies), so that VC7.1 emits its table and the row's leaf; it is not retail and never used. The slot functions are members of the header classes.

**Row-local models** (allowed by the coordinator, 2026-12-22; LOCAL_MODEL_CLEANUP.tsv, one line per row): CEngineInternalPrimitiveWeatherMask (0x00BB6CA0), CEngineInternalPrimitiveDecal (0x00BBBB80), CEngineInternalPrimitiveFlareSprite (0x00BCE340), CEngineInternalPrimitiveLine (0x00BC99C0). Members and sizes are those of the Ego_r.pdb type records, the overrides those of the retail table. Three scaffolding classes are not retail, and nothing else defines their names: CConcretePrimitive_00b8ffe0, CConcreteSubNode_00be8d90, CConcreteResource_00bf8c60.

**The old names in the new objects.** Each of the 14 rows stores the vftable of its root class, so VC7.1 also emits that table and the root's OWN deleting destructor under its own name (`??_GCIVCountedPointeeBase@@` 0x004664E0, `??_GCMovableResource@@` 0x009D5110). These are other functions than the rows, and each copy equals retail at that address (36 copies of deleting destructors checked in the 14 objects, 36 equal). HAND.tsv names the rename pair for each row, because the tool otherwise reads the root's copy as "not respelt"; leafeq and pk_all judge every row as usual.

**Headers (guarded, default off).**
- CEngineInternalPrimitiveSprite.h, CEngineInternalPrimitive2DSprite.h, CEngineInternalPrimitive2DClockSprite.h: `..._VIRTUAL_MODEL` declares the class's overrides in its retail table.
- CLandscapeBackgroundSubNodeBase.h: `..._SLOTS_5_TO_8` declares slots 5 to 8 of 0x012A8014.

**Repaired emitters (gate step 6b).** Five landed units emitted their own copy of one of the new selves with other code, or as a second definition beside a strong one. They keep their names and their own functions keep their bytes. DECLDIFF.tsv (kit input; coordinator ruling 2026-12-22) names every symbol that differs from HEAD's object, 29 in all, and the build stops on any other. `logs/declcopies.log` grades each added or changed copy.
- 0x00B3ACD0: the header opt-in FABLE_RETAIL_PARTICLE_GROUP_DESTRUCTOR_PASS29 (landed) makes the two base destructors inline; FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_SETCHILDPRIMITIVE_ORDER (landed) puts slots 7 and 8 of both tables in retail order (they were swapped).
- 0x00BAE160, 0x00BF8CE0: the class models declared the destructors out of line; now they are inline or implicit. In 0x00BAE160 the model also gave slots 2 to 4 of 0x012A5444 to the wrong class (slot 2 under a made-up name); they are now the overrides of CEngineInternalPrimitiveBase that retail has there (0x00B3AA90, 0x00B8FF70, 0x00B3AAA0).
- 0x00BE8E60, 0x00BFBD80: the local CMovableResource model gave slots 2 and 3 bodies of its own (Verify returned 0, retail returns 123). They are declared only now and bind 0x009D50F0 and 0x009D5100. The model still declares the slots in the wrong order (HEAD debt, not touched).

**The nine DECLDIFF lines about vftable slots.** Both units had wrong slots at HEAD already; the new sources match retail's tables.

| row | symbol | change | retail slot | function there |
|---|---|---|---|---|
| 0x00B3ACD0 | `??_7CEngineInternalAttachedPrimitive@@6B@` (0x012A1A04) | slots 7 and 8 were swapped | 0x012A1A20, 0x012A1A24 | 0x00B8FDB0, 0x00B8FDA0 (the two SetChildPrimitive) |
| 0x00B3ACD0 | `??_7CEngineInternalPrimitiveBase@@6B@` (0x012A3D7C) | slots 7 and 8 were swapped | 0x012A3D98, 0x012A3D9C | 0x00B8FDB0, 0x00B8FDA0 |
| 0x00BAE160 | `??_7CEngineInternalPrimitiveSprite@@6B@` (0x012A5444) | slots 2, 3 and 4 name other functions | 0x012A544C, 0x012A5450, 0x012A5454 | 0x00B3AA90, 0x00B8FF70, 0x00B3AAA0 |
| 0x00BAE160 | `CollectStats` of CEngineInternalPrimitiveBase | reference added | 0x012A544C | 0x00B3AA90 |
| 0x00BAE160 | `NotifyReleased` of CEngineInternalPrimitiveBase | reference added | 0x012A5450 | 0x00B8FF70 |
| 0x00BAE160 | `WasRendered` of CEngineInternalPrimitiveBase | reference added | 0x012A5454 | 0x00B3AAA0 |
| 0x00BAE160 | `v002` of CEnginePersistentPrimitiveBase | reference removed (made-up name) | 0x012A544C | 0x00B3AA90 |
| 0x00BAE160 | `NotifyReleased` of CEnginePersistentPrimitiveBase | reference removed (wrong class) | 0x012A5450 | 0x00B8FF70 |
| 0x00BAE160 | `WasRendered` of CEnginePersistentPrimitiveBase | reference removed (wrong class) | 0x012A5454 | 0x00B3AAA0 |

**Differing copies left at HEAD (not touched).** The unit of 0x00BE25F0 emits a copy of `??0CEngineInternalPrimitive2DViewport@@QAE@XZ` that differs from 0x00BE21F0, and the unit of 0x00BE8E60 one of `??0CPatchTesselationEdgeStrip@@QAE@XZ` that differs from 0x00BFC370. That is why 0x00B8FFE0, 0x00B90000 and 0x00BE8D90 do not include those units.

**Checks before the hand-over.** Orphaned spellings: none (`orphscan.py`). Strict leaf and strict headers: 34 of 34 rows MATCH or RELOCATION_MATCH with PASS. Gate step 5 in short: 0 NEQ copies gained, 0 debt copies changed, 0 reached no-home copies gained. New selves in other landed units: 29 definers, 29 identical. VT_ACCEPT.tsv has six lines: three where the only line is `retail vftable not found` for the scaffolding class (it has no table in retail; 0x00B8FFE0, 0x00BE8D90, 0x00BF8C60), and 0x00BF8CE0, 0x00BAE160, 0x00B3ACD0, whose tables are named in their lines.

**Tests.** Unchanged: the rows' behaviour tests are standalone.

**Left out: 0x0099A470** (`??_GCBaseClassNonCopyable@@MAEPAXI@Z`). Twelve landed units emit a pick-any copy of that function that calls the destructor (30 bytes) where retail expands it (31 bytes): 0x00415940, 0x0049BC70, 0x00687050, 0x0099A2F0, 0x009D6FA0, 0x00A07980, 0x00A0D410, 0x00A19C00, 0x00A630D0, 0x00AA8D50, 0x00AC6AE0, 0x00B50BE0. The row takes the name in a later kit, together with those units.

`GDEL_RTTI_FIX_0099a470.patch` corrects one line of `link_first/agents/RC/GDEL_RTTI_FIX.tsv`: 0x0099A470 is `??_GCBaseClassNonCopyable@@MAEPAXI@Z` (protected virtual), in one PDB name set (FableWin.pdb).

**Definer comparison (gate step 6b, both directions).** Run on the built objects with `strongdef_check.py` and `comdat_cmp.py`; log `logs/kit_6b.log`.
- New selves: 25. Landed units that define one of them: 2 copies:

| row | new self | selection here | landed definer | selection there | code identical | used there |
|---|---|---|---|---|---|---|
| 0x00B90000 | `??_GCEngineInternalPrimitiveBase@@UAEPAXI@Z` | pick-any | 0x00BE25F0 | pick-any | yes | yes |
| 0x00B8FFE0 | `??_GCEnginePersistentPrimitiveBase@@UAEPAXI@Z` | pick-any | 0x00BE25F0 | pick-any | yes | yes |

- Functions of other landed rows that the kit's objects emit: 83:

| row | function | selection here | home | selection of the home | code identical | origin |
|---|---|---|---|---|---|---|
| 0x00B3ACD0 | `??_GCBaseClass@@UAEPAXI@Z` | pick-any | 0x004371F0 | pick-any | yes | HEAD had it |
| 0x00B3ACD0 | `??_GCBaseClass@@UAEPAXI@Z` | pick-any | 0x0099A470 | pick-any | NO | HEAD had it |
| 0x00B3ACD0 | `??_GCEngineInternalPrimitiveBase@@UAEPAXI@Z` | pick-any | 0x00B90000 | pick-any | yes | new |
| 0x00B3ACD0 | `??_GCEnginePersistentPrimitiveBase@@UAEPAXI@Z` | pick-any | 0x00B8FFE0 | pick-any | yes | new |
| 0x00B3ACD0 | `??_GCEnginePrimitiveHandle@@UAEPAXI@Z` | pick-any | 0x0041C500 | pick-any | NO | HEAD had it |
| 0x00B3ACD0 | `??_GCIVCountedPointeeBase@@UAEPAXI@Z` | pick-any | 0x00550820 | pick-any | yes | HEAD had it |
| 0x00B3ACD0 | `??_GCIVCountedPointeeBase@@UAEPAXI@Z` | pick-any | 0x005DF5D0 | pick-any | yes | HEAD had it |
| 0x00B49AD0 | `??_GCEngineInternalPrimitiveBase@@UAEPAXI@Z` | pick-any | 0x00B90000 | pick-any | yes | new |
| 0x00B49AD0 | `??_GCEnginePersistentPrimitiveBase@@UAEPAXI@Z` | pick-any | 0x00B8FFE0 | pick-any | yes | new |
| 0x00B49AD0 | `??_GCIVCountedPointeeBase@@UAEPAXI@Z` | pick-any | 0x00550820 | pick-any | yes | HEAD had it |
| 0x00B49AD0 | `??_GCIVCountedPointeeBase@@UAEPAXI@Z` | pick-any | 0x005DF5D0 | pick-any | yes | HEAD had it |
| 0x00B49AF0 | `??_GCEngineInternalPrimitiveBase@@UAEPAXI@Z` | pick-any | 0x00B90000 | pick-any | yes | new |
| 0x00B49AF0 | `??_GCEnginePersistentPrimitiveBase@@UAEPAXI@Z` | pick-any | 0x00B8FFE0 | pick-any | yes | new |
| 0x00B49AF0 | `??_GCIVCountedPointeeBase@@UAEPAXI@Z` | pick-any | 0x00550820 | pick-any | yes | HEAD had it |
| 0x00B49AF0 | `??_GCIVCountedPointeeBase@@UAEPAXI@Z` | pick-any | 0x005DF5D0 | pick-any | yes | HEAD had it |
| 0x00B8FFE0 | `??_GCIVCountedPointeeBase@@UAEPAXI@Z` | pick-any | 0x00550820 | pick-any | yes | HEAD had it |
| 0x00B8FFE0 | `??_GCIVCountedPointeeBase@@UAEPAXI@Z` | pick-any | 0x005DF5D0 | pick-any | yes | HEAD had it |
| 0x00B90000 | `??_GCEnginePersistentPrimitiveBase@@UAEPAXI@Z` | pick-any | 0x00B8FFE0 | pick-any | yes | new |
| 0x00B90000 | `??_GCIVCountedPointeeBase@@UAEPAXI@Z` | pick-any | 0x00550820 | pick-any | yes | HEAD had it |
| 0x00B90000 | `??_GCIVCountedPointeeBase@@UAEPAXI@Z` | pick-any | 0x005DF5D0 | pick-any | yes | HEAD had it |
| 0x00BACE10 | `??0CEngineSubPrimitiveBase@@QAE@PAVCEngineInternalPrimitiveBase@@@Z` | pick-any | 0x00B98A50 | pick-any | yes | HEAD had it |
| 0x00BADE40 | `??0CEngineSubPrimitiveBase@@QAE@PAVCEngineInternalPrimitiveBase@@@Z` | pick-any | 0x00B98A50 | pick-any | yes | HEAD had it |
| 0x00BADE40 | `?GetMagnitude@C3DVector@@QBEMXZ` | pick-any | 0x00C25970 | pick-any | yes | HEAD had it |
| 0x00BADE40 | `?fabs@@YAMM@Z` | pick-any | 0x00415A10 | pick-any | yes | HEAD had it |
| 0x00BAE160 | `??0CEnginePrimitiveHandle@@QAE@XZ` | pick-any | 0x0041BE50 | strong | yes | HEAD had it |
| 0x00BAE160 | `??_GCBaseClass@@UAEPAXI@Z` | pick-any | 0x004371F0 | pick-any | yes | HEAD had it |
| 0x00BAE160 | `??_GCBaseClass@@UAEPAXI@Z` | pick-any | 0x0099A470 | pick-any | NO | HEAD had it |
| 0x00BAE160 | `??_GCEngineInternalPrimitiveSprite@@UAEPAXI@Z` | pick-any | 0x00BB1850 | pick-any | yes | new |
| 0x00BAE160 | `??_GCEnginePrimitiveHandle@@UAEPAXI@Z` | pick-any | 0x0041C500 | pick-any | NO | HEAD had it |
| 0x00BAE160 | `??_GCIVCountedPointeeBase@@UAEPAXI@Z` | pick-any | 0x00550820 | pick-any | yes | new |
| 0x00BAE160 | `??_GCIVCountedPointeeBase@@UAEPAXI@Z` | pick-any | 0x005DF5D0 | pick-any | yes | new |
| 0x00BAE160 | `?Clear@CEnginePrimitiveHandle@@QAEXXZ` | pick-any | 0x0041BE70 | pick-any | NO | HEAD had it |
| 0x00BB1740 | `??0CEngineSubPrimitiveBase@@QAE@PAVCEngineInternalPrimitiveBase@@@Z` | pick-any | 0x00B98A50 | pick-any | yes | HEAD had it |
| 0x00BB1850 | `??_GCEngineInternalPrimitiveBase@@UAEPAXI@Z` | pick-any | 0x00B90000 | pick-any | yes | new |
| 0x00BB1850 | `??_GCEnginePersistentPrimitiveBase@@UAEPAXI@Z` | pick-any | 0x00B8FFE0 | pick-any | yes | new |
| 0x00BB1850 | `??_GCIVCountedPointeeBase@@UAEPAXI@Z` | pick-any | 0x00550820 | pick-any | yes | HEAD had it |
| 0x00BB1850 | `??_GCIVCountedPointeeBase@@UAEPAXI@Z` | pick-any | 0x005DF5D0 | pick-any | yes | HEAD had it |
| 0x00BB1870 | `??_GCEngineInternalPrimitiveBase@@UAEPAXI@Z` | pick-any | 0x00B90000 | pick-any | yes | new |
| 0x00BB1870 | `??_GCEnginePersistentPrimitiveBase@@UAEPAXI@Z` | pick-any | 0x00B8FFE0 | pick-any | yes | new |
| 0x00BB1870 | `??_GCIVCountedPointeeBase@@UAEPAXI@Z` | pick-any | 0x00550820 | pick-any | yes | HEAD had it |
| 0x00BB1870 | `??_GCIVCountedPointeeBase@@UAEPAXI@Z` | pick-any | 0x005DF5D0 | pick-any | yes | HEAD had it |
| 0x00BB1890 | `??_GCEngineInternalPrimitiveBase@@UAEPAXI@Z` | pick-any | 0x00B90000 | pick-any | yes | new |
| 0x00BB1890 | `??_GCEnginePersistentPrimitiveBase@@UAEPAXI@Z` | pick-any | 0x00B8FFE0 | pick-any | yes | new |
| 0x00BB1890 | `??_GCIVCountedPointeeBase@@UAEPAXI@Z` | pick-any | 0x00550820 | pick-any | yes | HEAD had it |
| 0x00BB1890 | `??_GCIVCountedPointeeBase@@UAEPAXI@Z` | pick-any | 0x005DF5D0 | pick-any | yes | HEAD had it |
| 0x00BB6CA0 | `??_GCEngineInternalPrimitiveBase@@UAEPAXI@Z` | pick-any | 0x00B90000 | pick-any | yes | new |
| 0x00BB6CA0 | `??_GCEnginePersistentPrimitiveBase@@UAEPAXI@Z` | pick-any | 0x00B8FFE0 | pick-any | yes | new |
| 0x00BB6CA0 | `??_GCIVCountedPointeeBase@@UAEPAXI@Z` | pick-any | 0x00550820 | pick-any | yes | HEAD had it |
| 0x00BB6CA0 | `??_GCIVCountedPointeeBase@@UAEPAXI@Z` | pick-any | 0x005DF5D0 | pick-any | yes | HEAD had it |
| 0x00BBBB80 | `??0CRightHandedSet@@QAE@ABV0@@Z` | pick-any | 0x0049CF80 | pick-any | yes | new |
| 0x00BBBB80 | `??_GCEngineInternalPrimitiveBase@@UAEPAXI@Z` | pick-any | 0x00B90000 | pick-any | yes | new |
| 0x00BBBB80 | `??_GCEnginePersistentPrimitiveBase@@UAEPAXI@Z` | pick-any | 0x00B8FFE0 | pick-any | yes | new |
| 0x00BBBB80 | `??_GCIVCountedPointeeBase@@UAEPAXI@Z` | pick-any | 0x00550820 | pick-any | yes | HEAD had it |
| 0x00BBBB80 | `??_GCIVCountedPointeeBase@@UAEPAXI@Z` | pick-any | 0x005DF5D0 | pick-any | yes | HEAD had it |
| 0x00BC04F0 | `??0CRGBFloatColour@@QAE@ABVCRGBColour@@@Z` | pick-any | 0x0043E470 | pick-any | NO | HEAD had it |
| 0x00BC04F0 | `??_H@YGXPAXIHP6EPAX0@Z@Z` | pick-any | 0x004038C0 | pick-any | yes | HEAD had it |
| 0x00BC04F0 | `?PrepareForRender@CShaderRenderManager@@QAEXK@Z` | pick-any | 0x009E1280 | pick-any | yes | HEAD had it |
| 0x00BC3B20 | `??_GCEngineInternalPrimitiveBase@@UAEPAXI@Z` | pick-any | 0x00B90000 | pick-any | yes | new |
| 0x00BC3B20 | `??_GCEnginePersistentPrimitiveBase@@UAEPAXI@Z` | pick-any | 0x00B8FFE0 | pick-any | yes | new |
| 0x00BC3B20 | `??_GCIVCountedPointeeBase@@UAEPAXI@Z` | pick-any | 0x00550820 | pick-any | yes | HEAD had it |
| 0x00BC3B20 | `??_GCIVCountedPointeeBase@@UAEPAXI@Z` | pick-any | 0x005DF5D0 | pick-any | yes | HEAD had it |
| 0x00BC99C0 | `??_GCEngineInternalPrimitiveBase@@UAEPAXI@Z` | pick-any | 0x00B90000 | pick-any | yes | new |
| 0x00BC99C0 | `??_GCEnginePersistentPrimitiveBase@@UAEPAXI@Z` | pick-any | 0x00B8FFE0 | pick-any | yes | new |
| 0x00BC99C0 | `??_GCIVCountedPointeeBase@@UAEPAXI@Z` | pick-any | 0x00550820 | pick-any | yes | HEAD had it |
| 0x00BC99C0 | `??_GCIVCountedPointeeBase@@UAEPAXI@Z` | pick-any | 0x005DF5D0 | pick-any | yes | HEAD had it |
| 0x00BCE340 | `??_GCEngineInternalPrimitiveBase@@UAEPAXI@Z` | pick-any | 0x00B90000 | pick-any | yes | new |
| 0x00BCE340 | `??_GCEngineInternalPrimitiveSprite@@UAEPAXI@Z` | pick-any | 0x00BB1850 | pick-any | yes | new |
| 0x00BCE340 | `??_GCEnginePersistentPrimitiveBase@@UAEPAXI@Z` | pick-any | 0x00B8FFE0 | pick-any | yes | new |
| 0x00BCE340 | `??_GCIVCountedPointeeBase@@UAEPAXI@Z` | pick-any | 0x00550820 | pick-any | yes | HEAD had it |
| 0x00BCE340 | `??_GCIVCountedPointeeBase@@UAEPAXI@Z` | pick-any | 0x005DF5D0 | pick-any | yes | HEAD had it |
| 0x00BE8D90 | `??_GCMovableResource@@UAEPAXI@Z` | pick-any | 0x00BDF720 | pick-any | yes | HEAD had it |
| 0x00BE8E60 | `??0CPatchTesselationEdgeStrip@@QAE@XZ` | pick-any | 0x00BFC370 | strong | NO | HEAD had it |
| 0x00BE8E60 | `??1CPatchTesselationEdgeStrip@@UAE@XZ` | pick-any | 0x00BFC410 | strong | NO | HEAD had it |
| 0x00BE8E60 | `??_GCLandscapeBackgroundSubNodeBase@@UAEPAXI@Z` | pick-any | 0x00BE8D90 | pick-any | yes | HEAD had it |
| 0x00BE8E60 | `??_GCMovableResource@@UAEPAXI@Z` | pick-any | 0x00BDF720 | pick-any | yes | HEAD had it |
| 0x00BE8E60 | `??_H@YGXPAXIHP6EPAX0@Z@Z` | pick-any | 0x004038C0 | pick-any | yes | HEAD had it |
| 0x00BF8C60 | `??_GCMovableResource@@UAEPAXI@Z` | pick-any | 0x00BDF720 | pick-any | yes | HEAD had it |
| 0x00BF8CE0 | `??2@YAPAXIPAX@Z` | pick-any | 0x00405C10 | pick-any | yes | HEAD had it |
| 0x00BF8CE0 | `??_GCEngineLandscapeFreeableResource@@UAEPAXI@Z` | pick-any | 0x00BF8C60 | pick-any | yes | new |
| 0x00BF8CE0 | `??_GCMovableResource@@UAEPAXI@Z` | pick-any | 0x00BDF720 | pick-any | yes | new |
| 0x00BFBD80 | `??0CEnginePrimitiveHandle@@QAE@XZ` | pick-any | 0x0041BE50 | strong | NO | HEAD had it |
| 0x00BFBD80 | `??_GCEnginePrimitiveHandle@@UAEPAXI@Z` | pick-any | 0x0041C500 | pick-any | NO | HEAD had it |
| 0x00BFBD80 | `??_GCMovableResource@@UAEPAXI@Z` | pick-any | 0x00BDF720 | pick-any | yes | HEAD had it |

## Landing
- Queue subject: `land: fourteen deleting destructors of the engine primitive and landscape classes take the class of their own vftable, eleven slot functions their PDB names, and five units that emitted copies of their own are repaired (GEN kit GEN_GDEL_2)`
- Body: `Each deleting destructor is slot 0 of one RTTI class table but carried its root class's name, one name at several addresses. Five landed units that emitted copies of their own are repaired; every row keeps its bytes.`
