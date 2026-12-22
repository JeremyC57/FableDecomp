# NE2_CLASS_1: LHA::CET replaces three stand-in classes

11 rows edited, 5 tracker moves. Class-rename trial 1 of 3 (owner decision 2026-12-22, EXTRA_RULES.md last section). Research: NR6, 2026-12-21.

**Problem.** One class of the sound engine had four models: `CVtable_012b1a54` (its two constructors), `T` (its destructor), `CLandscapeBackgroundPatch`
(its deleting destructor) and `CSampleQueryLH` (six CSoundBankLH / CSoundEmitterLH rows and libpk/CSoundSystem.h). No caller linked to the code it calls.

**Name.** Ego_r.pdb and FableWin.pdb both hold the type record of `LHA::CET`: 0x14 bytes, virtual destructor in slot 0, NumType +4, NumId +8, TextId +0xC,
Bank +0x10, constructors (CBank*, const char*) and (CBank*, ETypes, unsigned int). The retail bodies store exactly those fields and the one-slot vftable
0x012B1A54. No PDB lists a function symbol of the class, so the five addresses get descriptive lines that cite the type records.

**Edit.** All rows use engine/LHA_CET.h. The four owner rows are rewritten; the deleting destructor 0x00C08790 comes from the unit of ~CET (Option S, the
landed form of 0x00C4CF80), with automatic inlining off for ~CET, because retail calls it. In the six caller rows only the class, the type of the bank
pointer and the enum constant E_TYPE_NUM_ID (value 0) change. libpk/CSoundSystem.h changes the parameter type of PlayEvent; 98 landed rows
reach that header. Only 0x00AABF60 sees the declaration: it was rebuilt and proven. The other 97 were not rebuilt; their preprocessed source and test are
identical with the old and the new header, so the compiler gets the same input. Tests keep their own model under the new name; no check changed.

| address | was | name |
|---|---|---|
| 0x00C08720 | `CVtable_012b1a54` constructor | `??0CET@LHA@@QAE@PAVCBank@1@PBD@Z` |
| 0x00C08750 | `CVtable_012b1a54` constructor | `??0CET@LHA@@QAE@PAVCBank@1@W4ETypes@01@I@Z` |
| 0x00C08780 | `T` destructor | `??1CET@LHA@@UAE@XZ` |
| 0x00C08790 | `CLandscapeBackgroundPatch` deleting destructor | `??_GCET@LHA@@UAEPAXI@Z` |
| 0x012B1A54 | `CVtable_012b1a54` vftable | `??_7CET@LHA@@6B@` |

**The home of FindFirstSetBit 0x00A3F860.** The two emitter rows 0x00AABD50 and 0x00AABF60 define this helper inline and emit a pick-any copy of it; the home row
defined it strongly, so the linker would report it twice (LNK2005). The kit makes the home's definition inline too, with an address-taking helper that
makes VC7.1 emit it. Its name, its code and its test do not change; only the selection of its section does.

Callers bound to the new names: 0x00A0B790 0x00A0B850 0x00A0B900 0x00A0BA40 0x00AABD50 0x00AABF60.

## Landing
- Queue subject: `land: the sound engine's event key LHA::CET replaces three stand-in classes, 11 rows, 5 tracker moves (NE kit NE2_CLASS_1)`
- Body: `Both PDB type records give the class, its members and its constructors; the callers in CSoundBankLH and CSoundEmitterLH now bind them.`

**Leaf line of 00aabd50 (coordinator, 2026-12-22).** The first landing try stopped at the strict regrade: the row's `// Leaf:` line and its descriptive line spelled the last parameter `_N@Z` where the compiler writes the back-reference `2@Z`. Both lines are corrected; the code is unchanged.
