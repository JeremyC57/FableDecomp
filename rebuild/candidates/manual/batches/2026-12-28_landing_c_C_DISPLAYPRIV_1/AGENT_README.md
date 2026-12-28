# C_DISPLAYPRIV_1: CDisplayManager::InitVirtualPixels is private, as in the three PDBs

Account C kit, made on C's second machine. 4 rows, 4 new tests, 1 shared header with a switch that is off by default. No own function changes a byte. Built with VC7.1 RTM (cl 13.10.3077) at f531a6f0bd, gated at 92404b5764.

**On top: what needs reading**

- **One access letter.** 0x009BE980 was `?InitVirtualPixels@CDisplayManager@@QAEXXZ` (public). Ego_r.pdb, FableWin.pdb and Ego_d.pdb all have `?InitVirtualPixels@CDisplayManager@@AAEXXZ` (private). The home and all three landed callers change together.
- **0x009BE980 leaves its own small class** and stands on engine/CDisplayManager.h now. The other three rows only define the new switch.
- **No home changes its selection, no copy is called wrong, no noinline switch is new.**
- **The kit corrects a name and tests; it cures no fault in behaviour.**

## 1. What changes, and why

| Row | What | Change |
|---|---|---|
| 0x009BE980 | `CDisplayManager::InitVirtualPixels` | its own name; shared class |
| 0x009BF160 | `CDisplayManager::SetRenderTarget` | the name it calls |
| 0x009BF220 | `CDisplayManager::SetRenderTargetAsBackScreen` | the name it calls |
| 0x009C0E50 | `CDisplayManager::Init` | the name it calls |

- **engine/CDisplayManager.h:** the nested switch `FABLE_RETAIL_CDISPLAYMANAGER_INITVIRTUALPIXELS_PRIVATE` puts the same declaration under `private:`. The old switch `FABLE_RETAIL_CDISPLAYMANAGER_INITVIRTUALPIXELS` alone still declares it public; after this kit no row uses it alone.

## 2. Evidence

- **Callers:** Fable.exe has four direct calls of 0x009BE980, no jump to it and no stored address: 0x009BF1A6 in 0x009BF160, 0x009BF260 in 0x009BF220, 0x009C1035 in 0x009C0E50, and 0x009BEA21 in 0x009BEA10, `?SetVirtualCoordsAsResolutionIndependant@CDisplayManager@@QAEX_N@Z` in Ego_r.pdb (136 bytes), which has no row and is left for later. All four are members of the class, so a private function fits.
- **Before the build:** own functions equal in 4 of 4 rows (130, 189, 168 and 500 bytes). Strong-definition check 0 clashes; clash check 0 pairs; 0 new local class models.
- **With the new switch off, the header changes no reader:** the preprocessed text of all 252 rows that read it is the same as at HEAD.
- **Used copies that differ** (uc_count.py): 0 in total, 0 of them new; the same on the built objects.
- **LEAFHOME_COPIES.tsv:** none of the 4 rows stands there.
- **On the built objects:** access letters of every name in the objects against the PDBs (access_def.py): objects 4 of 4 missing none | names with another letter 0. The used copies are the same as above.
- **Tests.** Each row has a new test that runs the row's own function from the row's object; none links without it. They check every call in its order, the values that are written and every byte that must stay. The test of 0x009C0E50 is the landed one with the new name. No test outside the kit takes in one of its files (testinc.py: 0).
- **Control:** 62 errors, one at a time, in the own functions of the rows: jumps turned round, members and numbers moved. The tests notice all of them.

## 3. Counts by list entry

- 1 home gets its proven name; 3 rows call it by that name now.

## 4. Open work, and not checked

- **0x009BEA10 `SetVirtualCoordsAsResolutionIndependant`** has no row.
- The names of the two globals at 0x013CA800 and 0x013CA808 stay as they were at HEAD (descriptive).
- The order of functions in a linked image was not checked.

## Used copies that call a name without a home (NONAME, `usedcopies.py`)

None in the rows of this kit.

## Copies that differ from their landed function at HEAD already

None in the rows of this kit.

## Landing
- Order pairs: none needed.
- Queue subject: `land: CDisplayManager::InitVirtualPixels is private, as in the three PDBs (C_DISPLAYPRIV_1)`
- Body: `The home and its three landed callers change together. No own function changes a byte.`
