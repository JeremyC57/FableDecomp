## Pass 33 selection

The packaged pair is selected from `owner-checks/bandit-gates63/00d0ee70/selected/00d0ee70.cpp` and `owner-checks/bandit-gates63/00d0ee70/selected/00d0ee70_test.cpp`. See SELECTION.tsv and the supporting records in that source directory. The earlier copies that changed are preserved in prior/00d0ee70/. Earlier probes below describe the original controls.

# Bandit Camp first area massacre

The packet tracker recorded stand-in splits at 0045019a and 00450c72, plus three differing copies. The constructor proposal addresses the second split. Only the two movie differences remain in the copy check.

Ego_r 00d134f0 and FableWin 03689a60 identify the NScript::CQ_BanditCampBossBattleScript member in the Leaf line. PDB_LOCALS.tsv records the Ego_d procedure and local names. The entry and its decoration stay unchanged.

The first version used a local movie counted pointer destructor declaration and the out-of-line scripted handle destructor. Its 30-byte deleting copy at 007e7520 failed the 87-byte retail comparison. Used the shared cleanup declaration from CCountedPointer.h, restored the implicit scripted handle destructor and expressed the final AllBandits iteration as a while loop as in the second-area watcher. With the original loop, T64 grew the watcher body to 2,216 bytes. With the while loop, T63, T64 and T65 each reproduce all 1,989 bytes and 84 fields. T63 still produces 30 bytes at 007e7520. T64 is the first working threshold, giving the retail 66 and 87 bytes at 007e74d0 and 007e7520.

The frozen CIndexBuffer label at 00450c72 and the T::Init decoration disagree with the allocator construction. Use the separate 00450c72 vector<unsigned long> proposal and 0046496f allocator-qualified erase proposal. The cleanup assignments below require joint review.

## Distinct cleanup targets

Retail calls in this member at fields +402 and +444 resolve to 0045019a. CheckAnyBanditsKilled at 00d032f0 has separate fields +251 and +279 targeting 0045151c. A direct E8/E9 scan from 00401000 through 01000fff found only those four references to the two targets. Both 14-byte bodies call free at 00bfea14 via +8. Ego_d names KilledCreatures in both callers. FableWin supplies the public vector<unsigned long> destructor at 0193bfe0 in a different STL build. This does not establish which native target represents the public destructor versus its base, or whether they are duplicate instantiations.

The two calls now have distinct proposed decorations. The later depth-one specialization of the public vector destructor avoids the five-byte jump seen in the older controls. See CLEANUP.md for the evidence and its limits.

## Verification and remaining hold

Stock 3077 reproduces the previous primary including the same ordered relocation names, kinds and addends. The fixture has no strong overlaps with landed functions. Four script tables account for 113 entries in SCRIPT_TABLES.tsv. FIELD_PROOF.tsv lists the shared thread and typed cast map respells at 00cb7940, 00cdbf70 and 00cdbfb0. The full old and new names appear beside the fields and in their companion BINDINGS.tsv files.

The standalone, cleanup and distinct controls and both script-port links pass 23040 cases each. Both thread and both cast links pass 768 cases each. The real thread owner polls StopRunning at frame boundaries. Cast links add the typed map owners and 00cd344a and the vector constructor and erase. LINK_SELECTIONS.tsv tracks inspected map symbols and object extents. For each selected entry we compared live code to the object and checked linked field values for symbols present in the map. Literal and internal label fields missing from the map were masked. Retail comparisons mask relocations. The movie rows below are known exceptions. LINK emitted the mixed .rdata attributes warning LNK4078.

FullDecomp pk_all gives 16 EQ, 39 NOADDR, two NEQ. The movie complete and deleting destructors at 006e7b80 and 006e7bd0 are 25 and 46 bytes against 66 and 87 retail. The deleting copy survives all eleven links. MOVIE_COPIES.tsv records four frozen objects with the same bytes, fields and COMDAT selection. This is diagnostic only. Removing the movie counted pointer specialization restores 66 and 87 but changes the primary to 1982 bytes and 82 fields. The compiler calls the whole movie destructor once in place of the counted pointer destructor, base vtable store and CBaseObject destruction. Keep held.
