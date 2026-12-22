# VT_CURES: four rows whose class tables become right in every slot

Compiled here: all 12 drafts match retail (3 MATCH, 9 RELOCATION_MATCH). The own function of the four rows has the same bytes and the same relocation names as at HEAD.
The class-table check says GATE2 OK for all four with the eight names below in the tables (logs/vtgate2.txt). All slots with both names: slots.tsv.

## Verdict per table
| row | table | slots | at HEAD | with the drafts |
|---|---|---|---|---|
| 00b012e0 | CPSCRenderMesh 0129f96c | 32 | BAD | OK |
| 00b1dfd0 | CPSCDecalRenderer 012a09bc | 32 | BAD | OK |
| 004dc737 | CTCStockItem 01240c1c | 28 | BAD | OK |
| 00afb7c0 | CPSCRenderSprite 0129f67c | 32 (1 at HEAD) | BAD | OK |
| all four | CEnginePrimitiveHandle 0122f598 | 1 | BAD | OK (114 bytes, equal to the home 0041c500) |

## (a) Headers (header.patch; declarations only, off by default)
- engine/CPSCRenderMesh.h: NEW file. The class had no shared header; 19 landed rows model it locally. Members Ego_r.pdb, all overrides of the table. No includer but 00b012e0. Later edits of the other rows must use it.
- engine/CPSCDecalRenderer.h: _OVERRIDES (destructor, slots 9, 23, 28). The rest was there under _ALLOC and _ADDTOBOUNDINGSPHERE.
- engine/CPSCRenderSprite.h: _OVERRIDES (destructor, slots 17, 28). The rest was there under _ALLOC and _BOUNDING_PASS24.
- engine/CTCStockItem.h: _OVERRIDES (constructor, destructor, slots 8, 9, 21, 22, 23) and _PRIMHANDLE (the member with its class instead of 8 bytes).
- engine/CDecal.h: _AGE (GetLifetimer, IncrementLifetimer, Update; FableWin.pdb inlines, bodies read in FableWin.exe). For 00b1db00 only.
- All 56 landed sources and tests that include one of the last four preprocess to the same text as before.

## (b) Landed rows with a wrong name (seven are referenced only by tables, nobody binds their old names; 00b1ffc0 has one caller, 00b1ffa0, through a private alias that stays)
| row | right name | sources |
|---|---|---|
| 00af29c0 | ?StartUpdate@CPSCBase@NParticleEngine@@UAEXABV?$CParticleUpdateParameters@KK@2@@Z | FableWin; the overrides in Ego_r have the same signature |
| 00af29d0 | ?Update@CPSCBase@NParticleEngine@@UAEXAAVCParticleSystem@2@ABV?$CParticleUpdateParameters@KK@2@AA_N@Z | FableWin; the same |
| 00b1db00 | ?Update@CPSCDecalRenderer@NParticleEngine@@UAEXAAVCParticleSystem@2@ABV?$CParticleUpdateParameters@KK@2@AA_N@Z | Ego_r, FableWin |
| 00b1ba10 | ?WriteBinary@CPSCDecalRenderer@NParticleEngine@@UBEXAAVCDataOutputStream@@@Z | Ego_r, FableWin |
| 00b1b810 | ?DatabaseCopy@CPSCDecalRenderer@NParticleEngine@@UAEXABVCPSCBase@2@@Z | Ego_r, FableWin |
| 00afe480 | ?GetGUIName@CPSCRenderSprite@NParticleEngine@@UBE?AVCCharString@@XZ | Ego_r, FableWin |
| 007f5070 | ?FrameUpdate@CTCStockItem@@UAEXXZ | Ego_r, FableWin |
| 00b1ffc0 | ??1CPSCDecalRenderer@NParticleEngine@@UAE@XZ | Ego_r, FableWin |
- 00b1ffc0 is no slot: the deleting destructor in slot 0 calls it. Its landed name lacks the namespace, so the name would stay open in the link.
- 00b1db00 follows FableWin.exe's debug body statement for statement; the landed text read local models of four classes.

## (c) Slot rows not landed under any name
None. The 19 "(no landed name)" lines of VT_CURES.tsv for 00afb7c0 are landed, with right names in their `// Leaf:` lines.
The kind column is right for the other three rows; for 00afb7c0, slots 6, 8 and 9 also need the names of (b). Slot 0 is not in the list, but it was wrong too (the destructor was not declared, or not the right one).

## Order and overlaps
1. 00af29c0 stands in 8 class tables and 00af29d0 in 6; one kit with the rest is simplest.
2. 004dc737, 00afb7c0, 00b012e0, 00b1dfd0 are also rows of PRIMITIVEHANDLE_LOCAL and PRIMITIVEHANDLE_DTOR; 00b1ffc0 is in B_PRIMHANDLE_1 (kp1/A.txt, under its old name). These texts include that cure. No row in two kits.
   The table check passes without 00b1ffc0, so it can stay in B_PRIMHANDLE_1 with this text.
3. The deleting destructors 00b05ad0, 00b1ffa0, 00afe5a0, 004de431 keep stand-in names; the check compares bytes there. Optional later: thin rows of the four constructors.
4. 00b1ffc0 becomes compiler-generated (pick-any, it was strong): the conditions for implicit destructors apply.

## Read or inferred
- Read: tables, names, call targets (calltargets.py: 200 references, 0 BAD, 1 without a binding = DeleteDecal, see tables.tsv). Compiled: everything above.
- Not done: the full gate, the link step, the row tests (their files are unchanged and include no row source).

STATUS: READY
