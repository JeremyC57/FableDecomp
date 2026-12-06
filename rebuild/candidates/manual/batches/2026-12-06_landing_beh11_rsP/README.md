# Landing BEH11 (2026-12-06): the R522-7 header ports (rsP, rsQ) and CanAllocateClassInfo (rsT), 20 rows

| record | rows | kind |
|---|---|---|
| `..._beh11_rsP` | 0x0094C7B0 GameMaster::OnActivate, 0x0096F490 PodiumEmoteNeutral::InitLeaf, 0x00938ED0 MinionSitAtHome::IsStateGroupStillValid (the made-up `v00` is gone), Allocs 0x00902E3B / 0x009021F9 repointed | ports onto three new headers; closes T3 `beh9rs1-R522-7` (the rs1 correction) |
| `..._beh11_rsQ` | 0x00902134, 0x00917110 (+2 table deletes), 0x009174D0, 0x008FDB67, 0x00917AD0, 0x00919000, 0x00919020, 0x00946650, 0x00946670, 0x0096C870, 0x0096CB20, 0x009425E0 | rename + port (new CAIStateGroup_Clean.h / _EatAtTable.h; add-only opt-ins in ThrowLogsOnFire, CleanHouse, EatAtHome, GazeAtWork, WorkAtSchool); closes four nf324 own-port lines |
| `..._beh11_rsT` | 0x00A36F70 `?CanAllocateClassInfo@CClassFactory@@QBE_N_N@Z` + binders 0x004C7380 / 0x004CA1D0 (table `replace`, relabel) | rename + port onto CClassFactory.h (`_CANALLOCATECLASSINFO`) |

Coordinator checks: land_check pre (PASS x3 at HEAD 0078ee824e), land (20 landed, 0 held), post: pk 0 NEQ outside RN564-2 (rsP's two
debt lines are identical in HEAD's objects), rename stage OK on rsT's two binders, tracker over the round exactly the 13 expected moves
(agree_pdb 33,425). Headers: no line removed from an existing header; the changed headers' 148 landed includers preprocess identically
except 3 that differ by blank lines only (the GetName rows 0x008FDB42 / 0x008FE5CA / 0x008FDADA), which were regraded with the headers
installed: RELOCATION_MATCH PASS, as before. Each T3 line closed here names its own row in column 2 and is that address's only mention
(T3_CLOSED.tsv).
Table: rsP slot reader 21 of 25 lines applied; the other 4 are `??_E` at four free deleting-destructor stand-ins (queued `PRIORITY beh11` as
`??_G` respells). rsQ: 0x00917110 now calls 0x00917050 / 0x009170B0 by their PDB names, which those rows (landed under the made-up
`GetPLogPile` / `GetPBonfire`) do not yet define: the two hand lines are applied (R495-2: a binding a landed object has gets its line even
when it raises a split's spelling count), and the two respells are queued.

## Rulings on RULINGS_NEEDED.tsv
1. **New headers** for classes the generator never emitted: accepted when built from the PDB (Ego_r layout, PDB spellings, size assert,
   evidence lines), as these five are; 1,863 landed engine headers are hand-written. Other landed rows that still declare these classes
   locally are follow-up ports (census in AGENT_NOTES.md).
2. **Repointing the two landed Allocs** onto the new headers: accepted (objects ALL_EQ; that is the port).
3. **0x00970610 / 0x0095B280:** the full port of their local CAIBrain / CWorld / CThing models is required; they stay held.
4. **rsT's 0x004CA1D0:** its local `CThing` model is unchanged and grades HEADER_POLICY under strict headers both before and after, so it
   lands as not worse (RN-DEF3-3); the CThing unit (CThing.h opt-in) removes it.
