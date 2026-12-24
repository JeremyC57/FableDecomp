# C_BASECLASS_1: the functions of the four base classes stand in one file, as in retail

Account C kit (builder CB2), 17 rows, no header edit. From plan C5, group OTHER (the class tables of 0x0099A390, 0x0099A430 and 0x0099A4D0), and the rest of their source file. Built with `respell_batch.py prep / build` (names in `logs/HAND.tsv`, edits in `logs/edits.patch`). Built at 05f6bf2966; pre-check on d160bf04af, no file of the kit changed between the two. It needs no other open kit.

## 1. What changes, and why

**Problem.** CBaseClass, CBaseClassNonCopyable, CInitBaseClass and CBaseObject have their functions at 0x0099A2D0 to 0x0099A4D0. Ego_r, FableWin and Ego_d all take them from one object, lib_base_class.obj. We had one file per function, six of them with private copies of the classes, and the class tables of six rows were wrong.

**Edit.** The file of 0x0099A2F0 is the unit now. It holds the constructors, destructors and members of the four classes on the shared headers. Sixteen rows only include it (Option S, `OPTION_S.tsv`); 0x0099A2D0 and 0x0099A470 did so before.

| Row | Function |
|---|---|
| 0x0099A2F0 | `CBaseClassNonCopyable()`, the unit |
| 0x0099A2D0, 0x0099A470 | `CBaseClass()`, deleting destructor of CBaseClassNonCopyable |
| 0x0099A310, 0x0099A330, 0x0099A340, 0x0099A350 | `CInitBaseClass()`, `IsValid`, `Validate`, `Initialise` |
| 0x0099A360, 0x0099A410, 0x0099A490 | `CInitBaseClass::Uninitialise`, `~CInitBaseClass`, its deleting destructor |
| 0x0099A380, 0x0099A390, 0x0099A3B0 | `CBaseObject()`, copy constructor, `operator=` |
| 0x0099A3C0, 0x0099A400, 0x0099A430, 0x0099A4D0 | `ClearIntelligentPointers`, `Validate`, `~CBaseObject`, its deleting destructor |

~CBaseClass 0x0099A2E0 and ~CBaseClassNonCopyable 0x0099A300 keep files of their own: hundreds of objects carry pick-any copies of them.

**What is gone.** The private copies of the classes in 0x0099A310, 0x0099A390, 0x0099A3C0, 0x0099A430, 0x0099A490 and 0x0099A4D0; the FORCEINLINE destructor of 0x0099A490 (the plain destructor in the same file expands by itself); the helper class of 0x0099A360 that only took the address of Uninitialise.

**One data name.** The counter at 0x013BCA18 was `g_initBaseClassCount_013bca18` (long). It is `GNoInitClassesInstantiated` (unsigned long). The name stands in one PDB name set only, the public symbols of Ego_d; the neighbour 0x013BCA14 `GNoInitClassesInitialised` is landed from the same set. 0x0099A310 is the only landed row that uses the counter, so no other row has to follow. The old name stands in the test of 0x00B260B0 as a definition for the linker; that test is not changed and passes as before (it links no object of this kit).

## 2. COMDAT selection change of 0x0099A360

`CInitBaseClass::Uninitialise` goes from pick-any to one ordinary function (`logs/SELECTION.txt`). No HOME_CHANGE.tsv line is needed, because that file is for the other direction.

- **Reason.** The function is written in lib_base_class.cpp and not in a header: all three debug builds take it from lib_base_class.obj, and functions of other objects call it. Fable.exe has eleven calls, at 0x00412F60, 0x00487B57, 0x0049BA3E, 0x0049BA5C, 0x004AE990, 0x009A6363, 0x009F4976, 0x00A5FA60, 0x00A6C120, 0x00B232B0 and 0x00B25FFE. It was pick-any only because two of our files had to carry it.
- **Landed objects that define it:** 0x0099A360 and 0x0099A410, both rows of this kit. There is no copy outside the kit, so none has to be cured.

## 3. No second definition outside the kit

The census of all landed objects was read for the 17 names:

- `??0CBaseClass@@QAE@XZ` (0x0099A2D0) has pick-any copies in ten script rows: 0x00D50C60, 0x00D7F460, 0x00E04BD0, 0x00E83A20, 0x00EDF3A0, 0x00EDFA00, 0x00F00C90, 0x00F045E0, 0x00F051D0, 0x00F08E90. HEAD has the same ten; this kit changes neither them nor the kind of the home.
- `??_GCInitBaseClass@@MAEPAXI@Z` (0x0099A490) has one pick-any copy, in 0x00A0A920, as at HEAD.
- The other fifteen names have no definition outside the kit, strong or pick-any.
- Gate step 6b, run ahead of the gate on this base: 15 row objects, 0 clashes; 1,269 candidate objects read, none defines one of the ten new names.

Only 0x0099A2D0 and 0x0099A470 include the unit's file, and both are rows of this kit. No row outside the kit includes one of the 17 files, so no other object changes.

## 4. Checks

- The own functions of all 17 rows are byte-equal before and after.
- Copies that differ from their landed row: 0 now (`pk_all.py`). At HEAD five such copies were used, in 0x0099A380 and 0x0099A390 (deleting destructor of CBaseObject, home 0x0099A4D0) and in 0x0099A430, 0x0099A490 and 0x0099A4D0 (deleting destructor of CBaseClass, home 0x004371F0); now none (`usedcopies.py`, 15 objects, no line and no name without a home).
- Class tables: 7 wrong ones in six rows before (0x0099A310 two, 0x0099A380, 0x0099A390, 0x0099A430, 0x0099A490 and 0x0099A4D0 one each), 0 now; 15 of 15 objects with tables are right (`vtgate2.py`). At HEAD 8 objects held tables.
- Behaviour tests: 15 of 15 pass. One test is changed, that of 0x0099A380: it counted calls of a destructor that it defined itself. The unit brings the real destructor, so the test looks at what that one does.
- Names against the PDB signatures (`pdb_sig_check.py`): 18 names, none with another signature.
- Local classes (`local_models.py`): 15 row sources, 0 new models, OK
- Pre-check with LAND_PRE=1 and step 7b (`logs/precheck.log`): passed. Full gate: passed on 233730aa91 (`logs/land_check.log`).

## Outside copies

None differs. The pick-any copies in objects outside the kit are those of section 3: `??0CBaseClass@@QAE@XZ` in ten script rows and `??_GCInitBaseClass@@MAEPAXI@Z` in 0x00A0A920, both as at HEAD, and neither home changes its kind.

## Landing

- Queue subject: land: the functions of CBaseClass, CInitBaseClass and CBaseObject share one unit
- Body: retail compiled them in one file, lib_base_class.cpp. The file of 0x0099A2F0 holds them on the shared headers now and sixteen rows include it. The class tables of six rows are right now, the private class copies and a forced destructor are gone, and the counter at 0x013BCA18 has its name from Ego_d.
