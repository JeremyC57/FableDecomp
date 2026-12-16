# PLAN4 agent A: state at handback, round 6 (2026-12-16)

S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad. Lane: $S/p4a. Earlier rounds: PAUSE_STATE_round5.md .. _round2.
Worktree: round 6 used $S/wt_p4a6 (removed at handback). `gate6.sh` and `vft2/env6.sh` point at wt_p4a6 (the plain gate.sh / env.sh at
wt_p4a5): recreate with `git -C /home/user/FableDecomp worktree add --detach $S/wt_p4a6 origin/FullDecomp`, or sed the path once more.

## Committed this round
| kit | commit | gate | tracker moves | state |
|---|---|---|---|---|
| P4A_E3E | d2a26bc44c | PASS on 6230625ce2 (run 2; run 1 PASS on 5ac9ddab16) | 11 (8 rtti_identified + 3 vftable datums split_fixable -> agree_pdb) | committed; reported to main; the coordinator lands it |

- Rows: slot-8 WriteToFile 0x00AA4C00 / 0x00AA4B50 / 0x00AA4B90; slot-1 GetChunkDescription 0x00AA7230 (its strong same-TU
  ??0CCharString stand-in body is gone; the test is rewritten); factories 0x00AA4C30 / 0x00AA4FB0 / 0x00AA5250 (header inline ctors) and
  0x00AC6180 (ctor out of line, so no vftable is emitted). Tables: 3 `??_7...ChunkRetail@@6B@` replaces.
- Yield 8 of 17 screened (47 %). Set aside with the measured blockers: 0x00AA59C0 (a gained 30 B ??_G + ??1 vs retail's 48 B inlined
  ??_G), 0x00AA5B30 (same shape plus nf311 / CArray ports), 0x00AC29C0 (port slots, no retail header), 0x00AC6290 (needs a ctor-row
  port). 0x00AAA0C0 not opened.
- After the landing the coordinator strikes alias1 x4, nf318 x4 and nf321 x4 (0x00AA4B50 / 0x00AA4B90 / 0x00AA4C00 / 0x00AA7230).

## P4A_E1U done (no build), reported to main
- `$S/p4a/e1u/README.md`, `E1U_RESULT.tsv`. All 117 NOT_LISTED come from grade.py running pk_all with no `--leaf`: the default leaf was
  the ??_G itself. With the row leaf: 5 NOHOME_EQ, 112 NOHOME_NEQ.
- Thin-row ready (vtgate2 OK on the emitter): 0x0098C390 (emitter 0x00987D50) and 0x00BDF740 (emitter 0x00BDD6B0).
- Blocked: 0x00A62F90 (slot 2 0x00A62F70 stand-in), 0x00B8B600 (ambiguous vftable), 0x00BB1DF0 (short table).

## Lane files
- E3E: ports `$S/p4a/e3e/new/` (+ `new/tests/`); lists `e3e/a1.list`, `a2.list`, `a3.list`, `kit.list`; `e3e/cmpall.sh LIST` (sources
  env6; VTG_EXTRA takes extra `address<TAB>symbol` self files); kit copy `$S/p4a/P4A_E3E/`; gate log `g_e3e_2.log`; dry `dry_e3e.log`.
- Live E3 member pool at 6230625ce2: `e3e/pool6.tsv` (address, class, self shape, header, retail branch, T3 col-2 hit, self, rtti
  name). Tracker dump `trk6/rec.json`.
- Lesson: a factory whose class has an out-of-line constructor emits no vftable, so its slot stand-ins never block it.
  Check where the constructor lives before listing slot blockers.

## Exact next step
- **Mixed kit (about 6 moves):**
  - the 2 E1 thin rows above (Option S thin row including the emitter TU, the 0x00AC1E90 pattern);
  - the unseen E3 rows: the CGameCameraManager::GetCameraManager pair 0x0069E1D0 (UBE const) / 0x0069E1E0 (UAE): one stand-in name at two
    addresses, row-local model plus the two virtuals; HEAD is already a local model, so HDR_AS_HEAD;
  - CIEngine::PeekGlobalAmbientColour 0x00B28B60 (`const CRGBFloatColour`, engine/CRGBFloatColour.h retail branch);
  - CEngineInternalPrimitiveMeshBase::GetMeshEffect 0x00BA8070 (CIVCountedPointer<CEngineMeshEffect>).
  - Not plain: 0x006C27D0 (a jmp to 0x006C2710, whose self ProcessHoverAnimQueue is in no PDB: identity first); 0x00A39C80 CWADFile::Clone
    (inline copy ctor; the vftable is emitted); 0x00BDC130 / 0x00BF3840 (the candidates/ headers declare them non-virtual).
- Else the class kits per the brief (0x00414F30, 0x00A87140, ...) or the round-4 header-add groups (claim headers first).
