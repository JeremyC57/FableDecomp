# B_STRONG_33: thirteen callers lose their strong stand-in copies of search, message and event templates, and five homes take the PDB spelling

Account B link-first kit (B7, strong-copy rows, wave 2). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/B_STRONG_33.tsv`, `logs/edits.patch`).
Built at 796a161768. Gated at 639fa7b5f8.

The build ran with an untracked copy of the builder that differs in one point: a row in CATALOG_EDITS.tsv compiles its new text with the kit's new flags (HEAD's text keeps HEAD's), where the shared builder knows HEAD's catalog
only. The gate is the stock one.

**Problem.** Thirteen landed callers define a strong same-file body of a template function (CThingSearchTools, CMessageEventManager, CTCEntityEvents), each under a stand-in name on row-local models. A link gets
a second definition or never reaches the home.

**Form.** The callers use the shared engine headers with their existing opt-ins, so the template is instantiated from the header, as a pick-any copy with the PDB name. No header edit. No row-local model of a class that has a header.

**Rows (20).** Strong duplicates removed: 15.

| Group | Callers | Home | Home edited |
|---|---|---|---|
| GetAllLeafThings<CThingMarker> | 0x005FBD90 | 0x00617860 | yes: real std::list, PDB name |
| GetPBestThing<HasTC, Nearest, CThingAICreature> | 0x0090C1A0 | 0x0065F744 | no |
| GetEvent<CEventExpressionPerformedTo> | 0x00911C20 | 0x008AF0A0 | no |
| GetAllThingsInRoughArea<CThingAICreature, HasDefGlobalIndex> | 0x00977B10 | 0x008E3EB0 | no |
| GetAllThingsInRoughArea<CThing, HasScriptName> | 0x00977C40 | 0x00978250 | no |
| GetPBestLeafThing<IsOnFire and In2DRange, CThingBuilding> | 0x00935AD0 0x00936210 | 0x00936070 | yes |
| GetPBestLeafThing<None, CThingDeadCreature> | 0x00936A60 | 0x00936950 | yes |
| GetPBestThing<ObjectHasProperty, HasFreeActionPoint, HasTC; CThingObject> | 0x00965F30 | 0x00965E80 | yes |
| GetPBestThing<HasDefGlobalIndex, Nearest, CThing> | 0x00942D40 0x00942EE0 | 0x009107B0 | no |
| GetAllThings<CThingCreatureBase, three filters> | 0x00942EE0 | 0x00943830 | yes |
| FindMostRecentMessage (IsOriginatedByThing) | 0x0090EE20 | 0x0090EDC0 | no |
| FindMostRecentMessage (two forms) and GetPBestThing<HasTC, NearestGroupByMember, CThing> | 0x00934920 | 0x00934E50 0x0090E090 0x00935040 | no |
| StandAndAct (own name) | 0x00942920 | itself | yes |

The five edited template homes were pick-any at HEAD and stay pick-any; no home changes its selection.

**Names.** Every search, message and event name above is a symbol of both PDBs (Ego_r and FableWin). In one PDB set only (used as proven, noted): the vftables
`CIntelligentPointer<CThingBuilding>` 0x01244344 and `CIntelligentPointer<CThingDeadCreature>` 0x0128B080 (Ego_d), and `~list<CThingMarker*>` (FableWin). `vector<CThingCreatureBase*>::_M_insert_overflow` 0x006F2680 is
the STLport spelling landed rows already bind; the PDBs have another STL. Two selves change besides the homes:
- 0x00942920 `StandAndAct(float)`, protected, in Ego_r.pdb (0x009667A0) and FableWin.pdb (0x02BA3E20); the file had a public member with a long. The parameter is unused, the bytes are the same.
- 0x00965F30 `FindPCrate() const`, private, returning CThing* (both PDBs). Its caller 0x00965FB0 is respelt with it; that row keeps its local model, only the declaration and a cast change.

**Copies.** `logs/ALLCOPIES.txt`: the rows' objects emit 113 copies of functions that have a landed home; all 113 are IDENTICAL to the home (bytes, relocation names, selection). No home that this kit edits has another landed definer.

**Compiler flags (2).** Both follow EXTRA_RULES' order of preference (a per-row flag, source untouched), with the evidence in the row:
- 0x005FBD90 `/d2inlT65`: the split of the list destructor (expanded at the normal exit, called at the early return). 64 does not give it.
- 0x00934920 `/d2inlT107`: only for the copy of FindMostRecentMessage; at the default budget it differs from its home 0x00934E50.

**Table lines settled by hand (3).** The builder kept the old lines of 0x0090EDC0 (0x0090EE20) and of 0x00934E50 and 0x0090E090 (0x00934920), because the source of 0x007E2A60 has the words `CMessageEventManager::FindMostRecentMessage`.
Its object references only the plain IsOfType instantiation, and no object besides the kit's own rows has the three old spellings. The lines are deleted, with that proof in RESIDUAL_OK.tsv.

**What stays open.** 0x005FBD90 calls 0x006153C0 as `~list<CThingMarker*>`. That home still has the stand-in `SortTreeRecursively_00436900`, and it may be `~_List_base`: 0x00616840 is a 5-byte jump to it. The file is not touched here.
0x006AC140, 0x006AE830 and 0x008FADB0 were planned for this kit and came out: they would add pick-any copies beside strong homes (0x006691C0, 0x008FBB90).
0x008DDD70 came out as well: the shared engine/CSpecialEffectsDef.h makes its strong copy of `CSpecialEffectsDef::GetEffectFromString` pick-any, while 20 other landed rows define that function strongly.

**EXPECTED_MOVES (17).** 16 names go to agree_pdb (0x00965F30 from agree_unverified, the others from a split). 0x006153C0 goes from split_unknown to split_fixable and stays open, see above. 0x008E3EB0 does not move yet: 0x008DDD70 still binds its stand-in name.

**Tests.** The rows' landed tests, unchanged.

## Landing

- Queue subject: land: B_STRONG_33, game-class callers of search, message and event templates use the shared engine headers
- Body: 20 rows. Thirteen callers drop their strong stand-in copies of CThingSearchTools, CMessageEventManager and CTCEntityEvents templates and instantiate them from the shared headers; five homes take their PDB names.
