# B_SH_UNIT_00657BA0: 18 rows, six small groups bind their real names

Account B link-first kit (B6), strong copies, wave 2. Built at b3d683586b. Gated at 4589b61bb4. No header edit.

**Fix.**

| Group | Home | Rows edited |
|---|---|---|
| libpk sample index | 0x00C3B0B0 SSampleIndexNode::GetKey | 0x00C3B0B0 (owner of the unit), 0x00C3B4D0 0x00C3B500 0x00C3B520 0x00C3B540 (Option S thin rows of it) |
| defstring | 0x007E3820 CPersistTraits<CDefString>::TransferIn | 0x007E3820 (strong becomes pick-any), 0x00F33480 |
| render position | 0x004BBF00 GetRenderPositionForThing | 0x004BC670 0x004BC800 0x004BD2E0 |
| betting | 0x007E5820 GetSubDef<CBettingDef> | 0x007E4E30 0x007E50C0 0x007E5680 |
| scorpion | 0x008C5A50 GetSubDef<CScorpionKingBattleDef> | 0x008C44B0 0x008C4680 0x008DA2E0 |
| anim file | 0x00AAFE50, 0x00AAFD90, 0x00AAFD10, members of vector<CMatrix3x4> | 0x00AAF800 0x00AAF850 |

The homes in the middle column that are not in the right one are right at HEAD and are not edited.

**Names.**
- 0x007E3820 takes references and 0x00F33480 is a private virtual (EAE): Ego_r.pdb and FableWin.pdb.
- 0x007E50C0 is CTCBetting::GetBet, not GetBetText: Ego_r.pdb and FableWin.pdb. Its one-source line in descriptive_names.tsv goes. The file name stays.
- 0x004BBF00 is in the global anonymous namespace in both PDBs; three callers declared it elsewhere.
- 0x00AAF800 is C3DAnimFileSequenceChunk::AddMatrix(const CMatrix3x4&): Ego_r.pdb and FableWin.pdb, and landed 0x00A4FD70 calls it so.
- 0x00C3B0B0 and its four callers are descriptive names: libpk is in no PDB. They are the names libpk/CBankProcessor.h declares for landed 0x00C3B0C0, 0x00C3B0E0 and 0x00C3B440. DESCRIPTIVE.tsv has one line for each.

**Notes.**
- 0x00C3B0B0 defines strongly only itself and the functions of its four thin rows, so no declaration kit is needed first.

**Proof.** Every edited row grades MATCH or RELOCATION_MATCH, and its graded function equals HEAD's under the respelt names (LEAFEQ.tsv). Copies of other landed homes: `logs/HOMECMP.txt`.

**Census.** The residual-text census was run for rows without a cache entry at HEAD: 0x00429A79 0x00429A85 0x00429B52 0x005BAB9D 0x006CF480 0x0077CBE0 0x007B8680 0x00858A20 0x008C9FE0 0x008D99B0 0x0094FFF0 0x009500E0 0x00950A30 0x00951D60 0x00954CD0 0x0096A7A0 0x00972340.

**Left.**
- 0x008D9E30 still calls 0x008C5A50 by a stand-in name; another kit (B_SH_EFFECTSDEF_1) edits that row.
- Label files keep their old lines.

**Moves.** EXPECTED_MOVES.tsv (11).

## Landing
- Queue subject: `land: 18 rows of six small groups (libpk sample index, CDefString transfer, betting, scorpion king, render position, anim file) bind their real names, 11 tracker moves`
- Body: `Link-first (account B, B6, strong copies wave 2, kit B_SH_UNIT_00657BA0): row-local models give way to the shared headers; the four sample-index comparators become thin rows of 0x00C3B0B0; 0x007E3820 becomes pick-any. Leaves unchanged, no header edit. Built at b3d683586b.`
