# C32X run y1n: new row 0x0053E9A0 NUISystem::CScrollingViewport::ProcessEvent (Codex pass 32, held by OWN:004fab10)

Leaf `?ProcessEvent@CScrollingViewport@NUISystem@@UAEXW4EEvent@2@@Z` (Ego_r + FableWin; the CObserver secondary-base slot 1). Source:
Codex's, unchanged.

## Test port
Codex's test used linker symbol aliases, which are banned in a row test. It also ran the real CMouseCursor rows. The
port (`tests/0053e9a0_test.cpp`) makes these changes:
- It defines FABLE_TEST_LINK_SUBJECT on the row's define / include set, and links the row object.
- It calls ProcessEvent directly as a qualified, non-virtual call. The compiler passes the CObserver subobject as `this`, as the slot does.
- It adds host models of CManager::GetInstance 0x0041E5F2 (returns the fixture manager) and CManager::GetUIScale 0x0041CF47. The scale
  model returns the scale that Codex's screen set-up rule gives for the case, so the scaled box cases stay.
- It drops one sub-check: the one that ran the real CMouseCursor::GetPosition / GetSize rows, which are other rows and not linked here.

Kept: all four events, the 7 x 7 point grid round the box, scroll direction, the listening-viewport result, the call trace, and the no-cursor
path. 6,272 cases: 512 inside, 1,056 outside, 3,136 scroll events. PASS.

## Gates
| | plain | strict | test |
|---|---|---|---|
| 0x0053E9A0 | RELOCATION_MATCH | RELOCATION_MATCH | PASS (links-row) |

- pk: 1 EQ / 15 NOADDR, no NEQ. Purity genuine / genuine. No banned text. objcheck9: 0 bad. No warnings.
- **Link:** at HEAD, 1 duplicate (ContainsPoint against the HEAD owner's selection-1 copy). With y1's new owner object: 0 duplicates
  (evidence/LINK_with_y1.txt).

## Landing files
- TABLE_CHANGES / CATALOG_CHANGES / BOUNDS / NAME_FIXES / DESCRIPTIVE_CHANGES: none.
- **DEBT:** R-HOSTMODEL.

## Tracker
No move: 0x0053E9A0 is already agree_pdb. Base a851b52337.

## T3
T3_PORT_QUEUE: no line (my UNITS line OWN:004fab10).

## Landing order
After y1.
