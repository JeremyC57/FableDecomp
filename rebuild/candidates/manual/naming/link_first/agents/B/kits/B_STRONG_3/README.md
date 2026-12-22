# B_STRONG_3: CThingSearchTools searches and the CTCStealth danger-list unit bind their real names

Account B link-first kit (B5, strong-copy rows, group 2: wrong binding), third B_STRONG kit. It holds one Option S unit. Built with `respell_batch.py prep / build --headers`
(hand row edits; `logs/B_STRONG_3.tsv`, `logs/edits.patch`). Built at 5d16e89af8. Gated at 3a35be96cd.

**Problem.** The rows below defined their own strong stand-in of a landed function, or declared it under a made-up name, so a link kept the stand-in or left the name unresolved.

**Fix.** The rows use the shared class and STLport headers through opt-ins that already exist. No shared header is edited. The danger-list functions share
an anonymous-namespace class, so they become one unit: one owner row holds the code, the others include it (Option S).

**Rows (11).** Each part can be dropped without the others.

| Part | Files | What changes |
|---|---|---|
| Unit STEALTH | owner 0x00747B80; thin 0x007485F0, 0x00748690, 0x00747450 | SetAsInDanger, both `std::__find_if` instances, IsDangerThing |
| goes with STEALTH | 0x008AF5F0 (own row, not a member) | calls CTCStealth::IsDangerThing |
| own row | 0x0070D0A0 | binds vector<CAnimSet*>::_M_insert_overflow 0x0066C3F0 by its real name |
| SEARCH_DEFINDEX | home 0x008ADBA0; callers 0x008A8890, 0x008A9C40 | GetAllThings<CThing, vector<CThing*>, CThingFilter_HasDefGlobalIndex> |
| SEARCH_INMAP | home 0x008ADC30; caller 0x008A8AF0 | GetAllThings<CThing, vector<CThing*>, CThingFilter_InMap> |

**One object, both PDBs** (`ghidra_out/egor_obj_functions.tsv`, `fablewin_obj_functions.tsv`).

| Unit | Object | Ego_r.pdb | FableWin.pdb |
|---|---|---|---|
| STEALTH | tc_stealth.obj | SetAsInDanger 0075A860, IsDangerThing 00759A20 | SetAsInDanger 02592690, IsDangerThing 025929C0; both `_Find_if` instances 025965A0 / 02596830 |

Ego_r.pdb lists no `_Find_if` instance for STEALTH; the two instances take the anonymous-namespace class CFindDangerThing, which only one object can share.

**Parents first.** The owner's HEAD object holds no strong copy of another landed row's function under that row's name. It holds a stand-in of its thin row 0x007485F0 under a made-up name; in the unit that becomes
the real function, so no separate declaration kit is needed.

**0x00747450 is CTCStealth::IsDangerThing(const CThing&) const.** Two independent proofs: the PDB name in tc_stealth.obj of both PDBs, and its caller. 0x008AF5F0 fetches the component through interface 0x36 = 54,
which is TCI_STEALTH in engine/ETCInterfaceType.h, by the PeekTC<const CTCStealth> lookup other landed rows make (0x0062AB00). The vector it searches, +0x38 / +0x3C, is the one SetAsInDanger fills.
- Size: Ego_r.pdb lists 53 bytes, retail has 40. The PDB builds use Dinkumware's STL, with iterator objects and `_Find_if`; retail uses STLport 4.6.2, with plain pointers and `__find_if`. The 40 retail bytes match here.
  The PDB build's code itself was not compared.
- The catalog label CTCBuyableHouse::MovedInNotification is wrong: that member takes a long, lives in tc_buyable_house.obj, and is the landed row 0x006BF860.
- 0x008AF5F0 bound this address as `?ContainsCreature@CTCCombatSpeechTargets@@...`. That binding goes out in TABLE_CHANGES.tsv; the address is left with one name. The row's leaf is unchanged (LEAFEQ.tsv).

**STEALTH and the anonymous-namespace hash.** The first build reverted these four rows with "objeq_rename and leafeq fail: OBJEQ_RENAME FAIL (1 map lines, ...)". Cause: the new callee name holds `?A0x<hash>`, the hash follows
the compile path, and the builder takes a kit line into its rename map only when the name is in the object exactly. The two find_if pairs are therefore HAND lines (`logs/HAND.tsv`); leafeq normalises the hash itself.
Hand check with leafeq on the build's HEAD and new objects: 0x00747B80 PASS (240 bytes, 16 relocations), 0x007485F0 PASS (159, 7), 0x00748690 PASS (159, 7), 0x00747450 PASS (40, 1). These are the only names that change in the four
leaves, hash written `?A0x` on both sides:

