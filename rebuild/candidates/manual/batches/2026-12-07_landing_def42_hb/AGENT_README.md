# runs/hb (DEF42 scope 1, the BEH lane's HEADER_REQUESTS): STLport 4.6 one-argument `mem_fun` and `bind2nd` opt-ins. Header only.

No rows. One header: `HEADERS/stlport/fable_containers.h`, the def lane's file (BRIEF_BEH50 routes it here). The change is add-only: two new
`#ifdef` blocks, 26 lines (`evidence/fable_containers.diff`).

| macro | where | what |
|---|---|---|
| `FABLE_RETAIL_STLP_MEM_FUN1_PTR` | after the `FABLE_RETAIL_STLP_MEM_FUN_PTR` block | STLport 4.6 `_function_base.h` `mem_fun1_t<_Ret,_Tp,_Arg>` (a class on `binary_function<_Tp*,_Arg,_Ret>` holding `_M_f`) and its `mem_fun(_Ret (_Tp::*)(_Arg))` overload |
| `FABLE_RETAIL_STLP_BIND2ND` | at the end of the file, inside the include guard | `#include "stlport/member_binders.h"`, the one STLport-original `binder2nd` / `bind2nd` in the tree, unconditional there |

- `binder2nd` is pulled in from `member_binders.h` rather than copied, so a TU never gets two definitions. Two orders are covered:
  - The TU includes `member_binders.h` first. It includes `fable_containers.h`, whose tail include is then guarded off.
  - The TU includes `fable_containers.h` first. Its tail include defines `binder2nd`, and a later `member_binders.h` include is guarded off.
- `member_binders.h` is not changed.
- Spellings come from FableWin.pdb:
  - `??$mem_fun@XVCThing@@_N@std@@...V?$mem_fun1_t@XVCThing@@_N@0@`
  - `??$bind2nd@V?$mem_fun1_t@XVCThing@@_N@std@@_N@std@@...V?$binder2nd@...`
  - `??$_For_each@PAPAVCThing@@V?$binder2nd@V?$mem_fun1_t@XVCThing@@_N@std@@@std@@...`
  - Both are classes (`V`). Ego_r has the `binder2nd` / `const_mem_fun1_t` family for other instances.
- FableWin spells `mem_fun` / `bind2nd` `YI`, which is the Lionhead `/Gr` default. Retail inlines both in 0x00525CD0. The new `mem_fun` is plain
  STLport text, like the existing `FABLE_RETAIL_STLP_MEM_FUN_PTR` overload, so a row built without `/Gr` emits a `YA` pick-any copy. That copy
  is NOADDR.

## For the BEH lane (0x00525CD0 CThingManager::OnLevelsUnload)
Define these macros, then include `stlport/fable_containers.h` and `stlport/fable_algorithm.h`:
- `FABLE_RETAIL_STLP_MEM_FUN_PTR`: the zero-argument `mem_fun_t`, for `mem_fun(&CThing::<0x005271B0>)`.
- `FABLE_RETAIL_STLP_MEM_FUN1_PTR`: new.
- `FABLE_RETAIL_STLP_BIND2ND`: new.
- `FABLE_RETAIL_STLP_FOR_EACH_BODY` (fable_algorithm.h): the inline `for_each` body.

Use `std::for_each` / `std::mem_fun` / `std::bind2nd`.

Probe (`x/p_mf1`, not a row): the landed row with its row-local functor templates replaced by these four macros and the `std::` names.
- The leaf compiles to retail's 69 instructions (`evidence/probe_00525cd0_mnemonics.txt` against `evidence/retail_00525cd0_mnemonics.txt`).
- pk_all (`evidence/probe_pk_00525cd0.tsv`):
  - The gained pick-any `??$for_each@PAPAVCThing@@V?$binder2nd@V?$mem_fun1_t@XVCThing@@_N@std@@@std@@@std@@YI...` reads EQ at the table
    target 0x00528720.
  - The one NEQ is the row's own stand-in callee body, `SaveThingsOnLevelReadyForUnloading` at 0x005252B0, unchanged from HEAD.
  - Everything else is NOADDR.
- The probe keeps the row-local `CThingVector` / `CLongVector` / `CThing`, so it proves the functors only. The vector / CThing / CThingManager
  header port is the BEH lane's.

## Gates
- hdrcheck2 (`evidence/HDRCHECK2.txt`): CHANGED stlport/fable_containers.h. `default=same` and `=same` for all 255 pre-existing macros. The two
  new macros print DIFF, as a new opt-in must.
- Includer compare (`evidence/INCLUDERS_PP.txt`):
  - Scope: every landed row and test that reaches the header directly or through another header, 24,969 files.
  - Each file is preprocessed (`clang -E -P`) with and without the overlay: 24,969 same, 0 DIFF.
  - The compare ran on the first text of the opt-in. The later edits stayed inside the `FABLE_RETAIL_STLP_MEM_FUN1_PTR` block (a comment, and
    a `FABLE_FASTCALL` added then removed). A 1,000-file sample re-run on the final text is in `evidence/INCLUDERS_PP_final_sample.txt`.
- No row in the tree defines either new macro, and no `__LINE__` / `abort` / static-assert use follows the first insertion point.
