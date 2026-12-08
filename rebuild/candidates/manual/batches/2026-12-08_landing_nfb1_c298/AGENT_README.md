# runs/c298 (NFB1): the four vector<CHandleInfo> callee selves that hold account B's 0x00C298D0 (`acctB_c298`)

**Frees B's row 0x00C298D0** (std::vector<PKCHandleBasedMemoryPool::CHandleInfo>::_Insert_n) and its catch blocks 0x00C29A30 /
0x00C29A3C: after this run, every callee spelling its object emits is the self of the address retail calls, so landing it binds no
second name. None of B's addresses is touched here.

| row | self before -> after | toolset | flags before -> after |
|---|---|---|---|
| 0x00C28DC0 | `?_Xlen@?$vector@VCHandleInfo@...@std@@QBEXXZ` -> `...IBEXXZ` (protected) | **rtm-vs2003** | `/EHsc` -> `/EHsc /Gr /MD` |
| 0x00C29840 | `?_Ufill@?$vector@VCHandleInfo@...QAEPAV...` -> `...IAEPAV...` (protected) | **rtm-vs2003** | (none) -> `/EHsc /Gr` |
| 0x00C28FA0 | made-up `?fill_ENavigatorType@@YIXPAH00@Z` (no self_symbols line) -> `??$fill@PAVCHandleInfo@PKCHandleBasedMemoryPool@@V12@@std@@YIX...` | lane default | (none) -> `/EHsc /Gr` |
| 0x00C29340 | stand-in `?UninitCopy_Dword_00c29340@@YI...` -> `??$_Uninit_copy@PAVCHandleInfo@...U_Nonscalar_ptr_iterator_tag@0@@Z` | **rtm-vs2003** | (none) -> `/EHsc /Gr` |
| 0x01213450 / 0x01213459 | unchanged (`Unwind@...`; funclets of 0x00C28DC0, they `#include` its source) | **rtm-vs2003** | `/EHsc` -> `/EHsc /Gr /MD` |

The new selves are exactly the NAME_FIXES_QUEUE `acctB_c298` spellings (checked line by line).

## Form
Each row is now B's form: `#define FABLE_RETAIL_LIBPK_HANDLEINFO_DINKUMWARE`, `#include "libpk/PKCHandleBasedMemoryPool.h"` (the shared
header's existing opt-in, which includes the compiler's own `<vector>`), and one explicit instantiation of the row's leaf. No header
change. The HEAD sources redefined `PKCHandleBasedMemoryPool` locally (SHARED_HEADER_AVAILABLE: HEAD strict = HEADER_POLICY for 0x00C28DC0 /
0x00C29840, LEAF_MISMATCH for 0x00C29340), so a plain access/rename patch of the local models would not pass strict headers.
- `/Gr`: libpk's TU flags (B's 0x00C298D0 grades with `/EHsc /Gr`); fill and _Uninit_copy take `YI` only from it, and _Ufill's callee
  _Uninit_fill_n (0x00C294B0) is the `YI` spelling already bound in reloc_bindings.
