# PLAN4 agent A: state at handback, round 5 (2026-12-16)

S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad. Lane: $S/p4a. Earlier rounds: PAUSE_STATE_round4.md, _round3, _round2.
Worktree: round 5 used $S/wt_p4a5 (removed at handback). `gate.sh` and `vft2/env.sh` point at wt_p4a5: recreate it with
`git -C /home/user/FableDecomp worktree add --detach $S/wt_p4a5 origin/FullDecomp`.

## Committed this round
| kit | commit | gate | tracker moves | state |
|---|---|---|---|---|
| P4A_E3C | e91cae1c7d | PASS on 94738da0e7 (run 3) | 10 (8 rtti_identified + 2 split_fixable -> agree_pdb) | landed 5e9604f3d4; nf309 struck |
| P4A_E3D | 0cf2f9c15a | PASS on 40f2a809a0 (run 3) | 16 (15 rtti_identified + vftable datum 0x0129E1F8 -> agree_pdb) | committed; reported to main; the coordinator lands it |

- Screened 10, closed 8 (80 %): IsRunnable x4, 0x00BCFCB0, Copy 0x004E0A00 / 0x004EAD02 (Option S of 0x004EAD07), 0x009FC540.
- Probed, not built: factories 0x00AA4CD0 / 0x00AB9CE0 (byte-EQ; blocker = vtgate2 slot 10, 0x00AA8460's stand-in self).
- Open with the coordinator: strike T3 nf309 0x009FC170 after E3C lands; the ruling whether E3 continues (E3D below) or A goes to E1U.
- Run 1 lesson: a HEAD source with no `// Leaf:` line silently skipped my comment-anchored replace -> LEAF_MISMATCH. Grep every port for
  `^// Leaf:` before staging. Run 2 lesson: do not copy a sibling row's `#pragma optimize("s",on)` into a port whose HEAD had none (7d align).

## Lane files (E3C)
- Ports `$S/p4a/e3c/new/*.cpp` (incl. the two factory probes, not staged), test `new/tests/`; lists `e3c/*.list`.
- `e3c/cmpall.sh LIST`: e3b's, plus compile-failure detection and an undefined-symbol diff (`e3c/usyms.py`).
- Kit copy: `$S/p4a/P4A_E3C/`; gate logs `g_e3c_3.log` (pass), `g_e3c_1.log`, `g_e3c_2.log`; dry run `dry_e3c.log`.

## E3D (coordinator-approved after E3C)
- Screened 23, closed 15 (65 %): the nf422 three (0x00AA76B0 / 0x00AA76C0 / 0x00AA8460), CChunkedFileChunk::GetAsSuperChunk 0x00AA7630 /
  0x00AA7640, and 10 of the 18 CreateNewInstance factories.
- Open with the coordinator: after E3D lands, strike nf422 (the 0x00AA76B0 / 0x00AA76C0 / 0x00AA8460 line), nf320 / nf321 0x00AA8460,
  and nf324 x4.
- Lane: ports `$S/p4a/e3d/new/`, the factory transform `e3d/xform.py ADDR CLASS VFT HEADSRC OUT` (it needs a `class X : public CChunkedFile*`
  line and no stand-in slot names), slot listing `e3d/slots_all.txt`, kit copy `$S/p4a/P4A_E3D/`, gate logs `g_e3d_3.log` (pass).
- Lesson: a VT_ACCEPT `logs/vt_<a>.expected` must be the gate's own `vt_<a>.txt`; the gate strips only a `<hex>.obj ` prefix.

## Exact next step
- **P4A_E3E (small, about 6 moves):** respell the slot-8 WriteToFile `_Methods` rows 0x00AA4C00 / 0x00AA4B50 / 0x00AA4B90
  (C3DMeshFileXMappingInfoChunk / XBoundingSphereChunk / XBoundingBoxChunk), then their factories 0x00AA4C30 / 0x00AA4FB0 / 0x00AA5250 by
  xform.py (their local classes are `...Retail`-named like 0x00AA4B00's: check each shared header's retail branch for an inline ctor first).
  The other 5 set-aside factories (0x00AA59C0, 0x00AA5B30, 0x00AAA0C0, 0x00AC29C0, 0x00AC6180) need their slot-0 / slot-1 / slot-7 stand-ins
  first (README of P4A_E3D lists them).
- Else **P4A_E1U** (no build) and the class kits per the brief.
