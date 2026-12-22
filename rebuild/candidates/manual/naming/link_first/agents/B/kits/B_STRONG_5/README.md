# B_STRONG_5: ten caller groups call the shared STLport, thing-search and engine classes by their real names

Account B link-first kit (sources B5, build B6, strong-copy rows, wave 2: needs the header kit B_STRONG_HDR_1, landed at 972b201f03). Built with `respell_batch.py prep / build --headers`
(hand row edits; `logs/B_STRONG_5.tsv`, `logs/edits.patch`). Built at bcbf7b4e7f. Gated at 15f431933c.

**Problem.** The callers below defined their own strong stand-in of a landed function, or declared it under a made-up name, so a link kept the stand-in or left the name unresolved.

**Fix (24 rows, no shared header edited).** Each group stands alone; any can be dropped without the others.

| Group | Home | Edited rows | What the callers now call |
|---|---|---|---|
| DEEDFIND | 0x006C77E0 (edited) | 0x006C5920, 0x006C59A0, 0x006C59E0 | map<long, COpinionDeed*>::find |
| EXITRANGE | 0x007E9AE0 | 0x007E9360, 0x007E93C0, 0x007E9410 | map<CThing*, float>::equal_range on CTCAvoidRegionExit::DistMap |
| LEAFHOUSE | 0x004AD780 (edited) | 0x004A0370 | CThingSearchTools::GetAllLeafThings<const CThingBuilding, ...> |
| MAPCHUNK | 0x00AC0E50, 0x00AC0EE0 (both edited) | 0x00AC1160 | C3DMeshFileMaterialChunk::FindFirstMap, FindNextMap |
| MARKERFIND | 0x0082C720 (edited) | 0x0082A340 | std::__find_if over list<CMiniMapDisplay::CMarkerInfo> |
| SUITFIND | 0x005BA986 (edited) | 0x005B413D | map<EClothingSuitPart, long>::_M_find |
| CREATUREMODE | 0x007421C0 (edited) | 0x0073ACC0 | list<CCountedPointer<CTCCreatureModeManager::CModeBase> >::push_front |
| THINGSEARCH_0048d400 | 0x0048D400, 0x0066FA50 (edited) | 0x004887C0 | CThingSearchTools::GetAllThings<...>, CTCCoopSpirit::SetMasterPlayer |
| THINGSEARCH_009650c0 | 0x009650C0 (edited) | 0x00965210 | CThingSearchTools::GetPBestThing<...> |
| VEC3DPAIR | 0x006E1C10, 0x006E1D80 (edited) | 0x006E2000 | __copy_ptrs and __uninitialized_copy over pair<unsigned long, C3DVector> |

**Selves that change** (`RENAMED.tsv`).
- 0x007E9360 OnSetInLimbo and 0x007E9410 OnKill of CTCAvoidRegionExit become virtual (QAE to UAE), 0x00AC1160 becomes C3DMeshFileMaterialChunk::GetMap: exact spellings in Ego_r.pdb and FableWin.pdb.
- 0x0073ACC0 CTCCreatureModeManager::AddMode takes a CCountedPointer<CModeBase> instead of the made-up CModePointer: exact spelling in Ego_r 0x00751760 and FableWin 0x024C2570.
- 0x0066FA50 becomes CTCCoopSpirit::SetMasterPlayer(const CPlayer&) (Ego_r 0x00677160, FableWin 0x020D55F0); its body now comes from the class header and its behaviour test
  calls the class member. Its file name and pass line keep the first label.
  The first label AddExclusiveObserver came from equal bytes only (a setter of the dword at +0x24; twelve places in retail have the same ten bytes). It does not hold here: both PDBs have
  AddExclusiveObserver only in ui_observable.obj, while 0x0066FA50 stands inside tc_coop_spirit.obj. Ego_r has ResetInitialVars, SetMasterPlayer (10 bytes), then GetMaxVelocity,
  GetAccelerationFactor, GetHeightOffset, GetParticleHeightOffset and GetAttractToMasterDistance (7 bytes each) in that order; retail has the 24-byte zero of +0x0C to +0x24 at 0x0066FA30, this row, then
  five 7-byte float returns at 0x0066FA60 to 0x0066FAA0. The one call in retail is 0x0048889C, in CPlayer::SetupInitialPlayerMode on a CTCCoopSpirit; no other reference to the address exists, and no
  landed row but 0x004887C0 spells it (its old binding ?SetMaster@CTCCoopSpirit@@QAEXPAVCPlayer@@@Z goes away with this kit).
- 0x006E2000 becomes vector<pair<unsigned long, C3DVector> >::operator= (Ego_r 0x005364F0, FableWin 0x01D69000).
- 0x009650C0 loses the made-up class CThingSearchToolsMethods (Ego_r 0x00989930, FableWin 0x02C3E320), 0x007421C0 gains the allocator argument the shared list has.
- 0x004AD780 loses the made-up class CThingSearchToolsMethods too: Ego_r 0x0096B940 and FableWin 0x01B5FDE0 hold the exact spelling.
- 0x006C77E0, 0x005BA986, 0x0082C720 and 0x006E1D80 take the STLport 4.6 spelling for their element type; the members come from the PDB layouts (CTCHeroOpinionDeedLog +0x0C, CTCInventoryClothing +0x140,
  CMiniMapDisplay +0x28) and from the port of operator= at 0x006E2000.

**One datum.** The EXITRANGE rows named 0x013BAF00 `g_AvoidRegionExitWeights`. Both PDBs have the dynamic initializer of `CTCAvoidRegionExit::DistMap`, and the shared class header declares that private static.

**Home changes.** 0x00AC0E50 and 0x00AC0EE0 turn from strong to pick-any (rule 3). The only object that shows them is the caller 0x00AC1160, with the same bytes and
relocations.

**Every landed definer was compared before the build** (`logs/HOMECMP.txt`): for each home name the kit binds or changes, every row whose object defines it by the orphan-cache census, compiled and set against the home
with comdat_cmp. All copies left in the kit have the home's bytes and relocations. Two groups came out because of it (see Left).

**Local models.** No row gains one. 0x006C77E0 and 0x005BA986 keep the row-local STLport tree node and tree they have at HEAD.

**Headers.** None. **Moves.** EXPECTED_MOVES.tsv.

**Left** (`logs/LEFT_GROUPS.tsv`): the other wave 2 groups of this builder, with the reason and the next step for each.

## Landing
- Needs B_STRONG_HDR_1 (landed). Independent of B_STRONG_3 and B_STRONG_4.
- Queue subject: `land: 24 rows call shared STLport, thing-search and mesh-chunk members by their real names, 19 tracker moves`
- Body: `Link-first wave 2 (account B, B5, kit B_STRONG_5). Callers in ten groups drop their stand-ins and call map find / equal_range, list push_front, __find_if, vector helpers, CThingSearchTools searches and C3DMeshFileMaterialChunk::FindFirstMap / FindNextMap through the shared headers. Leaves unchanged, no header edit. Built at bcbf7b4e7f.`
