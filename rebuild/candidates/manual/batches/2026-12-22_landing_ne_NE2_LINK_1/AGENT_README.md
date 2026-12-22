# NE2_LINK_1: fourteen deleting destructors, the destructors they call, and the LSocket names

28 rows, one caller whose pick-any copies are made right, and three rows with a comment edit only. 14 `scalar deleting destructor' rows bind their class's destructor by its PDB name now; the destructor and caller rows that kept another spelling follow.
Names: FableWin.pdb has all 14 `??_G` spellings (object and symbol number in each row); the destructors and members are in Ego_r.pdb and FableWin.pdb, or in FableWin.pdb alone (one PDB set, noted in the row).

| deleting destructor | class | destructor |
|---|---|---|
| 0x0043E390 | `CMinimapData` | 0x00642A60, renamed here (was `CResourceHolder_00642a60`), now on engine/CMinimapData.h |
| 0x0048D870 | `CHeroLogBook` | 0x0048D7C0, renamed here (was `CKeyedDefStringTable`), now on engine/CHeroLogBook.h with typed GivenQuests |
| 0x004D796E | `std::pair<CCharString, CTCBase::CRegisteredTCInfo>` | 0x004D6902, renamed here (was `FableDestVal_004d6902`) |
| 0x006B5D50 | `CIDrawEnvironmentParams::CThemeChannel` | 0x006B5B80, name right (its note on the last old caller is removed; no code change) |
| 0x0070BB60 | `CAnimateThing` | 0x0070BA90 |
| 0x007A40B0 | `CTCWillLightning::CLightningBeam` | 0x007A0770 |
| 0x008413D0 | `LHNetworkLib::LSocket` | 0x008F9780, takes its namespace here |
| 0x008503F0 | `NCameraModes::CPhysicsForceModelBase` | 0x00850360; its caller 0x00850510 is `boost::checked_delete<CPhysicsForceModelBase>` (was `OnDie_Mapwho`) |
| 0x0090BB50 | `LHNetworkLib::LSocketServer` | 0x0090AA40 |
| 0x009A6BB0 | `CProfileManager` | 0x009F9020 |
| 0x00A46FA0 | `C3DSkeletalMorphParameter::CShared` | 0x00A46D90, renamed here (was `CMiniMapDisplay::ClearPrimitiveHandles`) |
| 0x00AECB60 | `NParticleEngine::CPSCManager` | 0x00AECA80 `~vector<pair<CCharString, CRegisteredPSCInfo> >`, name kept |
| 0x00B59D10 | `CLocalDetailCacheMap` | 0x00BDED60 |
| 0x00BFBD20 | `CLocalDetailPrimitiveMeshZSpriteBatch::CObject` | 0x00BFBBF0 |

**0x00AECA80 keeps its name.** It stays `~vector`: retail has a separate `jmp` to it for each wrapper level (0x00AECB30, 0x00AECB40, 0x00AECB50), so the destructors of `CPSCManager`, `CVectorMap` and `CArray` are
those thunks, and the `??_G` row calls `~vector` with the wrappers expanded in place. The draft compiles to that, as the landed 0x00AECBF0 does.

**0x00675770 is left out**, though its name is settled: `??_G?$CArray@VCBodyPartMesh@CRandomAppearanceMorph@@@@QAEPAXI@Z` (FableWin.pdb), calling 0x006755A0, which stays `~vector<CBodyPartMesh>` for the same reason
(thunks 0x00675720 and 0x006757F0, `jmp 0x006755A0`). Its unit emits `~CArray<CBodyPartMesh>`, five bytes, and at HEAD that name is bound to 0x006755A0 by 0x0086C4D0 and 0x0086ECA0, so respell_batch refuses the copy
as not equal. The next small kit takes the four rows together: 0x00675770, 0x0086C4D0, 0x0086ECA0 and 0x0086EE50 (which binds 0x006755A0 as `??1CRecordVector_0086ee50@@QAE@XZ`); 0x0086ECA0 is a
parent of a thin row of TH1_THIN_F6, so that kit starts after TH1_THIN_F6_1 has landed (main, 2026-12-22). `~CArray<CBodyPartMesh>` gets a home at one of the two thunks. The drafts of 0x00675770 and 0x0086C4D0 are equal and kept.

**The LSocket names.** 0x0090B080 `LSocketServer::RequestListener` calls Bind, Listen, SetNonBlocking, the constructor, the destructor and `LAddress::operator=`. With the right class every one of them carries `LHNetworkLib`
(Ego_r.pdb and FableWin.pdb), so the landed rows that still had the short spelling move with it: 0x00841F60, 0x008F8870, 0x008F8910, 0x008F8C70, 0x008F8CC0, 0x008F96E0, 0x008F9780, 0x008F9820, 0x0090B080.
0x008F96E0 GetClientInformation is there because its unit emits a copy of `LAddress::operator=`, which would keep the short name alive. The global list
0x013BB000 is `LSocket::GlobalList` in 0x008F9780 too, as in 0x008F8A80; the row uses `std::list` of stlport/fable_containers.h for it, in place of its own `CSocketList`.
0x00841F60 is the implicit `LAddress::operator=` now, as in retail: it was written out as an ordinary function, and 0x008F8CC0, 0x008F96E0 and 0x0090AF80 emit the implicit one, so a link would have had one strong and three
pick-any definitions of the name.

**0x004E1B5D `vector<pair<CCharString, CRegisteredTCInfo> >::erase` loses its line `#pragma optimize("y", off)`.** Its object holds a copy of `??_G?$pair@VCCharString@@VCRegisteredTCInfo@CTCBase@@@std@@QAEPAXI@Z`, the name
0x004D796E takes here, and that copy had a frame pointer that retail's does not have (step 6b refuses it). Without the line its own function is the same, and the copies of `??_G` and of `__destroy_aux` get retail's
shape: `__destroy_aux` calls 0x004D6902 directly, as 0x004DBE8E does, and not the deleting destructor with a zero flag.
It is the one row here with a code edit and no rename. The builder's VIRT list, made for rows whose class gains its virtual functions, is used here for that other case (main accepted the proof on 2026-12-22): the row is proven by leafeq (its own function against HEAD's object) and pk_all, not by whole-object equality; its copies of 0x004D78C5, 0x004DA56A, 0x004DBDE1, 0x004DBE8E and
0x004D796E are all equal to retail now.

