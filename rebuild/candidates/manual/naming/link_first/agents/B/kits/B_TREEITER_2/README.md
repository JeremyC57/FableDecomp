# B_TREEITER_2: 27 members of 13 map and set trees get their STLport names

Account B link-first kit (B4; sheet TREEITER_1, checked at 5af3fec296). Built with `respell_batch.py prep / build` (hand row edits; `logs/B_TREEITER_2.tsv`, `logs/HAND.tsv`, `logs/edits.patch`).
Built at efaff72e859. Gated at e5db3a9704. Built and gated under the name B_TREEITER_1, which the logs still show; renamed because a landed kit of 2026-12-20 has that name.

**Problem.** Eleven iterator steps are landed as `CRetailTreeIterator::Increment` or `::Decrement`. Their callers name them by STLport's name or by private stand-ins, so a link leaves the calls open.
The insert functions of the same trees have made-up names, a wrong element type or an old spelling, so they do not name each other either.

**Fix.** The steps, the `insert_unique(value)` rows and one `operator[]` are now explicit instantiations of stlport/fable_map.h on the element type's shared header. The seven `_M_insert` rows change words only.

| Tree | Steps | insert_unique(v) | _M_insert | Type from |
|---|---|---|---|---|
| map<long, CScriptConversation> | -- 0x006E6650 | 0x006E6F70 | 0x006E6EA0 | Ego_r layout CScriptConversationManager.Conversations |
| set<void*> | -- 0x00835010 | 0x00835560 | 0x00835270 | Ego_r layout CThingAICreature.Suspenders |
| map<long, CNavigatorAStar::CAStarState> | -- 0x00A20FE0 | 0x00A221B0 | 0x00A21D90 | Ego_r layout CNavigatorAStar.States |
| map<EOnlineScoreboardActivity, vector<pair<float, CWideString> > > | ++ 0x00565D50, -- 0x005662B0 | 0x0056A170 | 0x0056A0A0 | Ego_r layout CTCHeroOnlineScoreboard.DownloadedClanScoreboard; `operator[]` 0x0056A680 |
| map<const CANavQuadTreeNode*, long> | -- 0x00A7E730 | | | only caller 0x00A819B0 (landed, binds this name); parameter of AddToIndexTable (FableWin.pdb) |
| map<long, CEngineStaticMapFileBlockManager::CFileBlock> | -- 0x00BE0310 | | 0x00BE0B20 | only caller 0x00BE0BF0 (landed, binds this name); Ego_r layout CEngineStaticMapFileBlockManager.Blocks |
| map<CCharString, CCountedPointer<C3DSkeletalMorphTarget> > | -- 0x006C3090 | | | only caller 0x006C3410 (landed, binds this name); Ego_r layout CSkeletalMorphResourceManager.CachedMorphs |
| map<CCharString, CCombatSequenceBase* (*)(CThingCreatureBase&, CThingCreatureBase&)> | -- 0x006F00F0 | | | only caller 0x006F2940 (landed, binds this name); Ego_r layout CCombatManager.RegisteredCombatSequences |
| map<long, CDefString>, const_iterator | -- 0x006DA140 | | | callers 0x006D75C0 (Ego_r parameter `const map<long, CDefString>&`) and 0x006D86D0 (const member) |
| map<EOpinionDeedType, bool>, const_iterator | ++ 0x006856C0 | | | only caller 0x006821E0; Ego_r layout COpinionDeedMaskDef.DeedEnabled, read through CDefPointer<const COpinionDeedMaskDef> |
| map<unsigned long, CContractionReference> | | 0x00AD4480 | | the landed steps and `_M_insert` it calls |
| map<CCharString, CArray<CMeshDataBank::CLipSyncEntry> > | | 0x00A2DD90 | 0x00A2DC90 | the landed step 0x00A2A550 |
| map<pair<long, long>, CEngineTextureMorph> | | 0x00B2F130 | 0x00B2F060 | the landed step 0x00B2E5E0 |

The bodies of the steps are the same bytes in every tree, so the caller's tree gives the element type. For the two const_iterators the evidence is the const access of every caller, not a name.
STLport names are in no PDB set (both PDBs are Dinkumware builds).

**The words-only rows.** 0x006E6EA0, 0x00835270 and 0x0056A0A0: `_M_insert` is private, as STLport 4.6 declares it. 0x00A21D90, 0x00A2DC90, 0x00B2F060 and 0x00BE0B20: the iterator gets its `_Nonconst_traits` parameter, the form that landed callers bind. Their local models stay; only the name changes. Each of these four declares `_Nonconst_traits` (forward declaration, no body): the rows need the name only and never use a member of it; the definition is the one of stlport/fable_containers.h.

**0x0056A370** (hinted `insert_unique` of the scoreboard map) keeps its name. Its row-local iterator held copies of the two steps that differ from retail, and its code called them. It is an explicit instantiation of the shared header now; every copy in its object equals retail.

**0x0056A680** needs its copy constructor and hinted insert visible and out of line. It takes the existing FABLE_RETAIL_STLP_VECTOR_COPY_OUTOFLINE and FABLE_RETAIL_STLP_UNINIT_FALSE_FASTCALL_DECL, so its copies of 0x00566CD0 and 0x0056A370 equal retail. The old row had `long` in place of the enum and `long` in place of the float.

**Copies.** The rows take the existing FABLE_RETAIL_STLP_RB_GLOBAL_DECREMENT_SIZE_BODY / _INCREMENT_SIZE_BODY_PASS27, so the `_Rb_global<bool>` steps 0x004294E2 and 0x004292C0 that they emit equal retail. 0x00A2DD90, 0x00A2DC90 and 0x00B2F060 keep the unequal copies that HEAD's objects hold; no row gains one. `logs/copies.txt`.
No shared header is edited.

**Callers outside the kit** need no edit: they bind the right names already, or a stand-in of their own that the alias table resolves by address.

**Homes that change from strong to pick-any.** A template member is a pick-any COMDAT; the stand-ins were ordinary member functions.
Homes: 0x006E6650, 0x00835010, 0x00A20FE0, 0x00A7E730, 0x00BE0310, 0x006C3090, 0x006F00F0, 0x006DA140, 0x006856C0, 0x00565D50, 0x005662B0, 0x006E6F70, 0x00835560, 0x00A221B0, 0x00AD4480, 0x0056A170.

**Proof that the leaves are unchanged.** `logs/leafeq.txt`: every row's leaf against its HEAD object, and the pick-any copies that differ from retail (NEQ) at HEAD and now.

**Tests.** `logs/kit_tests.log`. The landed tests are unchanged. **Moves.** EXPECTED_MOVES.tsv.

## Landing

- Queue subject: land: B_TREEITER_2, iterator steps and insert functions of the map and set trees get their STLport names
- Body: 27 rows. Eleven iterator steps no longer have a stand-in name; the insert functions of the same trees name their tree and their element type.
