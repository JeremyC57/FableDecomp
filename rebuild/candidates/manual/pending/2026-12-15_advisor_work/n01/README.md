# Naming kit n01: the two signed 64-bit helper calls, __alldiv in DetectCpu 0x00C52E40 and __allrem in CTCVolumeContainmentTracker::FrameUpdate 0x00785B40 (respell)

Staged and gated; nothing landed. In-place respell of two landed rows (`OWNERS.tsv`); no new row, no table change, no tracker move.
Callee-identity audit lines: `../t03/CALLEE_IDENTITY_AUDIT.tsv` (`__aulldiv` at 0x00F3FC50, `__aullrem` at 0x00BFEC30, both WITNESS_WRONG).

## Finding (two sources each)
- **0x00F3FC50 is `__alldiv`, not `__aulldiv`.** It is a toolchain_library oracle row proven by `libsig/lib_verify.py` as `__alldiv`, and the
  table line of witness 0x00C3FD20 binds `__alldiv` there. `__aulldiv` is 0x00BFEE00 (table witness 0x00A3ADD0; Ego_r orders `__aullshr`,
  `__alloca_probe_16`, `__aulldiv`). DetectCpu divides `MeasureCpuFrequency()` (an `unsigned __int64`, landed self `?MeasureCpuFrequency@@YA_KXZ`)
  by 1000000; retail calls the signed helper, so the dividend is an `__int64` there. The row now casts it (`(__int64)MeasureCpuFrequency()`),
  which keeps MeasureCpuFrequency's own spelling.
- **0x00BFEC30 is `__allrem`, not `__aullrem`.** Library-proven oracle row and table witness 0x00937B10; `__aullrem` is 0x00BFEBB0 (table
  witness 0x00770E80; Ego_r orders `__aullrem`, `__allrem`). FrameUpdate's `(uid + CWorld::GetFrame()) % interval` is signed in retail, so
  the local `uid` is an `__int64` (CThing::UniqueID itself stays the PDB's `unsigned __int64`).

## Change
- `global_DetectCpu_00c52e40.cpp`: the cast, and the header comment's callee line (`__alldiv 0x00F3FC50`).
- `CTCVolumeContainmentTracker_FrameUpdate_00785b40.cpp`: `__int64 uid` with a one-line reason (the header comment already said `__allrem`).

Bytes unchanged. The helper relocation changes name in each object (`RENAME.tsv`, column 3 = the owner it applies to). In DetectCpu VC7.1
also numbers its jump-table label one higher (`$L697` -> `$L698`: a storage-class-3 compiler-local symbol at the same value 0x408, the only
other difference); the map carries it so step 7c compares everything else exactly.

## Gates (`land_check.sh` = r10's advisor gate plus t04's step 7c; last line `ADV_N01_GATES_PASS`; results `logs/land_check.log`)
Regrade of both owners with their tests (strict leaf; strict headers for 0x00C52E40, while 0x00785B40 is in `HDR_AS_HEAD.txt`: its local models of CMainGameComponent / CWorld / CTCBase / CTCVolumeContainmentTracker are the landed row's and read HEADER_POLICY at HEAD too; a port onto `engine/*.h` is a separate job), byte purity, pk_all (no NEQ gained over HEAD), vtgate2, owner link
(7b), **7c rename equality** (`tools/objeq_rename.py`, per owner), tracker moves == `EXPECTED_MOVES.tsv` (none), booking.

## Landing
Independent of every other kit (no table line, no shared header). `reloc_bindings.tsv` unchanged.

    KIT_DIR=rebuild/candidates/manual/pending/2026-12-15_advisor_work TAG=adv \
      bash tools/decomp_pipeline/linux_lane/lane_tools/coordinator/c32/land_followon.sh n01 \
      "land: DetectCpu and CTCVolumeContainmentTracker::FrameUpdate call the signed 64-bit helpers __alldiv / __allrem by name (naming kit n01)" \
      "Callee-identity audit: both rows bound the unsigned helper names at the signed helpers' addresses; bytes unchanged, relocations equal under the rename."
