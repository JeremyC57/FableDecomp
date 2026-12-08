# 012139db Unwind funclet of 0x00C2CBD0 (run 15, B12B): not graded, blocked on the parent
- An EH unwind funclet has no source of its own: VC7.1 emits it while compiling the parent's try-state table. Landed funclet rows
  are a header comment + `#include "../src/compiled/<parent file>.cpp"` (GOTCHAS line 10/461/495/500; recheck.py --with-includers;
  example rebuild/src/compiled/01/21/global_Unwind01210a00_01210a00.cpp).
- The parent 0x00C2CBD0 (132 bytes; manifest name CQ_GuildTrainingPreMeleeScript_Initialize, draft leaf ??0CEventScript@@QAE@PAUCScriptOwner@@@Z --
  the identity is itself unsettled) is NOT landed: no file under rebuild/src/compiled/00/c2/. It is pool B order 48, 1 grade on record,
  Codex pass 23 best DIFFER(132v132) with 10 non-relocated bytes (owner-load permutation).
- The funclet bytes (frame slot [ebp-0x10] / [ebp+4], member offsets +8 / +0x38, destructor targets) only exist once the parent
  matches; grading the funclet now just regrades the parent. So: 0 grades spent here this run.
- Unblock: land 0x00C2CBD0 (pool B order 48), then this row is the thin include of the landed parent file with leaf Unwind@012139db and the
  funclet_offset payload (GOTCHAS 461, NF109 mkpay2.py). Settle the parent's name first (CEventScript ctor vs CQ_GuildTraining... Initialize).
- Parent 0x00C2CBD0 is pool B order 48 (B12B's own pool, not named in run 15): the coordinator should schedule the parent and these four funclets together; delete this file once it lands.

## B12B run 16: MATCHED (vland funclet slice RELOCATION_MATCH PASS)
- Parent 0x00C2CBD0 matched this run (owner as CEventScript's own member; opt-in FABLE_RETAIL_LIBPK_EVENT_SCRIPT_OWNER_MEMBER).
- Source 012139db.cpp = header comment + #include "../src/compiled/00/c2/CEventScript_CEventScript_00c2cbd0.cpp" (row-folder copy under
  src/ so it resolves from the overlay before landing). payload.json carries funclet_offset (block +0x0/+0x8/+0x10/+0x1b), flags /EHsc.
- The 1 fg grade logged here is the whole parent vs the funclet (fg cannot slice funclets: DIFFER(132v8) by construction); the real
  grade is the vland self-check with funclet_offset (vland.log). Funclet jmp targets: db ~CScriptRoot 0x00C2C700, e3 ~PKCTRList<CEvent>
  0x00C2CD90, eb ~CEventContainer 0x00C2D030, f6 ~CFlagOverride 0x00C147D0 (COMDAT copies all EQ retail).
- Test 012139db_test.cpp (the parent fixture, PASS line renamed) PASS under vt.py.