- `/MD` (0x00C28DC0 and its funclets only): the genuine `<vector>` builds the message string through `basic_string<char>`; retail calls the
  MSVCP71 imports (`call [0x0143FF98]` / `[0x0143FFA0]`), which the headers emit only under `_DLL`. Without /MD the string ctor is compiled
  inline (105 v 112 bytes, NEQ). With it, 112/112 + the int3 (the row's existing `// Bounds:` rule).
- Genuine header file check: `_Xlen` / `_Ufill` are under `protected:` in Vc7/include/vector (lines 761..892); `fill` is in xutility
  (line 1133); `_Uninit_copy` (allocator + _Nonscalar_ptr_iterator_tag form) is in **`<memory>`** (line 75), not `<xmemory>` as the queue
  line's source text says (the spelling is unaffected).

## Toolset per row (item 1b)
Genuine VS .NET 2003 Vc7/include: extracted from `$S/vs2003/VisualStudio2003.zip` into the agent workspace, `sha1sum -c
tools/decomp_pipeline/libsig/vs2003_include.sha1`: 0 failures. The view `$S/wine/vc71rtm_vs2003` and `$S/sdk/vs2003/include` named in
GOTCHAS **do not exist in this container**; recipe (three symlinks):
```
mkdir -p $S/sdk/vs2003 && (cd $S/sdk/vs2003 && unzip -q $S/vs2003/VisualStudio2003.zip "VisualStudio2003/Program Files/Microsoft Visual Studio .NET 2003/Vc7/include/*" \
  && mv "VisualStudio2003/Program Files/Microsoft Visual Studio .NET 2003/Vc7/include" include && rm -rf VisualStudio2003)
mkdir -p $S/wine/vc71rtm_vs2003 && cd $S/wine/vc71rtm_vs2003 && ln -sfn $S/wine/vc71rtm/bin bin && ln -sfn $S/sdk/vs2003/include include && ln -sfn $S/wine/vs2003lib lib
```
- 0x00C28DC0, 0x00C29840, 0x00C29340 (+ the two funclets): **need the view** (marker `Compiler = 'rtm-vs2003'`). On the lane default
  (WinDDK 3790.1830 `<vector>`, VC6-era Dinkumware) the explicit instantiations do not resolve: no `_Xlen`, an iterator-form `_Ufill`, no
  `_Nonscalar_ptr_iterator_tag` (evidence/TOOLSET_clang.txt; checked with clang, not cl, which spins on a compile error).
- 0x00C28FA0: **lane default** (no marker). The WinDDK `<xutility>` has the same `fill` template; graded on the default view: MATCH PASS,
  strict and non-strict (GRADE_filldefault_*), and byte-equal on the VS 2003 view too.

## Gates (evidence/)
- **Grades** (vland `--recheck-landed`, strict = LANDVERIFY_STRICT_HEADERS + STRICT_LEAF):
  - HEAD non-strict: 0x00C28DC0 / 0x00C29840 RELOCATION_MATCH PASS, 0x00C28FA0 / 0x00C29340 MATCH PASS, funclets RELOCATION_MATCH PASS
    (GRADE_funcletshead_*: the HEAD funclets graded without the include overlay).
  - HEAD strict: 0x00C28DC0 / 0x00C29840 HEADER_POLICY, 0x00C29340 LEAF_MISMATCH, 0x00C28FA0 MATCH.
  - New (VS 2003 view: `FABLE_VC71=<view> FABLE_VC71_LIB=$S/wine/vc71/lib`), non-strict and strict: 0x00C28DC0 / 0x00C29840 RELOCATION_MATCH
    PASS, 0x00C28FA0 / 0x00C29340 MATCH PASS, 0x01213450 / 0x01213459 RELOCATION_MATCH PASS (funclet offsets 0x0 / 0x9 still hit). The
    funclets were graded with an include overlay holding the new 0x00C28DC0 source at `src/compiled/00/c2/` (their `#include
    "../src/compiled/..."`). No WARN lines.
- **relsym** (RELSYM.txt): the same 3 UNDEF lines per _Xlen object as HEAD (`??0exception@@QAE@ABV0@@Z`, `??_Glength_error` /
  `??_Glogic_error`); nothing new.
- **pk_all v HEAD** (GATES.txt): 0 NEQ, 0 new NEQ. GAINED = NOADDR STLport-free Dinkumware helpers (`_Construct`, `allocator::construct`,
  logic_error / length_error members) plus the EQ `_Uninit_fill_n` call.
- **pk_all with the four new selves simulated** (PK_AFTER.txt, `--addrs` PK_AFTER_addrs.tsv): 0 NEQ in the six objects.
- **Object-level gate** (CENSUS_c298.txt: every landed source naming PKCHandleBasedMemoryPool / CHandleInfo / _Uninit_copy / _Xlen / _Ufill,
  268 sources, catalog flags, 0 CLFAIL): the only other landed object defining a new spelling is **0x00C29C30** (push_back) — it emits
  `_Ufill ... IAE` (its model already declared it protected); with the selves simulated that copy is **EQ** at 0x00C29840 (PK_AFTER.txt).
  Positive control: 0x00C28E50's `_Xlen<CHeader*> QBE` found in 0x00C28E50 and its funclets 0x01213470 / 0x01213479. No
  RETAIL_DISCARDED.
- **B's object** (PK_B_00c298d0.txt, B's park50 source compiled on the view, not edited): with `/EHsc /Gr` (B's flags) its pick-any
  `_Xlen` copy is **NEQ** once 0x00C28DC0 is bound; with `/EHsc /Gr /MD` every copy (fill, _Uninit_copy, _Ufill, _Xlen,
  copy_backward, _Uninit_fill_n) is EQ. FLAGS.tsv F-NFB1-1: B's row should grade with `/EHsc /Gr /MD`.
- **Tracker** (TRACKER_c298.txt; selves, relabel and sources applied): exactly 2 moves (EXPECTED_MOVES.tsv). 0x00C28DC0 / 0x00C29840 stay
  agree_std.
- **land_check pre**: stops at the claim line (coordinator's); lcrest PASS (no T3 line, lock or open claim; RESULTS; stale: orig/ = HEAD,
  head payload fresh, HEAD graded + pk_head).
- orig/ = the main checkout's current files (6 / 6). No T3 line names any row (no T3_PULL).

## Table (TABLE_CHANGES.tsv): none
No reloc_bindings line targets any of the four addresses (main and worktree); the one line with a witness here,
`??$_Uninit_fill_n@PAVCHandleInfo...@Z 00c294b0 00c29840`, is unchanged (the new 0x00C29840 object calls exactly that spelling).
Retail callers (CALLERS.txt): 0x00C293A0 (_Buy) and 0x00C294F0 (not landed), 0x00C295B0 (landed; vector<CHeader*>::_Insert_n: its
call at 0x00C297E3 reaches 0x00C29340, an ICF fold of the `_Uninit_copy<CHeader**,...>` body; it has no table line, nothing to change),
and B's 0x00C298D0 / 0x00C29A3C.

## Catalog changes at landing
- CompilerFlags: 0x00C28DC0 `/O2 /Oy /W3 /EHsc /Gr /MD`; 0x00C29840, 0x00C28FA0, 0x00C29340 `/O2 /Oy /W3 /EHsc /Gr`; 0x01213450 /
  0x01213459 `/O2 /Oy /W3 /EHsc /Gr /MD`.
- `Compiler = 'rtm-vs2003'` on 0x00C28DC0, 0x00C29840, 0x00C29340, 0x01213450, 0x01213459 (needs MARKER.patch first). 0x00C28FA0 none.
- relabel.tsv: 0x00C28FA0 `_global::Fill_Elem0x4_00c28fa0` -> `std::fill`; 0x00C29340 `_global::UninitCopy_Dword_00c29340` ->
  `std::_Uninit_copy` (catalog Module `_global` -> `std` for both; source file names are the coordinator's).
- Tests: rewritten on the genuine templates through the shared header (pass patterns unchanged: `00c28dc0_TEST PASS`,
  `00c29840_TEST PASS`, `FILL_OK`, `00c29340_TEST PASS`); the funclets keep their tests.
- No descriptive_names line (plain std:: spellings, agree_std; Q57-2).

## To land
1. MARKER.patch (item 1b; the coordinator's `tools:` commit) and the VS 2003 view in the container.
2. This run (one batch, all six rows: the funclets compile the 0x00C28DC0 source).
3. Then B's 0x00C298D0 + 0x00C29A30 / 0x00C29A3C (with `/MD`, F-NFB1-1).
