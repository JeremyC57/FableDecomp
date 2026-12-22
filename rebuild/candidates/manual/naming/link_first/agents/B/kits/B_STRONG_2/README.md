# B_STRONG_2: callers of 17 homes drop their own strong copy or made-up declaration and bind the row's real name

Account B link-first kit (B5, strong-copy rows, group 2: wrong binding), second B_STRONG kit, same form as B_STRONG_1. Built with
`respell_batch.py prep / build --headers` (hand row edits; `logs/B_STRONG_2.tsv`, `logs/edits.patch`). Built at b6de2d019a. Gated at 68d4ddf01c.

**Problem.** Each home below is landed under its right name, but its callers define or declare another spelling for it: a local `_M_insert_overflow` on a made-up
vector class, a local `FindAllMessages`, `Find`, `push_back` or `LowerBound`. A link keeps the caller's copy, or leaves the name unresolved, and never reaches the home.

**Fix.** Each caller uses the shared class and STLport headers with opt-ins that already exist. No shared header is edited. Where VC7.1 must see the callee's body, the opt-in keeps
the shared body visible and out of line, so the caller emits a pick-any copy instead of a strong one.

**Rows (28).** `H` = a home whose own row is edited, `O` = outside the lanes, claimed for this kit.

| Group | Home | Edited rows |
|---|---|---|
| FINDSTR | 0x004B8FF0 `__find<const CCharString*, CCharString>` | 0x004B00C0 |
| PRIOSTACK | 0x006B7130 `vector<CEnvironmentThemePriorityStack>::_M_insert_overflow` | 0x006B4900 |
| SUBDEF | 0x009B1620 `__copy<pair<unsigned long, CSubDefInfo>*>` | 0x009B0170 |
| ALLMESSAGES | 0x006178F0 `CMessageEventManager::FindAllMessages<...>` | 0x005FC0C0, 0x0089AC80, 0x008A9AE0 |
| LEAFMARKER | 0x00617970 `CThingSearchTools::GetAllLeafThings<CThingMarker, ...>` (H) | 0x00617970, 0x00606300 |
| NAVFIND | 0x00A7F830 map<const CANavQuadTreeNode*, long> const find (H) | 0x00A7F830, 0x00A778D0 |
| SHOPFIND | 0x00777170 map<long, CShopItem> const find (H) | 0x00777170, 0x007726B0, 0x00772790, 0x00772720 (O), 0x007727E0 (O) |
| OVF_AREA | 0x00826450 | 0x00820B80 |
| OVF_BLEND | 0x00ABEB40 | 0x00ABCC80 |
| OVF_MESH | 0x007091A0 | 0x00706C90 |
| OVF_NAV | 0x006CD5A0 | 0x006CC6B0 |
| OVF_ROUTE | 0x00800DA0 | 0x00A1D5D0 |
| OVF_SHADER | 0x0098DC30 | 0x0098B860 |
| OVF_ZSPRITE | 0x00BAC720 (H, spelling only) | 0x00BAC720, 0x00BABF70 |
| ACTIONEVENT | 0x00696FE0 `vector<CCountedPointer<CActionEventBase> >::push_back` | 0x006946C0 |
| CFACTION | 0x006B8AE0 `CVectorMap<unsigned long, CCountedPointer<CFaction> >::LowerBound` | 0x006B93D0, 0x006B93A0 (O) |
| CTABLE | 0x005359D0 `vector<CCountedPointer<NUISystem::CComponent> >::_M_insert_overflow`, 0x00429C15 | 0x005518E0, 0x00551BC0 |

**Outside rows: which spelling each binds, and why it moves with the kit.**
- 0x00772720 and 0x007727E0 bind 0x00777170. At HEAD they bind its old self `?find@?$_Rb_tree@...`; the home takes the member-template spelling `??$find@J@?$_Rb_tree@...` here (owner decision
  D1), so leaving them would split the home the other way.
- 0x006B93A0 `GetPFaction(unsigned long)` binds 0x006B8AE0 as `?LowerBound@CFactionMap@@...`, so the home cannot clear without it. It is also the function 0x006B93D0 expands: see Home changes.

**Home changes (3).**
1. 0x006B93A0, strong -> pick-any, rule 3 approved shape (inline body + address helper). Retail expands this member in 0x006B93D0, whose ported row therefore emits a copy of it. With the
   home strong that is a gate 6b clash, found before the gate by checking every new pick-any symbol against strong homes. That copy, the only one, is comdat_cmp IDENTICAL to the home (46 bytes, 1 relocation). The caller 0x006DEEE0 only references the home and emits no copy.
2. 0x00617970 and 3. the two finds 0x00A7F830 / 0x00777170 become explicit instantiations of the shared template (outside rule 3). Their local class and STLport models are gone.
   0x00617970 had a made-up class (`CThingSearchToolsMethods` family); its name is in one PDB set (FableWin). 0x00BAC720 keeps its body and only corrects the element type:
   Ego_r's PrimitiveSortList (+0x80) is vector<CEngineInternalPrimitiveRepeatedZSprite*>, and the landed 0x00BAC800 already binds that spelling.
