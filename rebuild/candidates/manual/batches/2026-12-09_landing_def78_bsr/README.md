# Landing def78_bsr (2026-12-09, account A, agent DEF78): the four propagated BoughtSomething rows (F-DEF77-2)

Four rows carried the propagated label `CAIStateGroup_BuyFromSeller::BoughtSomething` (no PDB) on unrelated addresses, like 0x00B86A10.
Bytes unchanged; the four selves now pass strict (none did at HEAD).
- 0x0047CFEE -> `CWorld::SetAsStarting3DRendering` (one PDB: FableWin; Ego_r inlines it; used as proven per the one-PDB rule).
- 0x006BF7B0 -> `CTCBuyableHouse::ForceCheckIfWeNeedToCreateAnything` (two PDBs).
- 0x007E5950 -> `CTCLifeTimer::SetLifeTimeInSeconds` (two PDBs).
- 0x007F2100 -> `CTCLightningOrb::SetLifeTime` (two PDBs).
- Binder 0x0074E560 (self unchanged): its CTCLifeTimer model calls SetLifeTimeInSeconds and uses the Ego_r member names; test follows.
- Headers: engine/CWorld.h and engine/CTCBuyableHouse.h, one add-only default-off declaration each. ppid: one includer (0x00839420) differs
  only by the `__FILE__` path of the overlay copy; it reads the same once the path is normalised (PPIDNORM.txt).
- Table: 1 delete + 1 add (0x007E5950's binder spelling). Catalog labels respelled (relabel.tsv).
- Tracker: all four -> agree_pdb.
- Pick-any note: 10 landed sources emit inline copies of `SetAsStarting3DRendering`; 9 equal retail 0x0047CFEE, the one in 0x004A3740's TU
  is 12 bytes different and unreferenced (retail has no reference to 0x0047CFEE).
