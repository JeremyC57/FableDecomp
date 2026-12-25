SW='with a switch of engine/CPersistContext.h'
SOURCE='the list of faulty class tables, group DEF'
HEADERS='engine/CPersistContext.h gets one opt-in switch, `FABLE_RETAIL_CPERSISTCONTEXT_TRANSFERSUBCOMPONENT_NAMED`, off by default: with it off the text is the text at HEAD. engine/CPersistContext_TransferableSubComponent.h and engine/CPersistContext_TransferableSubComponentGenericType.h are new.'
TITLE='the transfer wrapper of `CTCNoiseDef` writes its whole class table, NROWS landed rows'
PROBLEM='`CPersistContext::TransferSubComponent<CTCNoiseDef>` 0x00455F3C was landed with a local wrapper class. The class table that it wrote had one function; the table 0x012338FC of Fable.exe has three. These three had landed with invented names (`vfunc_0`, `vfunc_1`, `vfunc_2`).'
DIRECTION='No old name is in a PDB. Each of the three new names is in Ego_r.pdb and FableWin.pdb.'
SIGS='None.'
SUBJECT='the transfer wrapper of CTCNoiseDef writes its whole class table, NROWS rows'
BODY='CPersistContext::TransferSubComponent<CTCNoiseDef> stands on shared headers now, and the class table it writes has the three functions of Fable.exe. These functions take their PDB names.'
OPEN='None.'
ITEMS=['''**Class table, slot by slot.** The table was read from Fable.exe and compared with what the row writes, at HEAD and now:

SHORTTABLES''',
'''**The three functions of the table 0x012338FC take their PDB names.** They lie one behind the other in Fable.exe and are the private overrides of `CPersistContext_TransferableSubComponent<CTCNoiseDef>`:

| Slot | Address | New name | Old name | Ego_r.pdb | FableWin.pdb |
|---|---|---|---|---|---|
| 0 | 0x00455FA0 | `Transfer` | `vfunc_0` | 0x0045A5E2 | 0x019AA1C7 |
| 1 | 0x00455FA8 | `AreDefaultValsApplied` | `vfunc_1` | 0x0045A5EA | 0x019AA1ED |
| 2 | 0x00455FB4 | `SetDefaulValsApplied` | `vfunc_2` | 0x0045A5F6 | 0x019AA206 |

The third name has no `t` in "Default" in both PDBs; the kit keeps that spelling. No landed row calls the three by name.''',
'''**One class in place of four.** Each row had a wrapper class and an owner class of its own. They use `CTCNoiseDef` and the wrapper of the shared header now. The interface class `CPersistContext_TransferableSubComponentGenericType` is named in Ego_r.pdb, FableWin.pdb and Ego_d.pdb; its functions are the three overrides, in the order of the class table.''',
'''**New tests** for 0x00455FA0, 0x00455FA8 and 0x00455FB4: the old ones tested a copy of the function on a class of their own. The new ones run the code of the shared header through the interface. They check the same as before (the call is handed on, only the flag `DefaultValsApplied` is read or written) and that a second component and the other flags do not change.''',
]