All 13 changed homes and selves were compared with the copy each landed and kit row emits: 8 copies, all comdat_cmp IDENTICAL (`logs/HOMECMP.txt`).

**Self changes to the PDB name.** 0x005518E0 and 0x00551BC0 (the invented namespace RetailUI -> protected virtual NUISystem::CTable members), 0x006B93D0 and 0x00772790 (now const),
0x00706C90, 0x0089AC80, 0x00A1D5D0, 0x00A778D0 (parameter types), 0x00617970.

**Names in no PDB set.** 0x00777170, 0x00A7F830 and 0x00BAC720 are STLport instances that the PDB builds (Dinkumware) do not list (grep -F in the three name sets: 0). DESCRIPTIVE.tsv has one line
each, basis one-source:caller-binding.

**Proof that the leaves are unchanged.** Every row grades RELOCATION_MATCH (MATCH for the two finds) at HEAD and in the kit, and no row gains a NEQ copy. The build proves each leaf against its
HEAD object (RENAME.tsv, LEAFEQ.tsv). Besides callee names, one data name changes: 0x006B93D0 and 0x009B0170 read the empty string through CCharString::NullChar (0x0129AAF4), the
spelling landed rows already bind there, where HEAD had a string literal.

**Invented classes dropped, as a side effect only.** The purpose of the kit is the binding of the homes. On the way, invented spellings leave these rows: the namespace RetailUI (0x005518E0, 0x00551BC0),
CThingSearchToolsMethods (0x00617970), CRetailTree_ulongkey (0x00A7F830), and row-local container names such as CVertexBlendVector, CSubDefInfoMap and CFactionMap in the callers.

**What stays from HEAD.** Nine rows keep row-local class models they already had: 0x006B4900, 0x006CC6B0, 0x00706C90, 0x00820B80, 0x008A9AE0, 0x0098B860, 0x00A1D5D0, 0x00ABCC80, 0x00BABF70. None gains a model or
widens one; 0x006B4900 only moves CEnvironmentThemePriorityStack into its PDB namespace NEnvironmentInternal, as the call needs. `logs/LOCAL_MODELS.tsv` lists each model, the header that should hold it and
the names that header lacks (a text search of the header). So
do some same-file bodies for other callees (GetScriptedMapBrush, CShaderResource::Initialise, the route `_Move`). 0x005518E0 and 0x00551BC0 keep the landed `#pragma inline_depth(0)` pair with its Revisit line.
The landed evidence comments were kept and corrected where they described removed models.

**Homes that stay split** because a binder outside the kit still uses its own spelling: 0x006B7130 (0x006B7290), 0x007091A0 (0x0077C160, 0x007E1990, 0x00727C20), 0x00A7F830 (0x00A77D60), 0x00ABEB40 (0x00ABCC20,
0x00AC4150), 0x005359D0 (0x00545E60), 0x004B8FF0 (0x006E2CF0). 0x006B6840, 0x009B2190, 0x009B84C0, 0x008001F0 and 0x00800CA0 are now bound by their right STLport or class name while their own rows
still have a generated or shortened self; they were split at HEAD too, and their rows need a name fix.

**Seen, not changed.** The unedited home 0x004B8FF0 defines a strong stand-in of `CBasicString<char>::Compare` (home 0x00411570). 156 landed rows emit that function, so the clash is in HEAD; the ported
0x004B00C0 now emits it too, comdat_cmp IDENTICAL to the home. The stand-in in 0x004B8FF0 should go in a later kit.

**Headers.** None. **Moves.** EXPECTED_MOVES.tsv.

**Left (groups taken out; details in logs/LEFT_GROUPS.tsv).** AICREATUREVEC, LISTCLEAR (with 0x007223D0), CHECKDEPS (with 0x009B7CA0, 0x009B83B0), OVF_PRONG, OVF_CREATURE.

## Landing
- Queue subject: `land: 28 rows call the shared FindAllMessages, map find, LowerBound and STLport vector growth functions by their real names instead of their own copies, 21 tracker moves`
- Body: `Link-first group 2 (account B, B5, second B_STRONG kit): callers of 17 landed homes defined or declared their own spelling of the home. They now use the shared class and STLport headers through existing opt-ins, so the homes are bound by their own names. Homes edited: 0x00617970, 0x00777170 and 0x00A7F830 are explicit instantiations of the shared templates, 0x006B93A0 is the pick-any inline member 0x006B93D0 expands, 0x00BAC720 takes its PDB element type. The two NUISystem::CTable members leave the invented RetailUI namespace. Leaves unchanged, emitted copies of the homes identical, no header edit. Built at b6de2d019a.`
