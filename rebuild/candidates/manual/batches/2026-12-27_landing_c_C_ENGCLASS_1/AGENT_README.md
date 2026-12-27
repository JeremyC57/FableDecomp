# C_ENGCLASS_1: whole class tables for a memory file, a camera force model, a particle parameter, an AI state group and switchable navigation

Account C kit, made on C's second machine. 7 rows, 7 new tests, one new header and two shared headers with declarations behind switches that are off by default. No own function changes a byte, no compiler flag changes. Built with VC7.1 RTM (cl 13.10.3077) at 10fda43a34, gated at cdf1ba1de3.

**On top: what needs reading**

- **Changes its selection, strong to pick-any:** 0x004D483F, the constructor of `CTCSwitchableNavigation` (`HOME_CHANGE.tsv`; MAY list of A; taken from ED1). It is written in the class now. In FableWin.pdb tc_register.obj has it (function 1346) between `Alloc` and `StatGetClassTypeName` (1344, 1345) and `GetInterfaceType`, `GetClassTypeName` and the deleting destructor (1347, 1349, 1350); tc_switchable_navigation.obj has six functions, the destructor among them and no constructor. Fable.exe has the same order: 0x004D483F, 0x004D485B, 0x004D485F, 0x004D486F stand together, 0x007876D0 far away.
- **Two more rows are pick-any under their new names:** 0x00B0F310, a member of a class template, and 0x004D486F, a deleting destructor that the compiler writes.
- **Three rows get their PDB names:**
  - 0x00B0F310: `??0?$CParticleUpdateParamDesc@KK@NParticleEngine@@QAE@PAV?$CParticleUpdateParamCallback@KK@1@K@Z` (FableWin.pdb, Ego_d.pdb); its line in descriptive_names.tsv goes away. No other landed row uses the old name.
  - 0x00850410: `CPhysicsForceModelBase` in the namespace `NCameraModes` (Ego_r.pdb, FableWin.pdb). Its caller 0x00850580 has this name already; no other landed row uses the old one.
  - 0x004D486F: `??_GCTCSwitchableNavigation@@UAEPAXI@Z` (FableWin.pdb) for a free function with a made-up name. No other landed row uses the old name.
- **0x004D486F becomes a thin row** of 0x004D483F (Option S): it had a hand-written body.
- **Never-called helpers** in an unnamed namespace, marked "Fidelity: scaffolding, not retail", in 0x004D483F and 0x007876D0, with no pragma but `optimize("s")`. The first makes the unit write its own pick-any function. In 0x007876D0 the helper is the first user of the class table: VC7.1 gives the copy of the deleting destructor the mode of that first user, and the home 0x004D486F is compiled for size. Without the helper the copy, which the class table uses, has 30 bytes for 28. Forms without a helper that were tried in 0x007876D0, each with 30: `auto_inline(off)` round the destructor; `optimize("s")` behind the destructor, round the header, and before and after; `inline_depth(0)`.
- **0x00B0F310 needs no helper:** an explicit instantiation of the one constructor writes it, pick-any. Besides it the unit writes only the deleting destructor of the same class (home 0x006E1AD0).
- **Open from before the kit: 0x009E9900 has two names.** Its home has the `vector<unsigned char>` spelling in self_symbols.tsv (`??$__copy@PBEV?$back_insert_iterator@V?$vector@E@std@@@std@@H@std@@...`). This kit (0x009E99C0) and the landed 0x009E9760 call it by the `CArray<unsigned char>` spelling (`??$__copy@PBEV?$back_insert_iterator@V?$CArray@E@@@std@@H@std@@...`), which stands in reloc_bindings.tsv already. The bytes are the same. No PDB has either `__copy` name: the PDB builds use another standard library, which has no `__copy`. All three PDBs have its counterpart `_Copy_impl` with `back_insert_iterator<CArray<unsigned char>>`, and none has a name with `back_insert_iterator<vector<unsigned char>>`. That speaks for the CArray spelling. The PDBs belong to other builds and show nothing for the address 0x009E9900 itself.
- **`optimize("s")`** stands in 0x004D483F as at HEAD. In 0x007876D0 the pragma is new in the row, as is the helper. It stands round the header of the class and the helper, and only serves the constructor and the copy of the deleting destructor, which Fable.exe has from the size-optimised tc_register.obj. `optimize("", on)` restores the state of the row before the destructor: the row's own function is compiled as before.
- **`// Leaf:` lines written:** new in 0x004D486F 0x009E99C0 0x00B0F310; name changed or made full in 0x007876D0 0x00850410.
- **The kit corrects tables, names and copies; it cures no fault in behaviour.**

