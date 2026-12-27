# 0x00415E50, CNetworkServer::CNetworkServer(): a form that works, held back by the alignment rule

The landed row has a local class with one virtual function; the class table 0x0122ED30 has two slots. The source here (00415e50.cpp) cures that, with engine/CNetworkServer.h and no new switch. It is not landed: the section of the constructor goes from alignment 16 to 1, and size_stretch.py says NO. Account A keeps the rule, so the row stays as at HEAD, with its `inline_depth(0)`.

**Not done:** no test, no kit, no link. The figures are of single compiles against tree 4b37a93047.

## Six forms

All use engine/CNetworkServer.h (constructor written by the compiler) and a never-called helper `new CNetworkServer`. V = `FABLE_RETAIL_CINITBASECLASS_VALIDATE`, an existing switch of engine/CInitBaseClass.h. In all six the own function has 18 bytes, equal, pick-any. ??_G is the deleting destructor, home 0x00415E67, 28 bytes.

| # | Form | Slots right | ??_G | Alignment of the constructor | Functions written |
|---|---|---|---|---|---|
| 1 | helper, no pragma | 1 of 2 | 30 bytes, differs | 16 | constructor, ??_G, helper |
| 2 | helper in `optimize("s")` | 1 of 2 | equal | 1 | the same three |
| 3 | header and helper in `optimize("s")` | 1 of 2 | equal | 1 | the same three |
| 4 | as 1, with V | 2 of 2 | 30 bytes, differs | 16 | the same three |
| **5** | **as 2, with V (the source here)** | **2 of 2** | **equal** | **1** | **the same three** |
| 6 | a copying helper in `optimize("s")` first, then the helper of 1, with V | 2 of 2 | equal | 16 | also the copy constructors of CNetworkServer, CInitBaseClass and CBaseClass and the deleting destructors of the two bases; those two are used and differ from their homes (0x0099A490, 0x004371F0) |

The class table is used, so a wrong ??_G in it does not pass: 4 is out. 6 keeps alignment 16 but brings two wrong used copies.

## Fable.exe

Addresses from 0x00415DD0 on, read in the disassembly:

- 0x00415DD0, `CDefString::operator CCharString`, ends at 0x00415DE8. Filler up to 0x00415DEF. Two short functions at 0x00415DF0 and 0x00415E00 follow, each with filler up to the next multiple of 16: this part is compiled for speed.
- 0x00415E10 is a function of 7 bytes (not in functions.tsv). It ends at 0x00415E16. **No filler follows:** 0x00415E17 starts directly behind it.
- 0x00415E17, copy constructor of `CMainGameComponentInit`, ends at 0x00415E4F.
- **0x00415E50, this constructor**, ends at 0x00415E61. No filler on either side.
- 0x00415E62, a jump to the destructor of CInitBaseClass; by its place and the PDB order `CNetworkServer::~CNetworkServer`. Ends at 0x00415E66.
- 0x00415E67, `CNetworkServer` deleting destructor, ends at 0x00415E82. It leaves its argument with `pop ecx`, the size-compiled form.
- 0x00415E83, 0x00415E84, 0x00415E85: three more starts without filler.

Four starts near it that are no multiple of 16 (0x00415E17, 0x00415E62, 0x00415E67, 0x00415E83) prove alignment 1 for themselves. 0x00415E50 is a multiple of 16, so its address alone proves nothing.

## The object in the PDB

FableWin.pdb, module `debug\main_game_component.obj`, 342 functions, in this order: 20 `CMainGameComponentInit::CMainGameComponentInit`, 21 `CNetworkClient` deleting destructor, 22 `CNetworkServer::CNetworkServer`, 23 `CNetworkServer::~CNetworkServer`, 24 `CFrameRateSmoother` deleting destructor, 25 `CNetworkServer` deleting destructor, 26 `CMainGameComponent::OnPostDeviceReset`, 27 `CMainGameComponent::OnPreDeviceReset`. Fable.exe has 20, 22, 23, 25 and 27 at 0x00415E17, 0x00415E50, 0x00415E62, 0x00415E67 and 0x00415E83, in the same order. So the four functions 0x00415E17 to 0x00415E67 stand in one object, and its size-compiled run begins at 0x00415E17 or just before.

Section alignment in the PDBs: constructor 1 in FableWin.pdb, not in Ego_r.pdb; destructor 1 in FableWin.pdb, not in Ego_r.pdb; deleting destructor 1 in both. FableWin.pdb belongs to a debug build, so this supports the reading and does not prove it for Fable.exe.

## The check

`size_stretch.py check`: NO. No filler byte before the function; 1 start of alignment 1 below it, down to 0x00415E17, and 10 above it, up to 0x00416047 (10 on each side needed); the row is not in size_stretch.tsv. The run is short below because the size-compiled run begins there.
