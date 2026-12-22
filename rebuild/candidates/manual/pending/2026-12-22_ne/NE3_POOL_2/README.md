# NE3_POOL_2: libpk's own memory pool class takes one shared header and one name per function

18 rows, 16 tracker moves: 1 split_fixable -> agree_descriptive, 9 split_unknown -> agree_descriptive, 2 standin -> agree_descriptive, 3 standin -> agree_std, 1 split_unknown -> standin (10 descriptive lines, 0 placement lines).

**Problem.** libpk has its own build of the engine's handle-based memory pool (class table 0x012B4098, landed as PKCHandleBasedMemoryPool). Its functions were landed under four class names (CHandleBasedMemoryPool_Methods, CLandscapeFreeAreaList_00c282e0, CStackOwner_00c287e0, PKCHandleBasedMemoryPool) with row-local models, and their callers used yet other spellings, so nine of them had two or three names each.

**Names.** Research of NE2 and of this lane, checked for each row against the engine twin and the callers.
- The class name PKCHandleBasedMemoryPool and its table are landed (owner decision, style of the libpk source file names).
- **Function names**: the engine's own pool CHandleBasedMemoryPool stands at 0x00A01D40 to 0x00A03AF0 and has its names in Ego_r.pdb. The libpk build has the same functions in the same order; each row was matched by what it does and by its callers. libpk itself has no PDB, so the names are descriptive (one source).
- CombineAreas and CombineAdjacentAreas return the merged area here, where the engine's return nothing: the callers use eax. Initialise takes (unsigned long, long): the second argument is the block count for a partial defragment, stored at +0x30.
- **ReleaseBuffer** has no PDB name; it is named for what it does, as landed.
- **PKCFailedAllocationHandler** (table 0x012B37FC) is the landed name of the pool's default failure handler.
- **InsertFreeArea_00c27ef0** (0x00C27EF0) and FindLargestFreeArea (0x00C28050) stay as they are: 0x00C28870, which account B holds, defines or binds them. The plain name InsertFreeArea can follow after that row.


**Edit.** libpk/PKCHandleBasedMemoryPool.h gets two opt-ins, both off by default: FABLE_RETAIL_LIBPK_POOL_AREAS (the pool's functions and the names of the words +0x20 to +0x30) and FABLE_RETAIL_LIBPK_POOL_CONSTRUCTOR (the VC7.1 library vector's default constructor, whose call of _Xlen gives 0x00C28AE0 its exception frame; the row had a made-up `reserve(0)` for it). One wrong declaration goes: `bool Initialise(unsigned long, unsigned long)`, used by 0x00C222D0 only. 0x00C29CA0 is compiled from the unit of 0x00C287E0, whose vector member it destroys. 0x00C28AE0 constructs the pool's name with the inline default constructor of CString, so its object holds a pick-any copy of that function; its home 0x00C08880 defined it as an ordinary function, which the linker would refuse next to a copy. MFC defines the constructor inline, so the home now takes it from engine/CString.h. The two copies are equal. The drafts are NE2's (planned as NE2_HANDLER_2); I took them over, compared them with HEAD again and completed the tests.

**Funclets of edited parents.** 62 EH unwind funclet rows only include the source of a row that this kit edits: 0x01212B4A (0x00C222D0), 0x01212B52 (0x00C222D0), 0x01212B5A (0x00C222D0), 0x01212B65 (0x00C222D0), 0x01212B70 (0x00C222D0), 0x01212B7B (0x00C222D0), 0x01212B86 (0x00C222D0), 0x01212B94 (0x00C222D0), 0x01212BA2 (0x00C222D0), 0x01212BB0 (0x00C222D0), 0x01212BBE (0x00C222D0), 0x01212BCC (0x00C222D0), 0x01212BDA (0x00C222D0), 0x01212BE8 (0x00C222D0), 0x01212BF6 (0x00C222D0), 0x01212C04 (0x00C222D0), 0x01212C12 (0x00C222D0), 0x01212C20 (0x00C222D0), 0x01212C2E (0x00C222D0), 0x01212C36 (0x00C222D0), 0x01212C44 (0x00C222D0), 0x01212C4C (0x00C222D0), 0x01212C5A (0x00C222D0), 0x01212C62 (0x00C222D0), 0x01212C70 (0x00C222D0), 0x01212C78 (0x00C222D0), 0x01212C86 (0x00C222D0), 0x01212C94 (0x00C222D0), 0x01212CAC (0x00C22520), 0x01212CB4 (0x00C22520), 0x01212CBF (0x00C22520), 0x01212CCA (0x00C22520), 0x01212CD5 (0x00C22520), 0x01212CE0 (0x00C22520), 0x01212CEE (0x00C22520), 0x01212CFC (0x00C22520), 0x01212D0A (0x00C22520), 0x01212D18 (0x00C22520), 0x01212D26 (0x00C22520), 0x01212D34 (0x00C22520), 0x01212D42 (0x00C22520), 0x01212D50 (0x00C22520), 0x01212D5E (0x00C22520), 0x01212D6C (0x00C22520), 0x01212D7A (0x00C22520), 0x01212D88 (0x00C22520), 0x01212D96 (0x00C22520), 0x01212DA4 (0x00C22520), 0x01212DB2 (0x00C22520), 0x01212DC0 (0x00C22520), 0x01212DCE (0x00C22520), 0x01212DD6 (0x00C22520), 0x01212DDE (0x00C22520), 0x01212DE6 (0x00C22520), 0x01212DEE (0x00C22520), 0x01212DF6 (0x00C22520), 0x01212DFE (0x00C22520), 0x01212E06 (0x00C22520), 0x01212E0E (0x00C22520), 0x01212E16 (0x00C22520), 0x01212E1E (0x00C22520), 0x01212E26 (0x00C22520). They are in INCL.tsv and THIN.tsv: the own function equals HEAD's and the whole object equals the parent's new object.

