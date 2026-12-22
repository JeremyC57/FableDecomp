# GEN_NONCOPY_1: the deleting destructor of CBaseClassNonCopyable takes its own name, and the twelve units that emitted a differing copy of it are repaired

Hand kit: each new source is compiled at the row path, and its leaf equals the landed leaf (bytes and relocation shape).

**What was wrong.** 0x0099A470 is slot 0 of the vftable 0x0129A7C4 (RTTI CBaseClassNonCopyable) but carried `??_GCBaseClass@@UAEPAXI@Z`, the name of 0x004371F0. One name at two addresses breaks the link.

**Name.** `??_GCBaseClassNonCopyable@@MAEPAXI@Z`, FableWin.pdb (one PDB name set). `M` because the destructor is protected.

**Row.** 0x0099A470 is an include-only row (Option S) of 0x0099A2F0, the class's constructor in the same run of retail code: that unit stores the vftable, so it emits this copy. THIN.tsv names the pair; its whole object equals the parent's, symbol by symbol. The unit also emits CBaseClass's OWN deleting destructor (0x004371F0) under its own name, which is another function; HAND.tsv therefore names the rename pair.

**Repaired emitters (gate step 6b).** Twelve landed units emitted a pick-any copy of the new self that calls the destructor (30 bytes), where retail expands it (31 bytes). They keep their names and their own functions keep their bytes.
- 0x00415940, 0x0049BC70, 0x009D6FA0, 0x00A07980, 0x00A19C00, 0x00A630D0, 0x00AA8D50, 0x00AC6AE0, 0x00B50BE0: the local model of CBaseClassNonCopyable had no declared constructor, so the unit stored that base's vftable itself. The shared header replaces the model; its constructor is out of line (0x0099A2F0), as in retail, and the unit no longer emits the vftable or the copy.
- 0x0099A2F0: on the shared headers, with both destructors inline, so its copy equals retail 0x0099A470.

DECLDIFF.tsv (kit input; coordinator ruling 2026-12-22) names every symbol that differs from HEAD's object, 65 in all, and the build stops on any other. `logs/declcopies.log` grades each added or changed copy that has a retail address.

- 0x00A0D410: an include-only row (Option S) of the destructor 0x00A0D3D0, the function before it in retail. That landed unit stores the vftable and so emits this function with retail's bytes; the row's own model is gone.

- 0x00687050: an include-only row (Option S) of ~CTCBase, 0x00686830, whose landed unit stores the vftable and emits this function with retail's 36 bytes. The row's own model is gone: it emitted an implicit default constructor of CTCBase that differed from the copies in 0x004E160C and 0x0070BB80 (`declcopies.py` stopped the second build on it), and retail has only CTCBase(CThing&), 0x00686800. The function is the same one: `??_GCTCBase@@UAEPAXI@Z`, the row's name before and after (slot 0 of CTCBase's vftable 0x0125BE0C, RTTI). In the unit of ~CTCBase the compiler expands that destructor's body in it, so it stores 0x0125BE0C, calls ~CBaseClassNonCopyable (0x0099A300), tests the flag, calls operator delete (0x00BFE9BC) and returns, as retail does at 0x00687050; the leaf grades EQ there with every relocation target.

**CBaseClass's constructor.** 0x0099A2D0, 0x0099A2F0 and 0x0099A470 lie next to each other in retail. The unit of 0x0099A2F0 now defines the constructor 0x0099A2D0 as a normal function and expands it in place, as retail does; 0x0099A2D0 is an include-only row of that unit, so the link gets one definition.

**Two constructors only declared.** 0x0049BC70 and 0x00B50BE0 emitted an implicit constructor of their class that differed from the landed one (0x0049BB60, 0x00B50FB0). The class now declares it, and the file-local scaffolding emits the vftable through the inline destructor.

**Vftable check by hand (0x00415940, approved by the coordinator).** `vtgate2.py` does not read the tables of a class with two bases. Fable.exe proves both real tables of CGameComponent by RTTI and by slot: the main table 0x0122ECB0 (locator 0x0132CFC8, offset 0; slots 0x00415940, 0x00415920, `__purecall`, `__purecall`, 0x00415930) and the table of its base CDeviceResetCallback, 0x0122ECA4 (locator 0x0132CF78, offset 4, which is that base's displacement in the class hierarchy; two `__purecall`). Every slot agrees, and the kit changes none of them. CGameComponent_Concrete is the unit's scaffolding class and has no table in retail. The kit's `VT_ACCEPT.tsv` records the verdict; the other lines there are the tool's own.

**Tests.** Unchanged: the rows' behaviour tests are standalone.

**Undefined names.** Names that the kit's objects refer to and nothing defines: 12 at HEAD, 9 after the kit. New to the link: 0.

**Definer comparison (gate step 6b, both directions).** Run on the built objects with `strongdef_check.py` and `comdat_cmp.py`; log `logs/kit_6b.log`.
- New selves: 1. Landed units that define one of them: 0 copies.
- Functions of other landed rows that the kit's objects emit: 8:

| row | function | selection here | home | selection of the home | code identical | origin |
|---|---|---|---|---|---|---|
| 0x00415940 | `??2@YAPAXIPAX@Z` | pick-any | 0x00405C10 | pick-any | yes | HEAD had it |
| 0x0099A2D0 | `??1CBaseClass@@UAE@XZ` | pick-any | 0x0099A2E0 | pick-any | yes | new |
| 0x0099A2D0 | `??_GCBaseClass@@UAEPAXI@Z` | pick-any | 0x004371F0 | pick-any | yes | HEAD had it |
| 0x0099A2F0 | `??1CBaseClass@@UAE@XZ` | pick-any | 0x0099A2E0 | pick-any | yes | new |
| 0x0099A2F0 | `??_GCBaseClass@@UAEPAXI@Z` | pick-any | 0x004371F0 | pick-any | yes | new |
| 0x0099A470 | `??1CBaseClass@@UAE@XZ` | pick-any | 0x0099A2E0 | pick-any | yes | new |
| 0x0099A470 | `??_GCBaseClass@@UAEPAXI@Z` | pick-any | 0x004371F0 | pick-any | yes | new |
| 0x00A0D410 | `?RemoveFromInterface@CAInputProcess@@QAEXXZ` | pick-any | 0x00A0D2D0 | strong | yes | from the unchanged parent 0x00A0D3D0 |

## Landing
- Queue subject: `land: the deleting destructor of CBaseClassNonCopyable takes its own name, and twelve units that emitted a differing copy of it are repaired (GEN kit GEN_NONCOPY_1)`
- Body: `0x0099A470 carried the name of 0x004371F0. Nine units now use the shared class header and emit no copy, two rows (0x00687050, 0x00A0D410) are include-only rows of landed units, and the constructor's unit emits retail's copy. Every row keeps its bytes.`
