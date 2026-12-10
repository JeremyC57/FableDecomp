# r1_patch_loadforeground (agent FAB1): 0x00BF3B60 CEngineLandscapePatch::LoadForegroundPatch

HEAD DIFFER(825v1480) under a stand-in leaf -> **RELOCATION_MATCH, test PASS, non-strict and strict**, in plain C++: no `__asm`, no
intrinsic, no `volatile`, no pragma, no compiler flag, no bare `__forceinline`. Base: wt_BEH69 (main d3a089b370). 13 grades used of 60 (5 q.py + 8 vland; the last 4 re-ran the gate after comment-only edits).

## What changed
- `rows/00bf3b60.cpp`: re-authored on the shared headers in FableWin statement order; leaf is the PDB spelling (private `AAE`,
  `CCountedPointer<CBankFileAsyncEntry>` by value).
- `tests/00bf3b60_test.cpp`: new behaviour test compiled from the row itself (8 cases; PassPattern unchanged).
- `HEADERS/engine/CMemoryDataInputStream.h`: FIX4's default-off opt-in `FABLE_RETAIL_CMEMORYDATAINPUTSTREAM_READCONSTDATA_FORCEINLINE`
  (taken unchanged from its escalation overlay; allowed by the coordinator's correction to BRIEF_FAB1).
- `HEADERS/engine/CEngineWaterRenderer.h`: new default-off opt-in `FABLE_RETAIL_CENGINEWATERRENDERER_FOREGROUNDPATCH_INLINE` on the default
  (flattened) branch: inline bodies of `LoadPatch` (FABLE_FORCEINLINE) and `DeleteForegroundPatch`. Bodies only, no layout change.
- `TABLE_CHANGES.tsv`: 4 adds (StaticMapLoadingPriority, CLandscapeLayerMesh operator new / ctor / LoadForeground), all PDB spellings.

## The three residues FIX4 left, and what closed each
1. **Two FAILED cleanup tails** (inline `~CCountedPointer` at new-null / AllocVirtual-null, the COMDAT 0x009C9FC0 at LoadForeground-fail /
   water-null). This is c2's per-site inline score, `(c/f + 6c)/7 < 74`, with c = 47 for the destructor: retail's split needs site
   frequency f <= 0.199 at the two called sites and above it at the other five. Measured with the c2 tracer (tools/binl, diagnostic):
   | site | water inlines only (c1/c2 trace: FIX4's loop shapes) | this row | retail |
   |---|---|---|---|
   | return SUCCESS (has meshes) | .5 inline | .5 inline | inline |
   | return LOADING | .25 inline | .25 inline | inline |
   | layer new-null | .625 inline | .3125 inline | inline |
   | LoadForeground fail | .3125 inline | **.1562 called** | called |
   | AllocVirtual null | .625 inline | .375 inline | inline |
   | water null | .78 inline | **.0938 called** | called |
   | final SUCCESS | 2.34 inline | .2812 inline | inline |
   Two source facts give those frequencies, both read off FableWin's debug code:
   - the layer loop stands under the for-scope idiom `if (0) ; else for (...)`: FableWin 0x02DFC57E has `xor eax,eax ; je ; jmp` in front of
     this loop (what `#define for if (0) ; else for` leaves in a debug build; FableWin.exe has that prefix about 4,500 times: 3,231 with a
     near jmp, 1,268 with a short one, e.g. 0x02DF96AB in LoadTextures). It halves the loop's frequency. No landed row spells it yet: first use.
   - the id loop is a `while (layer)` (FableWin 0x02DFC907 has no such prefix), which does not leak the loop frequency into the code
     after it, where the `for` FIX4 wrote does.
2. **ReadEBOOL / water block order**: not a knock-on of 1. FableWin calls two CEngineWaterRenderer members there
   (`if (WaterPatch) DeleteForegroundPatch(&WaterPatch); WaterPatch = LoadPatch(this, Map, patch_stream);`); retail expands both. Written
   through those inlines the block matches (Map loaded before the reads = the argument evaluated before the expanded body; the double
   null test = the caller's `if` plus `delete`'s own).
3. **AllocVirtual register tie**: the memory manager is reached through the inline accessor `GetMemoryManager()` (FableWin calls it at
   this site), not the member.

## C++ spelling decisions
- `if (0) ; else for (...)` is written out in the row at the one loop; the row defines no macro and redefines no keyword.
- `LoadPatch` is FABLE_FORCEINLINE in the opt-in: with the forced ReadSLONG pair inside it c2 costs the plain-inline body 223 and rejects
  it at every frequency, where retail expands it. `DeleteForegroundPatch` is plain inline (c = 22, accepted).
- `ReadConstData` plain inline is rejected here (c = 63, f = .25, score 90); retail expands it, hence FIX4's opt-in.
- `CCountedPointer<CBankFileAsyncData>::operator=` is called out of line (0x009A4440) through the existing
  FABLE_RETAIL_CCOUNTEDPOINTER_ASSIGN_DECL_ONLY, as FIX4 had it.
- CEngineLandscapePatch, CLandscapeLayerMesh, CEngineLandscapeMap: local Ego_r models under RN-FIX1-1 option (a) (quarantined headers);
  CTemporaryBuffer: local (no shared header). No new stand-in where a shared header exists.

## Landing
- No order dependency: the row also grades RELOCATION_MATCH PASS (ns + strict) on the worktree table plus this run's 4 adds with the
  worktree headers plus this run's two (evidence/GRADE_new_alone_*.txt). FIX4 r2's add of the AAE leaf (witness 00bf4220) is the same spelling.
- `engine/CMemoryDataInputStream.h` and `engine/CEngineWaterRenderer.h` are not changed by any pending FIX run (checked FIX2 r3/r4, FIX3
  r1..r5, FIX4 r1/r2 HEADERS). FIX5's runs were not inspected (its dir is off limits): if one changes either header, merge the opt-in blocks.
- 0139a728 gains a second spelling until `g_HighLoadingPriority` callers are respelt (NAME_FIXES.tsv).

## Inferred (not proven)
- That retail's source used a `for` macro: the debug-build prefix (here and about 4,500 times in FableWin.exe) is the evidence; the macro text is in no PDB.
- That retail's LoadPatch / ReadConstData were expanded by some mechanism other than a force-inline keyword: unknown; c2's default
  heuristic rejects both, so the opt-ins force them.
- EXPECTED_MOVES come from nstat.py on a table copy, not from the tracker.
## Verified
- Grades, test, pk, ppid, purity, pairs: evidence/GATES.txt. Inline frequencies and scores: read from c2 at its decision function.
- 0x00BF5A30 (landed as CWaterPatchMesh::CreateFromStream) is byte-EQ with this header's CEngineWaterRenderer::LoadPatch COMDAT (NAME_FIXES.tsv).
