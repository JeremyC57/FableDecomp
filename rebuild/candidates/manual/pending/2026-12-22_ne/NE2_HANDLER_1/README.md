# NE2_HANDLER_1: the sound event pool's failure handler and its base class

11 rows edited, 6 tracker moves. Three spellings of one class (`CPanelFailedAllocationHandler`, `CSoundEventFailedAllocationHandler`, `CVtable_012b3850`) become the landed one,
`CPanelFailedAllocationHandler`. The destructor and the deleting destructor of its base class, `PKCFailedAllocationHandler` (vftable 0x012B37FC), leave
their stand-ins too. All names here are descriptive: libpk has no PDB and no RTTI.

**They are one class.** 0x00C22100 builds the handler on the stack with the constructor 0x00C22060. That constructor stores vftable 0x012B3850. Its slot 1 is 0x00C22080, the landed
`CPanelFailedAllocationHandler` member; its slot 0 is the deleting destructor 0x00C22E30, which calls 0x00C22790. The unwind funclet 0x01212B26 of 0x00C22100 calls 0x00C22790 for the same object.

| address | was | name |
|---|---|---|
| 0x00C22060 | `??0CVtable_012b3850@@QAE@PAX0@Z` | `??0CPanelFailedAllocationHandler@@QAE@PAUCSoundEventManager@@J@Z` |
| 0x00C22080 | `?OnAllocationFailed@CPanelFailedAllocationHandler@@UAEJJ@Z` | `?HandleFailedAllocation@CPanelFailedAllocationHandler@@UAEHJ@Z` |
| 0x00C22790 | `??1T@@QAE@XZ` | `??1CPanelFailedAllocationHandler@@UAE@XZ` |
| 0x00C22E30 | CLandscapeBackgroundPatch vector deleting destructor | `??_GCPanelFailedAllocationHandler@@UAEPAXI@Z` |
| 0x00C21D90 | `?HandleFailure@PKCFailedAllocationHandler@@UAEHJ@Z` | `?HandleFailedAllocation@PKCFailedAllocationHandler@@UAEHJ@Z` |
| 0x00C21D80 | `??1T@@QAE@XZ` | `??1PKCFailedAllocationHandler@@UAE@XZ` |
| 0x00C21DC0 | `??_GCVtable_012b37fc@@UAEPAXI@Z` | `??_GPKCFailedAllocationHandler@@UAEPAXI@Z` |
| 0x012B3850 | `??_7CVtable_012b3850@@6B@` | `??_7CPanelFailedAllocationHandler@@6B@` |

**Slot 1.** The base class said `HandleFailure`, the derived one `OnAllocationFailed`; with two names the derived function would be a third slot. Both now have the name that Ego_r.pdb and
FableWin.pdb give the slot in the engine twin (`HandleFailedAllocation`; CHandleBasedMemoryPool's FailureHandler is a CFailedAllocationHandler). The signature stays `int (long)`: the libpk caller
0x00C28C20 passes a signed size and tests a full register. The two engine rows 0x00A03180 and 0x00A02220 spelled their slot `HandleFailure` too; they now take the PDB class
(`bool HandleFailedAllocation(unsigned long)`) from engine/CFailedAllocationHandler.h, and their objects are equal. 0x00C28C20 only changes that name.

**Slots.** 0x012B3850: slot 0 0x00C22E30, slot 1 0x00C22080. 0x012B37FC (base): slot 0 0x00C21DC0, slot 1 0x00C21D90. Both have two slots; the next tables, 0x012B3858 and 0x012B3804, start right
behind them (each is stored by a landed row of its own).

**/EHsc for 0x00C22060, 0x00C22790, 0x00C22E30, 0x00C21D80 and 0x00C21DC0** (CATALOG_EDITS.tsv). The class has no destructor of its own, so VC7.1 makes one:

| | deleting destructor | destructor | 0x00C22100, normal path |
|---|---|---|---|
| retail | 30 bytes, calls 0x00C22790 | 7 bytes | no destructor call |
| with /EHsc | 30 bytes, calls it: equal | 7 bytes: equal | no call: equal |
| without | 31 bytes, expanded inline: differs | 7 bytes | (built with /EHsc already) |

The five rows are one unit: the constructor's source emits the other four, which include it (Option S). The base class's own deleting destructor has the empty destructor expanded in
place at either setting (31 bytes, as retail 0x00C21DC0); its destructor 0x00C21D80 is emitted as a function only with /EHsc.

**Comparison.** 243 landed rows reach the header libpk/PKCHandleBasedMemoryPool.h through their source or test, most of them by CSoundEventManager.h. The build compares every one: 231 read the
same text as before, and the objects of 0x00C28220, 0x00C29CD0 and 0x00C29CE0, which use the changed base class, are equal without any rename. Per edited row:

| row | object | added | gone |
|---|---|---|---|
| 0x00A02220, 0x00A03180, 0x00C28C20 | whole object equal, no renamed symbol | none | none |
| 0x00C21D90, 0x00C22080 | whole object equal apart from the renamed symbol | none | none |
| 0x00C22100, 0x01212B26 | own function equal; slot 1 of the object's copy of the base table was `__purecall` and is now 0x00C21D90, as in retail; all else equal under the renames | none | none |
| 0x00C22060 | own function equal | EQ 0x00C22E30, EQ 0x00C22790, EQ 0x00C21DC0, EQ 0x00C21D80, 1 unreached copy | none |
| 0x00C22790 | own function equal | EQ 0x00C22060, EQ 0x00C22E30, EQ 0x00C21DC0, EQ 0x00C21D80, 1 unreached copy | `?Method@T@@UAEXXZ` |
| 0x00C22E30 | own function equal | EQ 0x00C22060, EQ 0x00C22790, EQ 0x00C21DC0, EQ 0x00C21D80, 1 unreached copy | none |
| 0x00C21D80 | own function equal | EQ 0x00C22060, EQ 0x00C22E30, EQ 0x00C22790, EQ 0x00C21DC0, 1 unreached copy | `?Method@T@@UAEXXZ` |
| 0x00C21DC0 | own function equal | EQ 0x00C22060, EQ 0x00C22E30, EQ 0x00C22790, EQ 0x00C21D80 | the helper `MakeOne` and `??1CVtable_012b37fc` |

The unreached copy is `??0PKCFailedAllocationHandler@@QAE@XZ`, an inline member left over after inlining.

**Left for later.** 0x00C28AE0 and 0x00C287E0, the pool's constructor and destructor, still spell the base table with classes of their own; they need the pool's shared class and follow in a kit
of their own. 0x00C22080 still calls its callees with the type name `CPanel*`, as the table binds them.

**Tests.** The tests of 0x00C21D80, 0x00C21DC0, 0x00C22060, 0x00C22080, 0x00C22100, 0x00C22790, 0x00C22E30 and 0x01212B26 now compile the row's own source in; before, they tested a copy of the code, and those of
0x00C21D80 and 0x00C22790 tested nothing. The checks are kept and some are added. The tests of 0x00C28C20, 0x00A03180 and 0x00A02220 only change the slot's name.

## Landing
- Queue subject: `land: the sound event pool's failure handler is one class, CPanelFailedAllocationHandler, and slot 1 takes the engine twin's name, 11 rows, 6 tracker moves (NE kit NE2_HANDLER_1)`
- Body: `Its constructor and the destructors of both classes share one unit built with /EHsc, the only setting that gives retail's destructor call.`
