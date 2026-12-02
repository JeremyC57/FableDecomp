# WM4OPIN notes (unit OPIN: NEW 0x00700AE0 + owner 0x004538EB, 2026-12-02)

## What the wfm2 draft did, and the retail facts
- **Retail.**
  - GetOpinions (0x00700AE0, 1322 bytes) builds two local COpinionSets and calls their constructor out of line, `call 0x004538EB`.
  - 0x004538EB is a 33-byte size-optimised frame-pointer body: `push ebp ; mov ebp,esp ; push ecx ; push ecx`, the 0.0f and allocator temporaries at [ebp-8] / [ebp-1], then `call 0x004516E7`.
  - So the linker kept the copy from a /Os TU, and the GetOpinions TU's own /O2 copy was discarded.
- **Our build.**
  - The row's TU emits the inline constructor as a pick-any COMDAT. Under the row's /O2 it is 40 bytes, a leaf-referenced NEQ (R502-2).
  - The wfm2 draft wrapped its whole `#include "engine/CTCCreatureOpinionOfHero.h"` in `optimize("s",on)` / `("y",off)`. That reshaped six COMDATs to get one right.

## Fix, one deliberate change at a time
1. **Header** (HEADERS_OPIN.diff, +18 / -0).
   - The new nested opt-in FABLE_RETAIL_COPINIONSET_CTOR_SIZE_BODY under CTOR_INDEX keeps the `__declspec(noinline)` declaration, makes it `inline COpinionSet();`, and defines the body after the class inside `optimize("s", on)` ... `optimize("", on)`. This is the NF184 CAnimInit form, marked Fidelity: scaffolding.
   - Measured on the row: without the define, exactly one COMDAT differs (`??0COpinionSet` 40 v 33); every other symbol, the leaf included, is RAW_EQUAL.
   - With it, the copy is RAW_EQUAL to the ported owner, relocation symbol included.
2. **Row.**
   - Dropped the three pragma lines around the include and added the define.
   - Dropped the dead FABLE_RETAIL_CTCVILLAGEMEMBER; no header reads it.
   - The row text is otherwise the wfm2 text; it grades strict RELOCATION_MATCH with every other symbol unchanged.
3. **Owner 0x004538EB.**
   - The row-local `class COpinionSet` and its strong out-of-line definition are replaced by the engine header (CTCCREATUREOPINIONOFHERO + SERIALISE + DEF_CLASS_BASE + CTOR_INDEX + SIZE_BODY).
   - The nf86 / nf88 placement helper `new (where) COpinionSet;` makes the TU emit the COMDAT.
   - The TU's own `optimize("s",on)` moves after the include (nf189).
   - Leaf RAW_EQUAL 33 bytes, NoDuplicates -> Any; gains `??2@YAPAXIPAX@Z` (EQ 0x00405C10) and the hashed helper.
   - First attempt: without FABLE_RETAIL_DEF_CLASS_BASE, CDefPointer.h's `#error` made Wine cl hang under vland (5 x 180 s TIMEOUT). A direct cl run showed the error (F-WM4OPIN-3).
4. **Tests.**
   - The owner's stand-in test (`struct OpinionSet` over std::vector) is replaced by a real test on the engine header. It has an instrumented stub for the declaration-only fill constructor (arguments, `this`, call count) and runs the row's own helper.
   - NEW test: the pragma lines are removed in both copies of the row text, and `values[0]` is now 1.75f, so the crime branch's -1.5f is observable. The wfm2 data clamped it away and a mutation of that constant passed.

## 0x00701750: the GetOpinions definer link pair (R-WFM4-5)
- **The finding.** Link B (new owner + 36 HEAD objects + NEW) adds one strong pair: `?GetOpinions@COpinionReactionManager@@...` NEW v landed 0x00701750 GetThingOpinionOfPlayer.
  - That row defines a made-up "visibility-only stand-in" body of GetOpinions (138 bytes, strong). It does this so c2 sees a same-TU callee that keeps no address of the set.
  - The wfm2 definer check missed it because it read self_symbols / `// Leaf:` lines only.
  - Census: the only definer in rebuild/src/compiled.
- **Probe 0, declaration-only in 0x00701750** (work only, lock taken then released).
  - The leaf becomes 254 v 227 bytes.
  - With the callee unknown, `&opinions` escapes, so c2 keeps the three `_Vector_base` zero stores before `malloc` and stores `_M_start` / `_M_end_of_storage` separately. Retail and the stand-in sink them past malloc.
- **Option S probe 1, plain inline constructor in the shared TU.**
  - Retail 0x00701750 expands the constructor (0x0070178D `push 14h ; call malloc ; ... five zero stores`) while GetOpinions calls 0x004538EB, so one TU needs a plain inline constructor that GetOpinions declines to expand.
  - Header copy without `__declspec(noinline)`: GetOpinions expands it. DIFFER, the same 1322 bytes but the body is inlined at +0x209 instead of the call, and 0 calls remain.
  - Dropping NOINLINE on the fill constructor as well: the same.
- **Option S probe 2, /d2inlT40 on that form.** GetOpinions calls the constructor twice, but PeekTC<…> (3 instances), HasTC and the leaf all change. DIFFER.
- **Stopped after two probes.** Landing order adds a second problem: UNITS lands before NEW, so a thin 0x00701750 cannot include NEW's file.
- **Ruling.** Asked the coordinator. R-WFM4-5 rules it R3 debt (COORDINATOR_RULING.md): DEBT line 2, FOLLOWUP F-WM4OPIN-1.

## Names
- NEW self: Ego_r / FableWin `?GetOpinions@COpinionReactionManager@@ABEXPBVCTCCreatureOpinionOfHero@@AAVCOpinionSet@@PBVCTCOpinionSource@@@Z` (agree_pdb), already bound by 0x00701750.
- Callees are all landed self spellings: 6 agree_pdb (0x004538EB, 0x0045EF2D, 0x00681790, 0x006817C0, 0x007009D0, 0x007EE540), `_free` agree_std, and LowerBound 0x004365B0 at the R-WFM4-4 split.
- Owner self: `??0COpinionSet@@QAE@XZ` (egor + fablewin), unchanged.
- No DESCRIPTIVE line and no catalog relabel are needed.

## Not done / left as is
- The landed includers 0x00678760, 0x00771660 and 0x00701750 keep their differing `??0COpinionSet` pick-any copies. Each compiles byte-identically before and after; DEBT line 3, F-WM4OPIN-2.
- 0x004516E7's split (binder 0x00453210's `GetLookDirHelper` stand-in) is pre-existing and unchanged.