## 1. What changes, and why

| Row | At HEAD | Now |
|---|---|---|
| 0x009E99C0, copy constructor of `CMemoryFile` | local class, 1 of 16 functions; local string, array and `__copy` | engine/CMemoryFile.h, `std::copy` and `back_inserter` of stlport/fable_containers.h |
| 0x00B0F310, constructor of `CParticleUpdateParamDesc<unsigned long, unsigned long>` | a class that is not in the game, with an invented base and 2 functions; the table 0x0125FEE4 has 1 | engine/CPSCBase.h |
| 0x00850410, constructor of `CPhysicsForceModelBase` | local class, 1 of 8 functions | engine/NCameraModes_CPhysicsForceModelBase.h |
| 0x00900241, constructor of `CAIStateGroup_MinionHawkingFromStall` | local class, 1 of 14 functions, and the same for its base | engine/CAIStateGroup_MinionHawkingFromStall.h, new |
| 0x004D483F, 0x004D486F, constructor and deleting destructor of `CTCSwitchableNavigation` | local class; the deleting destructor as a free function | engine/CTCSwitchableNavigation.h; thin row |
| 0x007876D0, its destructor | local classes, 2 of 28 functions | engine/CTCSwitchableNavigation.h, CNavigatorManager.h, CWorld.h, CThing.h |

- **engine/CAIStateGroup_MinionHawkingFromStall.h** (new): layout from Ego_r.pdb, names and access from Ego_r.pdb and FableWin.pdb, in the form of CAIStateGroup_SellToBuyer.h.
- **engine/CTCSwitchableNavigation.h**: constructor, destructor and five overrides behind `FABLE_RETAIL_VT_CTCSWITCHABLENAVIGATION`. The size check keeps its number.
- **engine/CNavigatorManager.h**: `IsNavigationMapActivated` and `SetSwitchableNodesAsBlocked` behind `FABLE_RETAIL_CNAVIGATORMANAGER_SWITCHABLENODES` (both PDBs), declarations only.
- With the switches off, the 61 rows that see CNavigatorManager.h and the 2 that see CTCSwitchableNavigation.h have the same text after the preprocessor as at HEAD.
- 0x0090027F, the thin row of 0x00900241, takes the new text through its include; its own function stays equal and its source does not change.

## 2. Evidence

- **Before the build, on 4b37a93047:** own functions equal in 7 of 7 rows. 10 class tables, 154 slots, every one right by name. Calls and data targets of 31 functions compared with their homes: no wrong name. Strong-definition check: 0 clashes; 6 landed objects outside the kit hold copies of the renamed functions, all equal. The kit adds no class model to a row (local_models.py: 0 new).
- **Used copies** (uc_count.py): none differs from its home. At HEAD three did: `__copy` (home 0x009E9900) in 0x009E99C0, slot 0 of the class table in 0x00850410 (an empty function for 0x008FA660), and slot 1 in 0x007876D0 (the destructor for 0x00686960).
- **On the built objects:** access letters of every name in the objects against the PDBs (access_def.py): objects 7 of 7 missing none | names with another letter 0. The used copies are the same as above.
- **Tests.** Every row has a new test that runs the row's own function from the row's object, on memory filled with a known byte: every field, the bytes that stay unset, the order of the base and the members, the own functions called through the class table, and the deleting destructor with four values of the flag. The memory file is copied with no byte, one byte and 300. The destructor 0x007876D0 runs with the navigation map active and not, called by its name and through slot 0. Functions of a table that a test must not reach end it with a failure. No test reads freed memory; each passes with freed blocks filled with 0xDD.
- **Control:** five of the seven functions have no conditional jump. The two jumps of the others were turned round, one at a time; the tests notice both.

## 3. Counts by list entry

- **Seven rows have their class tables right**: every slot name right, and no copy that a slot uses, or that such a function calls, differs from its home.

## 4. Not checked, and left out

- The other rows of these classes that still have a class of their own (for example 0x00900269, 0x0094BAD0 and 0x004D877C) are not in the kit.
- The order of functions in a linked image.

## Used copies that call a name without a home (NONAME, `usedcopies.py`)

None in the rows of this kit.

## Copies that differ from their landed function at HEAD already

None in the rows of this kit.

## Landing
- Queue subject: `land: whole class tables for seven engine rows, three of them with their real names (C_ENGCLASS_1)`
- Body: `The local classes of these rows declared 1 or 2 of their virtual functions; they use the shared headers now. The deleting destructor of CTCSwitchableNavigation comes from the compiler.`