Caller scan (reloc_bindings.tsv, the census of all landed objects, and E8/E9/dword references in the exe):

| function | callers in retail | landed callers |
|---|---|---|
| 0x008F8910 Bind | 0x0090B0C6 | 0x0090B080, this kit |
| 0x008F8CC0 Listen | 0x0090B0E4 | 0x0090B080, this kit |
| 0x008F9780 ~LSocket | 0x0083FF8F, 0x00840087, 0x008410E7, 0x008413D3, 0x008F9BD9, 0x0090AA60, 0x0090AAB9, 0x0090AAE9, 0x0090B0FE | 0x008413D0 and 0x0090B080, this kit; the others have the full name |
| 0x0090B080 RequestListener | 0x0090B13E, 0x0090B151 | none landed |

Not in this kit, no caller of a function renamed here except the first line:

| row | spelling | who |
|---|---|---|
| 0x0083F9B0 `LHHttp2::Open` | binds 0x008F9820 as `?Open@LSocket@LHNetworkLib@@QAE_NABULAddress@2@0_N@Z`; both PDBs have `...QAE_NAAULAddress@2@0W4LSOCKET_PROTOCOL@2@@Z`, the row's name now | account B (claimed 2026-12-22 06:53) |
| 0x008F87A0 `CreateSocket` | its own name has the public `S`; both PDBs and the binders 0x008F8910 (this kit) and 0x008F8F50 have the private `C` | account B (claimed 2026-12-22 06:53) |
| 0x008F8210, 0x008F82E0, 0x008F8370, 0x008F8440, 0x008F8C00, 0x008F8EA0, 0x0090AC50, 0x0090AEC0, 0x0090B450, 0x0090B8E0, 0x0083EA50 | their own names, and the calls 0x0083EA50 -> 0x008F8210, 0x008F8440 -> 0x008F82E0, 0x008F8C00 -> 0x008F8BB0, 0x008F8EA0 -> 0x008F8C00, 0x0090AC50 -> 0x0090B8E0, 0x0090AEC0 -> 0x013BB664, 0x0090B450 -> 0x0090B160, lack the namespace | no kit yet; proposed as NE2_LSOCKET_1 (0x008F8370 is account B's) |

**Other callers left:**
- 0x004DBE8E (account B) binds 0x004D6902 as `?DestroyPair_004d6902@@YIXPAUAnimPair@@@Z`; it should be `??1?$pair@VCCharString@@VCRegisteredTCInfo@CTCBase@@@std@@QAE@XZ`.
- 0x0047C880 and 0x0048D6E0 bind 0x0047C6A0 under stand-in names; the rows 0x0047C6A0 and 0x0047C800 spell their own names otherwise. 0x0048D7C0 binds both by the spelling of the STLport model that 0x00607330 and 0x0047AE50 use.

**Waiting:** 0x0076B4D0 (after LF23_ALIAS_3) and 0x005C297A (after B_CATEGORY_1), for a second small kit.

## Notes for the gate

- **Orphan scan** lists `?VecDel@T@@QAEPAXI@Z`: landed rows outside the kit still define that stand-in, and 0x0040EC50, 0x0043F960, 0x004852D1, 0x005D8135, 0x00A606F0 and 0x00C4A170 of them do not carry it in their own Leaf line.
  It is not an orphan in the sense of step 3d: the name has no line in self_symbols.tsv or reloc_bindings.tsv at HEAD, so the kit takes no last address from it.
- **Move 0x008F9820** `split_unknown -> split_fixable` was not in my prediction; the simulation of the built kit showed it and I added it to MOVES.tsv then (FINDINGS.tsv still says `predicted no move`). Reason: the row and
  0x0090B080 have the PDB name now, and the one other spelling left is 0x0083F9B0's wrong signature (account B).

## Comparison

The own function of every row equals its landed one byte for byte with the relocation fields blank; only target names change. The `??_G` rows' objects gain one helper that is never called (it makes VC7.1 emit the
deleting destructor). Class models: seven shared headers get opt-ins (a destructor declaration in CAnimateThing, CLocalDetailCacheMap, CLocalDetailPrimitiveMeshZSpriteBatch, CMinimapData and
NCameraModes_CPhysicsForceModelBase; the typed GivenQuests in CHeroLogBook, whose element classes are the ones NE3_NR6_A put there (one definition, opened by either macro); `C3DSkeletalMorphParameter::CShared` in C3DSkeletalMorph, used by 0x00A46D90 and 0x00A46FA0. That one also puts a guard round the header's `~vector<C3DSkeletalBoneMorph>` declaration,
because retail's ~CShared has the element loop in place).

New row-local class models (ship.sh lists them; none has a definition in rebuild/include):

| row | model | why |
|---|---|---|
| 0x0090BB50 | `LSocketServer` | destructor declaration only; engine/LSocket.h has a forward declaration, no definition |
| 0x009A6BB0 | `CProfileManager` | destructor declaration only, as in the landed 0x009A73B0 |
| 0x00AECB60 | `CPSCManager`, `CRegisteredPSCInfo` | as in the landed 0x00AECBF0 |

**Tests.** 0x00850510: the test links the renamed function. 0x004D6902: the row's own source is compiled in. 0x00A46D90: only the class name in the test's copy changes. The tests of 0x0048D7C0 and 0x00642A60 keep their local copies under the old names: a local `CHeroLogBook` or
`CMinimapData` beside the shared header is what the header rule refuses.

**Rows with a comment edit only.** 0x006B5B80 loses its note on the old caller. 0x00642AA0 and 0x0082CD00 include engine/CMinimapData.h, so the build checks them again. Their `// Flags:` lines said `default` and `/Gr`; the catalog has no flags for
either, and both are proven without any. The lines say `none` now.

## Landing
- Queue subject: `land: fourteen deleting destructors bind their class's destructor by its PDB name, and the LSocket members take their namespace, 28 rows (NE kit NE2_LINK_1)`