| Row | HEAD | Kit |
|---|---|---|
| 0x00747B80 | `?__find_if@@YIPAUCDangerThing@@PAU1@0UCDangerThingIs@@ABUrandom_access_iterator_tag@@@Z` | `??$__find_if@PAU?$pair@...@std@@VCFindDangerThing@?A0x@@@std@@YIPAU...` (0x007485F0) |
| 0x00747B80 | `?push_back@CDangerThingVector@@QAEXABUCDangerThing@@@Z` | `?push_back@?$vector@U?$pair@V?$CIntelligentPointer@$$CBVCThing@@@@VCDangerStatus@NStealth@@@std@@...@std@@QAEXABU...` (0x00749620) |
| 0x00747450 | `?FindThingEntry@@YIPAUSThingEntry@@PAU1@0PAVCThing@@ABUSRandomAccessTag@@@Z` | `??$__find_if@PBU?$pair@...@std@@VCFindDangerThing@?A0x@@@std@@YIPBU...` (0x00748690) |
| 0x00747450 (its own name) | `?ContainsThing@CTCThingList_00747450@@QBE_NPAVCThing@@@Z` | `?IsDangerThing@CTCStealth@@QBE_NABVCThing@@@Z` |

0x007485F0 and 0x00748690 change no name in their leaf. Their `// Leaf:` lines carry FableWin's hash (`?A0xae0dd725`, CFindDangerThing in tc_stealth.obj). Because of these leaves the kit is gated from two root paths, one run after the other
(`logs/GATED_AT.txt` holds the last line of each). The first run's log, `logs/land_check.log`, is the kit's main log; the second is `logs/land_check_root2.log`.

**Home changes.** 0x008ADBA0 and 0x008ADC30 are pick-any at HEAD already and stay so. Their class changes from the made-up CThingSearchToolsMethods to CThingSearchTools (both PDBs), and their body is now the shared
template in engine/CThingSearchTools.h; an anonymous-namespace helper takes its address so that the object emits it. Every new self was compared with the copy each landed and kit row emits (`logs/HOMECMP.txt`).

**Invented classes dropped, as a side effect only.** CTCThingList_00747450, CTCCombatSpeechTargets, CThingSearchToolsMethods, CDangerThingVector and the row-local STLport stand-ins.

**Local models.** One stays, from HEAD: CEnvironment in 0x00747B80, because engine/CEnvironment.h does not declare SetRainEnabled (0x006B32B0) (`logs/LOCAL_MODELS.tsv`). The other local models that row had at HEAD
are gone; it now uses engine/CTCStealth.h. CFindDangerThing is retail's own anonymous-namespace class (FableWin.pdb), so it belongs in the file. 0x008AF5F0 keeps none.

**Headers.** None. **Moves.** EXPECTED_MOVES.tsv.

**Left** (`logs/LEFT_GROUPS.tsv`).
- Units SOUNDPLAYER (owner 0x0066BC10; 0x0066BD00, 0x0066BDF0) and ANIMTHING (owner 0x0070D580; 0x0070D100). All five match. Gate step 6b stops on the thin rows: they show the owner's pick-any copies of
  `GetSubDef<CEntitySoundDef>` (home 0x0065F604) and `CAnimSet::SetAsFinished` (home 0x00668A50), and both homes are still strong. The copies are in the owners' HEAD objects and identical to the homes apart from the
  selection, but the check passes HEAD's debt to a thin row only when the owner is not edited in the same kit. The next kit, B_STRONG_4, turns
  0x00668A50 pick-any and lands 0x0070D580 and 0x0070D100 with it. 0x0066BC10, 0x0066BD00 and 0x0066BDF0 wait longer: 0x0065F604 has to stay strong while the landed copies in 0x00698A30, 0x00730A00, 0x0077A180 and
  0x008643A0 differ from it (182, 51, 182 and 156 bytes against 162). Until then 0x0070D100 keeps its wrong name
  (`?ProcessLoading@CGraphicBankManager@@...`; both PDBs: `?GetAllCombinationAnims@CAnimateThing@@...`) and 0x0066C3F0 stays split.
- SEARCH_DEADHIDDEN: homes 0x004ACD70 and 0x008AC5D0, caller 0x00894EC0. All three match, but three landed rows emit a differing copy of 0x004ACD70's PDB name and their own code calls it: 0x004A3740 and
  0x006992A0 (120 bytes v 133) and 0x005064C0 (118 v 133). Gate step 6b would refuse the name while those copies stand.
  What makes them equal (tried on copies of the rows, nothing landed): 0x004A3740 with FABLE_RETAIL_CTHINGSEARCHTOOLS_ALLTHINGSBODY_EGOD and FABLE_RETAIL_CTHING_SCANINCLUSION_ISALIVE, and 0x006992A0 with those two and
  FABLE_RETAIL_CTHING_STATTYPEFLAGS, emit an IDENTICAL copy, and their own leaves still match. 0x005064C0 has a row-local CThingSearchTools; it needs the port to the shared header first (not tried).
- 0x007FDB10 (home 0x006F2680) waits for B_STRONG_30, which holds its caller 0x007FD580; it will be one unit with it.

## Landing
- Queue subject: `land: 11 rows call the shared CThingSearchTools searches and CTCStealth::IsDangerThing by their real names, 7 tracker moves`
- Body: `Link-first group 2 (account B, B5, third B_STRONG kit). Three CGameScriptInterface callers and the two GetAllThings homes they use take the shared CThingSearchTools template. SetAsInDanger, IsDangerThing and both std::__find_if instances over the danger list, which the PDBs place in tc_stealth.obj, become one unit (Option S, owner 0x00747B80). 0x00747450 is CTCStealth::IsDangerThing, and its caller 0x008AF5F0 calls it so. Leaves unchanged, no header edit. Built at 5d16e89af8.`
