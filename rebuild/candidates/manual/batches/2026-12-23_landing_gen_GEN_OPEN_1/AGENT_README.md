# Kit GEN_OPEN_1: 21 rows close eight open names of the link

**Fix.**
- **Three exit functions.** 0x01229480, 0x01229E20 and 0x0122A460 destroy the static arrays CTCWife::WifeAppearanceDialogueGroupStemNames, CTCFireheartMinigame::BlockNames and CAIStateGroup_OpinionReactionRoot::Behaviours at exit. They were stand-ins with a made-up class (AutoTinyReverseLoopTarget) and made-up arrays that nothing defines. They are thin rows of the units that define the arrays now (0x0121E260, 0x0121F2D0, 0x01221D20), so the array and its exit function come from one object, as in retail. Names of the three functions: Ego_r.pdb and FableWin.pdb.
- **CRenderManager2D::LibraryStateBlockFunctions, 0x01396510.** Row 0x009D9C80 (DrawBufferedPolys) reads the table, and no landed row defined it. The row defines it now, with its five state functions 0x01396530 to 0x01396540 behind it. The classes come from their shared headers; the object names stand in FableWin.pdb.
- **The libpk read callback, 0x0139CA38.** 0x00C62E60 was filed as `PKRASlaveObject::PassToSlave`. It is slot 0 and the only slot of another class table, 0x012B93DC, which the constructor 0x00C62F50 stores and which the one object 0x0139CA38 holds. The row models that class, defines the object, and 0x00C4C8B0 and 0x00C4CAB0 refer to it. 0x012164C0 is the unwind function of 0x00C62E60 and carries its name.
- **PKRASlaveObject, 0x012B93D4.** The constructor 0x00C62E20 had a class table of three slots with PassToSlave as the third. Retail has two: the next word is the table of the callback class. The old model also declared OnComplete with `void*`; the landed row 0x00C62E40 has `bool`. Both are right now, so the object refers to the landed `?OnComplete@PKRASlaveObject@@UAEX_NJ@Z`. The destructor 0x00C62E10 and the deleting destructor 0x00C62F30 stood under a class `T` and carry the names of the class now.
- **PKRASlaveObject_Local, 0x012B938C.** The slave object with a buffer of its own stood under five class names: CSBAgents_00c62c70 (constructor 0x00C62C70), CTCInventoryItem_00c62bb0 (destructor 0x00C62BB0), CVtable_012b938c (OnComplete 0x00C62C30), C_00c62c20 (GetBuffer 0x00C62C20) and CLandscapeBackgroundPatch (deleting destructor 0x00C62DF0). It is one class with one table of two slots. 0x01216480, 0x01216492, 0x0121649A and 0x012164A2 are the unwind rows of its destructor and constructor.

**Names.** libpk has no PDB. `PKRASlaveObject_Local` is named after the file string ".\PKRASlaveObject_Local.cpp" in its constructor. `PKRASlaveCallback`, `ReplyToUser` and `g_RASlaveCallback` are descriptive names (DESCRIPTIVE.tsv, basis style): the file string of the function is ".\PKRASlaveObject.cpp", and the landed interface IUserCallback has ReplyToUser(bool, void*) in the same slot.

**Changed addend.** 0x0122A460: retail loads the end address of the loop, 0x013BB768 + 79 * 40. The old text named 0x013BB768 itself, the new one names the array at 0x013BB748 (+0x20 is the CCharString member). DATA_ADDEND.tsv holds the pair; both names resolve to the same retail byte. The row is staged by `agent_tools/CX1/handown.py`. So are 0x009D9C80, which gains definitions and keeps its own function unchanged, and the libpk rows, because respell_batch does not build with a new header.

**Class table.** `??_7PKRASlaveCallback@@6B@` has no type descriptor, so vtgate2 cannot find it (VT_ACCEPT.tsv). Slot 0 is 0x00C62E60, this kit's own row; the next word of the exe is text. The tables of the two slave classes have no type descriptor either; their slots are read against their landed bindings and agree.

**Header edits.** Two new shared headers. libpk/PKRASlaveCallback.h has the callback class and its object; 0x00C62E60, 0x00C4C8B0 and 0x00C4CAB0 include it. libpk/PKRASlaveObject.h has the two slave classes; its rows and the callers 0x00C4C8B0 and 0x00C4CAB0 include it. No landed row outside the kit includes either.

**Tests.** All 21 pass.

**Debt.** None.

**Include rows.** 0x00C62F30 and 0x00C62DF0 include the source of the constructors 0x00C62E20 and 0x00C62C70. VC7.1 emits the class table, and with it the deleting destructor, in the unit of the constructor. The emitted functions have 30 bytes and equal the exe. This form was granted for these two rows on 2026-12-23, on the grounds of 0x00C3CFC0 and 0x00826420: the constructor's unit emits the table and the function, and no other row calls the stand-in names. The comparison of the copies is in logs/gdtor_copies.txt.

**CString.** 0x00C62C70, 0x00C62E60, 0x00C4C8B0 and 0x00C4CAB0 had a local copy of CString. They take engine/CString.h now (FABLE_RETAIL_CSTRING_BUILDERS, _ALLOCCOPY, _DEFAULT_CTOR); the header is unchanged. Their code is unchanged. HDR_AS_HEAD.txt is empty. 0x00C4C8B0 and 0x00C4CAB0 also have their full `// Leaf:` line now. All rows of the kit and the eight that include them were graded with strict headers and strict leaf: logs/strict.log.

**Left.** None. Every landed file that has PKRASlaveObject in a class body was read, and all of them include the shared header now.

## Landing
- Queue subject: `land: 21 rows, three exit functions, the 2D state function table and the libpk read callback get their own definitions, eight open names of the link close`
- Body: `Link-first (kit GEN_OPEN_1): 0x01229480, 0x01229E20 and 0x0122A460 become thin rows of the units that define their arrays; 0x009D9C80 defines CRenderManager2D::LibraryStateBlockFunctions and its five state functions; 0x00C62E60 is the read callback of the libpk slave objects and defines the object 0x0139CA38 that 0x00C4C8B0 and 0x00C4CAB0 pass. One changed data addend (0x0122A460, DATA_ADDEND.tsv). PKRASlaveObject and PKRASlaveObject_Local take one name each in all their rows, with class tables of two slots. New headers libpk/PKRASlaveCallback.h and libpk/PKRASlaveObject.h.`
