# wfr3 landing (2026-12-02): closure pool C17, 2 binder rows, 1 naming move

Hand-back: `pending/2026-12-01_wfr3_handback/C17/` (28 units: 1 ported, 4 header_lane, 23 held; VERDICTS one reason each). Coordinator rulings are in COORDINATOR_RULING.md there.

## Unit u11 (target 0x00A043A0 `CInputEvent::GetJoystickPosition`)

- 0x005BC5C6 `NInventory::CTCInventoryBase::GetRightStickPosition` and 0x006894C0 move their CInputEvent model onto engine/CInputEvent.h (FABLE_RETAIL_CINPUTEVENT_ACCESSORS) and call the PDB `?GetJoystickPosition@CInputEvent@@QBE?AVC2DVector@@XZ` (Ego_r / FableWin) in place of the invented GetAnalogueVector / GetAnaloguePosition.
- **Coordinator hand fix (verifier block):** 0x005BC5C6 kept HEAD's row-local `class C2DVector { float x, y; }`. At landing it now includes engine/C2DVector.h and writes `out.X` / `out.Y`. The verifier's probe (`C2DVECTOR_PROBE_RESULT.txt`) showed this object equals the porter's (disassembly, relocations, .text md5, symbol set); land_all re-graded it.
- Gates: lander 2 landed; tracker exactly the 1 expected move; pk 0 NEQ; witness 2 of 2, control 2 of 2. Purity genuine.
- Table: 2 deletes (the invented spellings); the PDB pair is already tabled under 0x00A0DFC0. T3 nf296 0x00a043a0 closed.

## Move

0x00A043A0 split_fixable -> agree_pdb. agree_pdb is now 32,988.

## Ruling C17-R1: denied, u24 held

0x00BF8030 + 0x00BF84C0 would gain a `??1CLandscapeBackgroundLoadTask@@QAE@XZ` Any copy beside the NoDuplicates owner 0x00BF63E0 (definer link 0 -> 1 duplicate). The owner's form is the problem (retail `??_G` 0x00BF8C10 expands the destructor inline): re-port 0x00BF63E0 first, which also clears the duplicate HEAD rows 0x00BF8C10 / 0x00BF7F70 already make (C17-F6).

## Debt and follow-ups

- C17-D1 mock tests (R-WFB1-TEST); C17-D2/D3 the other row-local models kept, not probed (CInputManager, CPlayer, CTCBase; CProcessedInput, CInputProcessInventoryBase).
- The landed NF160 rows 0x00690480 / 0x00689C40 / 0x0068CAC0 keep the same row-local C2DVector; 0x00A043A0's line-4 comment still names the old caller spellings.
- C17-F1..F5 header lane (CMap::Clear, CIME::Shutdown, CMemoryBuffer::Copy family, CIndexedArray accessors, CLocalDetailPrimitiveMeshZSpriteBatch).
