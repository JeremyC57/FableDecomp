# MC2_WB_1: CQ_NewOakValeIntroScript::WatchBarrels 0x00DBE890

Gate: (origin/FullDecomp 348e0450be, 2026-12-19): KIT_MC2_WB_1_GATES_PASS. regrade 1/1 RELOCATION_MATCH with PASS (strict headers +
strict leaf); pk_all EQ 2 NOADDR 14 NEQ 0; no vftable object; strong-definition pre-check 0 clashes; link 0 LNK2005/LNK1169; moves 0/0
(the address already carries its PDB spelling). Log: logs/land_check.log.

## The row
- 0x00DBE890 ?WatchBarrels@CQ_NewOakValeIntroScript@NScript@@QAEXXZ, 647 B, RELOCATION_MATCH at the base flags (`/O2 /Oy /W3`), test PASS.
  Ego_r.pdb 0x00DE7C90 + FableWin.pdb 0x03806A40. It was on hold (FABLE_HOLDS): the body matched except which returns expand
  ~vector<CScriptThing> 0x008AC970 (596 v 647 bytes); inline_depth pragmas, /d2inlT sweeps and a do-while form did not fix it.
- The fix is the lesson of the Nymph and Roth Mains: read the loop head from the FableWin Debug donor. The main loop is the generated
  `if (false) {} else for (;; Game.NewScriptFrame()) { T; ... } T;` (donor 0x03806B4F: `xor ecx,ecx; je` round a for(;;) whose exit runs
  the trailing terminate check at 0x03806D43), and the first wait is `while (!(count > 0))` (donor 0x03806A9E). With the donor's head the
  compiler makes retail's own choice at every return: expanded at the first wait's return and the function end, called at the other two.
  No pragma, no flag.
- pk: the two vector<CScriptThing> copies (ctor 0x008AC5A0, dtor 0x008AC970) grade EQ. Shared headers only (engine/CQ_NewOakValeIntroScript.h,
  no header change).

## Names
- PDB spellings throughout; locals are descriptive (listed in the row).

## Landing
- Queue subject: `land: MC2_WB_1, the Oakvale intro's barrel watcher comes off hold, 1 row (missing-code kit MC2_WB_1)`
- Body: `Adds CQ_NewOakValeIntroScript::WatchBarrels 0x00DBE890 (Ego_r + FableWin, 647 bytes): the first broken barrel is a bad deed, the second-to-last drops a gold coin, the last three before it spawn stag beetles; RELOCATION_MATCH at the base flags with a passing test. The loop head is the generator's if (false) {} else for (;;) form the FableWin donor shows, which is what settles where the vector destructor is expanded.`
