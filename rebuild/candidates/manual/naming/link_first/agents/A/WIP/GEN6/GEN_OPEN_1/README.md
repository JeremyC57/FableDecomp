# Kit GEN_OPEN_1: eight rows close six open names of the link

**Fix.**
- **Three exit functions.** 0x01229480, 0x01229E20 and 0x0122A460 destroy the static arrays CTCWife::WifeAppearanceDialogueGroupStemNames, CTCFireheartMinigame::BlockNames and CAIStateGroup_OpinionReactionRoot::Behaviours at exit. They were stand-ins with a made-up class (AutoTinyReverseLoopTarget) and made-up arrays that nothing defines. They are thin rows of the units that define the arrays now (0x0121E260, 0x0121F2D0, 0x01221D20), so the array and its exit function come from one object, as in retail. Names of the three functions: Ego_r.pdb and FableWin.pdb.
- **CRenderManager2D::LibraryStateBlockFunctions, 0x01396510.** Row 0x009D9C80 (DrawBufferedPolys) reads the table, and no landed row defined it. The row defines it now, with its five state functions 0x01396530 to 0x01396540 behind it. The classes come from their shared headers; the object names stand in FableWin.pdb.
- **The libpk read callback, 0x0139CA38.** 0x00C62E60 was filed as `PKRASlaveObject::PassToSlave`. It is slot 0 and the only slot of another class table, 0x012B93DC, which the constructor 0x00C62F50 stores and which the one object 0x0139CA38 holds. The row models that class, defines the object, and 0x00C4C8B0 and 0x00C4CAB0 refer to it. 0x012164C0 is the unwind function of 0x00C62E60 and carries its name.

**Names.** libpk has no PDB. `PKRASlaveCallback`, `ReplyToUser` and `g_RASlaveCallback` are descriptive names (DESCRIPTIVE.tsv, basis style): the file string of the function is ".\PKRASlaveObject.cpp", and the landed interface IUserCallback has ReplyToUser(bool, void*) in the same slot.

**Changed addend.** 0x0122A460: retail loads the end address of the loop, 0x013BB768 + 79 * 40. The old text named 0x013BB768 itself, the new one names the array at 0x013BB748 (+0x20 is the CCharString member). DATA_ADDEND.tsv holds the pair; both names resolve to the same retail byte. The row is staged by `agent_tools/CX1/handown.py`, and so is 0x009D9C80, which gains definitions and keeps its own function unchanged.

**Class table.** `??_7PKRASlaveCallback@@6B@` has no type descriptor, so vtgate2 cannot find it (VT_ACCEPT.tsv). Slot 0 is 0x00C62E60, this kit's own row; the next word of the exe is text.

**Header edits.** None.

**Tests.** All eight pass.

**Debt.** None.

## Landing
- Queue subject: `land: 8 rows, three exit functions, the 2D state function table and the libpk read callback get their own definitions, six open names of the link close`
- Body: `Link-first (kit GEN_OPEN_1): 0x01229480, 0x01229E20 and 0x0122A460 become thin rows of the units that define their arrays; 0x009D9C80 defines CRenderManager2D::LibraryStateBlockFunctions and its five state functions; 0x00C62E60 is the read callback of the libpk slave objects and defines the object 0x0139CA38 that 0x00C4C8B0 and 0x00C4CAB0 pass. One changed data addend (0x0122A460, DATA_ADDEND.tsv). No header edit.`
