# 012152d0 Unwind funclet of 0x00C425E0 (run 15, B12B): not graded, blocked on the parent (pool A row)
- An EH unwind funclet has no source of its own; landed funclet rows are a comment + `#include "../src/compiled/<parent file>.cpp"`
  (GOTCHAS 10/461/495/500; recheck.py --with-includers).
- Parent 0x00C425E0 (217 bytes; manifest name Hero_ProcessExperienceBlockParry, draft leaf ?DecodeXboxAdpcm@@YIJPBXKKPAXK@Z -- identity
  unsettled) is NOT landed and is POOL_A order 64 (B12A's pool, outside B12B's authority). Codex pass 23 best DIFFER(221v217):
  extra receiver LEA + scratch-order differences.
- Funclet bytes: lea ecx,[ebp-0x30]; jmp 0x00C5EFB0 -- they exist only once the parent's frame layout matches. 0 grades spent.
- Unblock: land 0x00C425E0 (pool A), then thin include + funclet_offset payload (GOTCHAS 461).
