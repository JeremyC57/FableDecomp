# runs/zt (agent DEF8, 2026-12-06): 0x007EA290 CTCTargeted::IsZTargetable onto the PDB spelling (NAME_FIXES_QUEUE PRIORITY def10)

land_scripted run dir, 1 row, worktree wt_DEF8 83198efed4. Callee of held 0x0062AE50 (DEF7 b2).

| row | old self | new self | sources |
|---|---|---|---|
| 007ea290 | ?CTCTargeted_IsZTargetable@@YI_NPAVCTCTargeted@@@Z (free stand-in, local padded struct) | ?IsZTargetable@CTCTargeted@@QBE_NXZ | Ego_r.pdb (donor 0x007E44D0) + FableWin.pdb name sets; reloc_bindings binds it at 0x007EA290 (witness 0x006A84F0) |

- **Form:** the shared engine/CTCTargeted.h retail branch (FABLE_RETAIL_CTCTARGETED, members TargetingFlags +0x0C / Targetable +0x10 from Ego_r)
  with its existing FABLE_RETAIL_CTCTARGETED_ISZTARGETABLE_DECL opt-in (landed by row 0x00805600). No header change, so no hdrcheck2. The test drives
  the member through a raw 0x18-byte buffer (the polymorphic class is never constructed).
- **Grades (evidence/):** HEAD strict: SHARED_HEADER_AVAILABLE (non-strict MATCH PASS); new MATCH PASS non-strict and strict (headers + leaf).
- **Checks:** pk_all HEAD 0 NEQ / new 0 NEQ (evidence/pk_*); relsym 0 problems; vtgate 0 vftables; land_check pre: evidence/land_check_pre.md.
- **Tracker (measured):** 007ea290 split_fixable -> agree_pdb (EXPECTED_MOVES.tsv; gen/trk.py symlink sandbox, no other move).
- **Note for the coordinator (not changed here):** the header's non-DECL inline `IsZTargetable()` (`#else` branch, used by rows without the DECL opt-in)
  tests `TargetingFlags & 4`, while the retail body tests TargetingFlags != 0, Targetable and bit 0x20; that inline is a caller-side model of a
  different retail check (`test byte ptr [eax+0Ch],4` at 0x006AA982), not this function. Also: 0x00AC7030 COptimisedFace::IsDegenerate lives in a file
  named CTCTargeted_IsZTargetable_00ac7030.cpp and its manifest row's parameter column says `CTCTargeted *` (file-name / manifest metadata only).

- **R522-7 (rename or port, per row):** see $A/R522_7.tsv; every row here: 007ea290 PORT;  ports use existing opt-ins only, no header edited. Stale check re-run against repo HEAD 000d368a5e: orig/ unchanged.