**Class tables.** Read with the vtgate2.py / vtbetter.py of 8d2fcbe635 beforehand (vtb.py: the tree with this kit's class-table bindings): 71 objects define a class table; 7 are OK slot by slot, 64 have HEAD's verdict. VT_ACCEPT.tsv has no line: the tables without type records are found by their landed bindings.

**Moves that the first prediction missed.** The build's tracker differed from the first prediction in six addresses; each was read, and none ends worse than HEAD: 0x00C27EF0 split_unknown to standin (it keeps the name InsertFreeArea_00c27ef0@PKCHandleBasedMemoryPool), the funclets 0x012134A0 / 0x012134AB / 0x012134B9 standin to agree_std, 0x012B37FC split_fixable to agree_descriptive, 0x012B4098 split_unknown to agree_descriptive. EXPECTED_MOVES holds the corrected list.

**Tests.** 11 tests and four funclet tests are replaced. HEAD's versions carried a copy of the function (or a small model of it) inside the test, so they never ran the row's own source; the new ones compile the row's source in and stub the callees. Every check of HEAD's versions is kept:

| test | checks at HEAD | new checks |
|---|---|---|
| 00c27e60 | buffer freed once, buffer and sizes cleared, counts cleared, word at +0x20 untouched; without an unaligned buffer nothing is freed, buffer and size stay | the same, and the block that is freed |
| 00c27ea0 | address, size, padding, status, lock, resource, both links and the back links; no neighbours | the same, and the handle word is not written |
| 00c27f50 | middle, first and last of three areas unlinked | the same, and the head of a two-area list |
| 00c27f80 | both areas removed, one inserted, sizes, links; second merge without successor | the same, and the order of the three calls |
| 00c27fd0 | empty pool, best fit, exact fit, too large, later bucket, cap at 255, 0x7fffffff never found | the same cases with the same sizes, and seven more |
| 00c28240 | old buffer released, size, maximum, alignment, one free area of the whole pool inserted | the same through the arguments of CreateArea (a stub here; the fields that CreateArea writes are checked by the test of 00c27ea0), and the 16 extra bytes |
| 00c28290 | spare area made and inserted, links; 16 spare bytes become padding | the same through the arguments of CreateArea, and 32 spare bytes, exactly one header |
| 00c282e0 | both neighbours free, only the next, none | the same, and no neighbours at all |
| 00c287e0 and funclets 012134a0 012134ab 012134b9 | buffer, name and handle table released once each | the same, their order, the freed block, the handler table, and a pool without a handle table |
| 00c28ae0 and funclet 012134e3 | size 0x454, zeroed words, 256 lists cleared once, handler pointer, handle table, first handle -1, name, four defaults, no string destroyed | the same, and two words that the constructor does not set |
| 00c29ca0 | three pointers cleared | the same, the freed block, and an empty vector |

One check has no counterpart: HEAD's test of 00c28ae0 counted calls of `reserve(0)` on a stand-in vector class (none expected). That class is gone; the new test aborts if the vector's `_Xlen` is called.
The other tests are unchanged; all pass against the new objects.

| address | verdict | name | evidence |
|---|---|---|---|
| 0x00C08880 | caller | `??0CString@@QAE@XZ` | its name stays; the function now comes from the inline constructor of engine/CString.h, a pick-any function as in MFC, because the pool constructor 0x00C28AE0 holds the same copy |
| 0x00C222D0 | caller | `??0CSoundEventSet@@QAE@JJJ@Z` | constructor of the event set: builds the pool member and calls Initialise 0x00C28240 by its new name; the row-local model of the pool goes |
| 0x00C22520 | caller | `??1CSoundEventSet@@QAE@XZ` | destructor of the event set: destroys the pool member by its new name |
| 0x00C27E60 | descriptive | `?ReleaseBuffer@PKCHandleBasedMemoryPool@@QAEXXZ` | frees the unaligned buffer and clears the sizes; called by Initialise 0x00C28240 and the destructor 0x00C287E0; no PDB has the function |
| 0x00C27EA0 | descriptive | `?CreateArea@PKCHandleBasedMemoryPool@@QAEPAUCHeader@@PAXKPAU2@1@Z` | CreateArea in Ego_r.pdb's CHandleBasedMemoryPool, whose libpk copy (class table 0x012B4098) this is; callers Initialise 0x00C28240, ResizeArea 0x00C28290 and the landed Defragment 0x00C28400, which spells it so |
| 0x00C27EF0 | caller | `?InsertFreeArea_00c27ef0@PKCHandleBasedMemoryPool@@QAEXPAUCHeader@@@Z` | keeps its landed name; the row takes the shared class |
| 0x00C27F50 | descriptive | `?RemoveFreeArea@PKCHandleBasedMemoryPool@@QAEXPAUCHeader@@@Z` | RemoveFreeArea in Ego_r.pdb's CHandleBasedMemoryPool, whose libpk copy (class table 0x012B4098) this is; unlinks one area header from its free list; the landed caller 0x00C286F0 spells it so |
| 0x00C27F80 | descriptive | `?CombineAreas@PKCHandleBasedMemoryPool@@QAEPAUCHeader@@PAU2@0@Z` | CombineAreas in Ego_r.pdb's CHandleBasedMemoryPool, whose libpk copy (class table 0x012B4098) this is; merges two adjacent free areas; called by CombineAdjacentAreas 0x00C282E0 |
| 0x00C27FD0 | descriptive | `?FindFreeArea@PKCHandleBasedMemoryPool@@QAEPAUCHeader@@J@Z` | FindFreeArea in Ego_r.pdb's CHandleBasedMemoryPool, whose libpk copy (class table 0x012B4098) this is; best fit over the free lists; the landed caller 0x00C28B80 spells it so |
| 0x00C28200 | caller | `?ClearFreeLists@PKCHandleBasedMemoryPool@@QAEXXZ` | ClearFreeLists in Ego_r.pdb's CHandleBasedMemoryPool, whose libpk copy (class table 0x012B4098) this is; clears the 256 list heads; the landed constructor 0x00C28AE0 calls it |
| 0x00C28240 | descriptive | `?Initialise@PKCHandleBasedMemoryPool@@QAEXKJ@Z` | Initialise in Ego_r.pdb's CHandleBasedMemoryPool, whose libpk copy (class table 0x012B4098) this is; drops the old buffer, allocates the pool and makes it one free area; called by the event set 0x00C222D0 |
| 0x00C28290 | descriptive | `?ResizeArea@PKCHandleBasedMemoryPool@@QAEXPAUCHeader@@J@Z` | ResizeArea in Ego_r.pdb's CHandleBasedMemoryPool, whose libpk copy (class table 0x012B4098) this is; shrinks an area; the landed callers 0x00C28580 and 0x00C28B80 spell it so; replaces the generated link-only name |
| 0x00C282E0 | descriptive | `?CombineAdjacentAreas@PKCHandleBasedMemoryPool@@QAEPAUCHeader@@PAU2@@Z` | CombineAdjacentAreas in Ego_r.pdb's CHandleBasedMemoryPool, whose libpk copy (class table 0x012B4098) this is; merges a free area with its free neighbours; the landed callers 0x00C28690, 0x00C286F0 and 0x00C28870 spell it so |
| 0x00C28400 | caller | `?Defragment@PKCHandleBasedMemoryPool@@QAEXXZ` | keeps its landed name; the row takes the shared class |
| 0x00C286F0 | caller | `?GrowFreeArea@PKCHandleBasedMemoryPool@@QAEHAAPAUCHeader@@@Z` | keeps its landed name; calls FindFreeArea with long, as the other caller 0x00C28B80 does |
| 0x00C287E0 | descriptive | `??1PKCHandleBasedMemoryPool@@QAE@XZ` | stores the class table 0x012B4098, as the landed constructor 0x00C28AE0 does, and destroys the same members; called by ~CSoundEventSet 0x00C22520 |
| 0x00C28AE0 | caller | `??0PKCHandleBasedMemoryPool@@QAE@XZ` | keeps its landed name; the row takes the shared class; its handler table 0x012B37FC takes the landed name PKCFailedAllocationHandler |
| 0x00C29CA0 | descriptive | `??1?$vector@VCHandleInfo@PKCHandleBasedMemoryPool@@V?$allocator@VCHandleInfo@PKCHandleBasedMemoryPool@@@std@@@std@@QAE@XZ` | destructor of the pool's handle table at +0x43C (VC7.1 library vector); only reference is the unwind funclet 0x012134AB of the pool destructor 0x00C287E0 |

**Copies.** Every draft object was checked for pick-any copies that differ from their retail home, with the corrected check (pk.sh from 2026-12-22 02:40 UTC on, which names the row's own function): 18 rows, none new.

**Callers left behind.** lostcall.py (census of HEAD plus bindnow.py on the present texts) looked for callers outside the kit that still use a name a row of the kit drops: one hit, the funclet 0x012134AB, which only includes the source of 0x00C287E0 and is in this kit (its call takes the new name with the parent). None outside the kit.

## Landing
- Queue subject: `land: libpk's own memory pool class takes one shared header and one name per function, 16 tracker moves (kit NE3_POOL_2)`
- Body: `libpk's memory pool on one shared header; its functions take the names of the engine twin, one name per address.`
