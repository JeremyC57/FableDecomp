# ESCALATE 0x00BDC510 CEngineLandscapeMap::UpdateForeground (FIX5, 2026-12-10)

Status: near match. About 30 quick grades were used, inside the 50-grade budget, before escalating.

The near-match source is `00bdc510_nearmatch.cpp`. Under ruling RN-FIX1-1 (a) it carries local Ego_r models of CEngineLandscapeMap and CEngineLandscapePatch, and it uses the shared SSE helper (grade retail_asm).

## Defect 1: the oracle extent is short (needs a coordinator ruling or catalog fix)

The `rebuild/oracles/auto-re-candidates.tsv` row gives the length as 1131 bytes. That length ends on the first byte of the epilogue `add esp,0x3c`.

The retail exe shows the real end (verified with `tools/fwdis.py retail 0xbdc960 48`):

| Address | Instruction |
|---|---|
| 0x00BDC979 | `pop ebx` |
| 0x00BDC97A | `add esp,0x3c` |
| 0x00BDC97D | `ret` |
| 0x00BDC97E, 0x00BDC97F | `int3` padding |
| 0x00BDC980 | next function, GetEdgeStrip |

The true extent is therefore 1134 bytes (0x46E). No build can match the 1131-byte oracle: every correct build is 1134 and will grade `DIFFER(1134v1131)`. This is the GOTCHAS line 299 case.

To check against the corrected extent, I graded with a local QLEN=1134 option. It reads the extent from the retail exe and asserts that the 1131-byte catalog oracle is its prefix. On that check, our bytes equal retail beyond the oracle's end, including `add esp,0x3c ; ret`.

## Defect 2: one operand pair at 0x00BDC6F7 (the new[] count) differs

| | Instructions |
|---|---|
| Retail | `mov edi,[esi+0x10] ; imul edi,[esi+0xc]` (PatchGridHeight first) |
| Ours | `mov edi,[esi+0xc] ; imul edi,[esi+0x10]` (PatchGridWidth first) |

The two encodings are the same length, so this changes no other bytes. Against the 1134-byte extent, every other instruction is equal once relocations are normalised.

These variants were tried, and all gave identical bytes:
- `W*H` and `H*W` as an inline expression;
- a local of type `long`, `unsigned long`, `int` or `const long`, placed after the stream;
- a `(unsigned long)` cast;
- the size expression at the first site rewritten three ways;
- a nested `if (!Patches) { if (MapFileEntry.get()) }`;
- an if / else-if / else chain;
- a patch-reference loop.

Two hoists changed more than they fixed:
- Moving the count to the top of the `!Patches` block made the new[] site H-first but flipped the first site and changed register allocation.
- Moving the count before the stream changed register allocation (built 1120 bytes).

FableWin.pdb 0x02CC7860 writes every product as `PatchGridWidth * PatchGridHeight`. 0x00BF36C0 has a single caller, this function. Whatever VC7.1 used to choose the operand order here lies outside the product expression and has not been found.

## Table work this row would need when it lands

- Add `??_UCEngineLandscapePatch@@SIPAXIPAVCMovableResource@@@Z` -> 00bf36c0.
- Add `?Initialise@CEngineLandscapePatch@@QAEXPAVCEngineLandscapeMap@@JJ@Z` -> 00bf3700. The landed self row is `?Init@C@@QAEXHGG@Z`, so this needs a NAME_FIXES line.
- Add `??0CEngineLandscapePatch@@QAE@XZ` -> 00bf3a10.
- Add `?LoadHeader@CEngineLandscapePatch@@QAEXAAVCMemoryDataInputStream@@@Z` -> 00bf3a90.
- Add `?UpdateForeground@CEngineLandscapePatch@@QAE?AW4LS_LOADING_STATUS@@V?$CCountedPointer@VCBankFileAsyncEntry@@@@@Z` -> 00bf4220.
- Add `?StaticMapLoadingPriority@@3JA` -> 0139a728. It is bound today as `?g_HighLoadingPriority@@3W4EThreadedFilePriority@@A` with witness 00be0420, so this is a NAME_FIXES lead.
- GPLandscapeRenderer at 0x01436EA8 is already bound (witness 00beae50).
- When this row lands it needs a TABLE_CHANGES `delete` of `?DAT_01436ea8@@3PAEA 01436ea8`, witness 00bdc510. Per the coordinator, fix3_r1 landed in main (a037fa096c) with a hand rewitness that moves this line to witness 00bdc510. My worktree (d3a089b370) predates that landing and still showed witness 00be8920.

## Verified and inferred

Verified:
- Retail extent of 1134 bytes (disassembly of the retail exe).
- Built bytes match the corrected extent everywhere except defect 2 (q.py with QLEN=1134).
- The count-0 path: VC7.1 sends `new (this) CEngineLandscapePatch[0]` to global `operator new[](4)`, and `delete[]` of a null-count array to global `operator delete[]`. Our build reproduces both.

Inferred:
- The retail layout of CEngineLandscapeMap after TexturePalette (MemoryFreeingLocked at +0x5C, IsDynamic at +0x5D). This is supported by the matching bytes.
