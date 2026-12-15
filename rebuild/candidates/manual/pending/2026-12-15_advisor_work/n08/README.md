# Naming kit n08: six callers bind the functions retail calls (the CAIStateGroup_MazeBase constructor; CWorldMap::GetThemeSizeZAt)

Staged and gated; nothing landed. In-place respell of six landed rows (`OWNERS.tsv`); no new row, no table change, no tracker move (the binders it fixes were never in
the table; the census binder sets of 0x00900720 and 0x0063A390 become one spelling each). Source:
Codex Q5 (`../../2026-12-15_codex_answers/q5/IDENTITY.tsv`, lines 0x00900720 and 0x0063A390), checked again from the exe here. Codex's
claims were treated as claims; every verdict below has two sources.

## 0x00900720 is CAIStateGroup_MazeBase::CAIStateGroup_MazeBase (5 binders were calling it CAIStateGroupBehaviourBase)
- **Bytes.** 0x00900720 stores vftable 0x0128C1AC; 0x009009A7 (the landed CAIStateGroupBehaviourBase ctor) stores 0x0128C444.
- **RTTI.** 0x0128C1AC is `.?AVCAIStateGroup_MazeBase@@`. The five constructors 0x00900760 / 0x00900792 / 0x009007F9 / 0x0090085D /
  0x009026B5 each `call 0x00900720` and store 0x0128C1E8 / 0x0128C224 / 0x0128C29C / 0x0128C314 / 0x0128D0DC, whose RTTI names
  MazeRangedCombat / MazeDefensiveMeleeCombat / MazeTutorialBattle / MazeTutorialBattleRespondToLightning / MazeTeleport, each with
  direct base `CAIStateGroup_MazeBase` (base class array read from the exe).
- **Landed self.** 0x00900720's self is `??0CAIStateGroup_MazeBase@@QAE@XZ` (Ego_r + FableWin).
- **Change.** Each row's local base struct is renamed CAIStateGroupBehaviourBase -> CAIStateGroup_MazeBase, and the row gains its
  full `// Leaf:` line (strict leaf needs it). The tracker did not see these five binders (they were never in the table), so no
  tracker move; the census binder set of 0x00900720 becomes one spelling.

## 0x0063A390 is CWorldMap::GetThemeSizeZAt (0x0063B0F0 was calling it GetGroundSizeZAt)
- **Order.** Ego_r lists GetGroundSizeZAt then GetThemeSizeZAt (both 135 bytes); retail 0x0063A300 then 0x0063A390 are both 135
  bytes; FableWin has the same order. Both landed selves are those PDB names.
- **0x0063B0F0** `CWorldMap::GetHighestThemeSizeZInArea` calls 0x0063A390 eight times: the theme sibling, as its own (PDB) name says.
  The row declared the callee as GetGroundSizeZAt; respelt to GetThemeSizeZAt (declaration + eight calls).
- **Not changed: the inlined block helper.** The row also inlines 0x0063A7E0 under the name `GetThemeMinCameraSizeZOffsetAt(const C2DCoordI&)`,
  which is 0x0063A5F0's landed self; 0x0063A7E0's landed self is `GetThemeSizeZAtBlock` (Ego_r + FableWin), token for token the inline's
  body. Respelling it is byte-equal, but the inline is also emitted as a pick-any COMDAT that clashes (LNK2005) with the strong landed
  definer, at HEAD with 0x0063A5F0 and after a respell with 0x0063A7E0, and the owner link compares LNK2005 names without the rename
  map. Left as landed with a naming-queue comment; `FINDINGS.tsv` F2.

## Held back from this kit (coordinator decision): 0x006CD9C0 / 0x006CD9E0
Retail `CGroundNavigatorExternalInterface::GetTerrainHeightAt / GetThemeHeightAt` are `push pos ; ecx = Creature ; call 0x004C79E0 ;
ecx = eax ; call 0x0063A300` (resp. 0x0063A390). 0x004C79E0 is `?PeekWorldMap@CThing@@IBEABVCWorldMap@@XZ` (landed self; Ego_r order
GetWorldMap 0x004C9570 / PeekWorldMap 0x004C9580 / PeekPlayerManager 0x004C9590 = retail 0x004C79D0 / 0x004C79E0 / 0x004C79F0), so the
rows' `CThingCreatureBase::Lookup(pos)->CTerrainResult::GetHeight()` stand-ins are `Creature->PeekWorldMap().GetGroundSizeZAt(pos)`.
A respell built and proved byte-equal (objeq_rename PASS on both), but PeekWorldMap is protected (`I`) and no public accessor exists in
any PDB name set, so the caller needs a `friend class CGroundNavigatorExternalInterface` in CThing that no PDB can show (MSVC PDBs carry
no friend records: 0 LF_FRIENDCLS in Ego_r's type stream). RULINGS Q5 forbids such a friend, so the rows stay as landed, and the three
stand-in table lines (Lookup at 0x004C79E0, GetHeight at 0x0063A300, GetHeight_0063a390 at 0x0063A390) stay. `FINDINGS.tsv` F1.

## Gates (`land_check.sh` = r10's advisor gate + t04's 7c + 7d; last line `ADV_N08_GATES_PASS`; results `logs/land_check.log`)
- Regrade of the six owners (strict leaf; all six are `HDR_AS_HEAD.txt` rows: their local models read HEADER_POLICY at HEAD too, with
  the same warnings), byte purity, pk_all (no NEQ gained), vtgate2, **7c** rename equality per owner (`RENAME.tsv`), owner link with
  `OWNER_DEFINERS.txt` (the landed definers of both old and new names), residual-binder census, tracker moves == `EXPECTED_MOVES.tsv`
  (none), booking. `reloc_bindings.tsv` unchanged.

## Landing
Independent of n03-n07 (disjoint rows).

    KIT_DIR=rebuild/candidates/manual/pending/2026-12-15_advisor_work TAG=adv \
      bash tools/decomp_pipeline/linux_lane/lane_tools/coordinator/c32/land_followon.sh n08 \
      "land: six callers bind the CAIStateGroup_MazeBase constructor and the CWorldMap theme-height functions retail calls (naming kit n08)" \
      "Codex Q5 identity lines re-checked from the exe: RTTI bases, call targets and PDB order; bytes and relocations equal under the rename."
