# wchar_t pilot on 0x00A03CB0 CInputEvent::SetAsCharPressed (NF496, 2026-11-29; evidence only, nothing lands)

## Question
Both PDB name sets spell the parameter as native wchar_t: `?SetAsCharPressed@CInputEvent@@QAEX_WN@Z`. The landed row spells
`unsigned short` and grades `?SetAsCharPressed@CInputEvent@@QAEXGN@Z`, registered best-evidence:pdb-name-wchar-mangling. Can one row
reach the PDB spelling with the same bytes? The row has no landed caller.

## Method
- The row was locked and its row sources prechecked (work/pre_wp.log). The landed test was graded without its own precheck in this
  pilot. That is a gap against the precheck rule; it is the unchanged NF495 standalone model, and it PASSed under VC7.1.
- The HEAD payload came from recheck.py (sandbox root). Each variant is a copy of that payload, graded by vland `--recheck-landed`
  (own LANDVERIFY_WORK, timeout 900).
- Objects were compared with nf.coff: every non-debug section (`.drectve`, `.text`), its bytes, characteristics and relocations, plus
  the external symbol set.

| variant | source change | flags | grade | defined symbol | object v HEAD |
|---|---|---|---|---|---|
| HEAD | none | base | MATCH PASS | `...QAEXGN@Z` | - |
| p0 (control) | none | + `/Zc:wchar_t` | MATCH PASS | `...QAEXGN@Z` | identical (no rename needed) |
| p1 | parameter and store spelled `wchar_t` | + `/Zc:wchar_t` | MATCH PASS | `?SetAsCharPressed@CInputEvent@@QAEX_WN@Z` | equal under the one rename G -> _W |
| p2 | parameter and store spelled `__wchar_t` | base | MATCH PASS | `?SetAsCharPressed@CInputEvent@@QAEX_WN@Z` | equal under the one rename G -> _W |

- p1 and p2 were graded with the payload's leaf set to the new full symbol (a first run with the HEAD leaf graded "the largest
  function", the same function).
- The control p0 shows that the flag alone changes nothing: a row that spells `unsigned short` stays `G`. The flag only matters where
  the source says `wchar_t`.

## What a per-row change touches
- **`__wchar_t` spelling (p2):** VC7.1's built-in native type, available without the flag.
  - It touches only the row's own text, and no shared header.
  - It is already the idiom in engine/CFontBank.h (`typedef __wchar_t FableFontWideChar`, opt-in FABLE_RETAIL_PASS22_STREAMING_FONT_CTOR).
  - It suits rows whose wchar_t is in their own local model: a self, or a callee declared locally.
- **A per-row `/Zc:wchar_t` (p1):** it changes every `wchar_t` in the TU, shared headers included. This part is analysis: no row
  that depends on these headers was compiled.
  - A grep finds 28 headers that mention `wchar_t`; after stripping `//` comments, 27 spell it in code. engine/CSubtitleRenderer.h
    has it in a comment only.
  - Code spellings: fable_string.h, fable_gfmain.h, fable_registry.h, fable_system.h, fable_visual_boot.h,
    stlport/fable_string.h, stlport/fable_map.h, stlport/fable_containers.h, stl/_alloc.h, candidates/build_number_compiled.h,
    and the engine headers CInputEvent, CInkeyBuffer, CWStringParser, CWParsedItem, CWideStringOperators, NUISystem_CText,
    NUISystem_CEditBox, CFontBank, CStaticFontBank, CStreamingFontBank, CFrontEndManager, CAFile, CDebugManager, CDriveManager,
    CManager, CProgressDisplay and SubtitleDrawGlobals.
  - **fable_string.h:**
    - CWideStringData's storage is spelled `std::basic_string<unsigned short>`, so the flag does not change that template.
    - Its wchar_t-spelled members would flip to `_W`: the `(const wchar_t*, long)` constructor, `Append(wchar_t)`,
      `PeekStringData()`, and the `wchar_t*` text pointer.
    - `PeekStringData` returns `Data.c_str()` (an `unsigned short*`) as `const wchar_t*`. Whether VC7.1 accepts that under the flag
      was not tested. A clang syntax pass of fable_string.h in native-wchar_t mode is clean.
  - **STLport:** stlport/fable_string.h and stlport/fable_map.h branch on `_NATIVE_WCHAR_T_DEFINED`. stlport/fable_containers.h has
    wchar_t scalar traits only under the opt-in FABLE_RETAIL_STLP_NATIVE_WCHAR_TRAITS.
  - **Link split:** a flagged row that calls a wchar_t-spelled member binds the `_W` spelling while the landed definer is compiled
    `G`. That stays a split until the definer moves too.
- **Catalog:** no landed row carries `/Zc:wchar_t` in CompilerFlags today (0 of 4,291 flag lines).

## For the owner
- Retail TLC was built with native wchar_t: the PDBs spell `_W`.
- **Option A, per row `__wchar_t`:** byte-equal and PDB-exact, with no header change. Leaf rows like this one could land one by one
  under the normal gates, since a row with no landed caller has no binders. Rows whose callers bind the `G` spelling move as units.
- **Option B, a global `/Zc:wchar_t`:** the faithful build setting. It needs an equiv_check of every landed row and the shared-header
  opt-ins above, because every wchar_t-spelled member and COMDAT name in those headers changes at once.
- **Option C:** keep the registered best-evidence `G` spellings (today's ruling).
- One flag decision covers the family (NF305 Q3); no per-row T3 line is proposed.
