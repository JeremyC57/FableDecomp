# 012139e3 Unwind funclet of 0x00C2CBD0 (run 15, B12B): not graded, blocked on the parent
- An EH unwind funclet has no source of its own: VC7.1 emits it while compiling the parent's try-state table. Landed funclet rows
  are a header comment + `#include "../src/compiled/<parent file>.cpp"` (GOTCHAS line 10/461/495/500; recheck.py --with-includers;
  example rebuild/src/compiled/01/21/global_Unwind01210a00_01210a00.cpp).
- The parent 0x00C2CBD0 (132 bytes; manifest name CQ_GuildTrainingPreMeleeScript_Initialize, draft leaf ??0CEventScript@@QAE@PAUCScriptOwner@@@Z --
  the identity is itself unsettled) is NOT landed: no file under rebuild/src/compiled/00/c2/. It is pool B order 48, 1 grade on record,
  Codex pass 23 best DIFFER(132v132) with 10 non-relocated bytes (owner-load permutation).
- The funclet bytes (frame slot [ebp-0x10] / [ebp+4], member offsets +8 / +0x38, destructor targets) only exist once the parent
  matches; grading the funclet now just regrades the parent. So: 0 grades spent here this run.
- Unblock: land 0x00C2CBD0 (pool B order 48), then this row is the thin include of the landed parent file with leaf Unwind@012139e3 and the
  funclet_offset payload (GOTCHAS 461, NF109 mkpay2.py). Settle the parent's name first (CEventScript ctor vs CQ_GuildTraining... Initialize).
- Parent 0x00C2CBD0 is pool B order 48 (B12B's own pool, not named in run 15): the coordinator should schedule the parent and these four funclets together; delete this file once it lands.
