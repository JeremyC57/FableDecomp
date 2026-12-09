# run alc2 (agent NFB31, 2026-12-09): the two SDK-private alc queries onto ?...@CSalOpenAL (2 rows, self-only)

**Needs at landing:** HEADERS/engine/CSalOpenAL.h (B's header; +18 v run eaxb's header, +106 v main af5aa756af; 0 lines removed or changed;
one new default-off macro `FABLE_RETAIL_CSALOPENAL_ALC_QUERIES`), relabel 2, DESCRIPTIVE_NAMES 2 (each replaces the row's `style` line),
self_symbols by the lander. TABLE_CHANGES, HAND_TABLE_CHANGES, CATALOG_CHANGES, T3_PULL and EXPECTED_MOVES are empty.
**Base:** wt_BEH69 = main af5aa756af, stacked on runs ool3, src3, lst3, eaxa, eaxb (header only). Land after them, or rebuild HEADERS from
the new base (the add is evidence/HEADER_DIFF_v_base.txt).
**Base check at hand-back (files of the main checkout, no git):** those five runs are on main; main's engine/CSalOpenAL.h is byte-equal to
run eaxb's HEADERS (this run's base) and main's two row sources equal orig/. The gates ran in the worktree with the five runs stacked,
which is that state as far as these rows, the header and the tables of my runs go; rerun land_check on the landing tree.

| row | self (old -> new) | body |
|---|---|---|
| 0x00C55A10 | `?IsDeviceExtensionPresent@CAudioContext@@QAE_NPBD@Z` -> `?IsALCExtensionPresent@CSalOpenAL@@AAE_NPBD@Z` | m_pIsALCExtensionPresent +0x24, "alcIsExtensionPresent" 0x012B8BC4, device +0xFC; false when the export is missing; result == 1 |
| 0x00C55A60 | `?GetDeviceString@CAudioContext@@QAEPBDJ@Z` -> `?GetALCString@CSalOpenAL@@AAEPAEH@Z` | m_pGetALCString +0x28, "alcGetString" 0x012B8BDC, device +0xFC |

Both members become **private** (SDK access `AAE`), which is why their mangled names change access letter as well as class.

## Why the run is closed with two self rows
Neither has a retail call site or an absolute reference (evidence/CALLERS.txt); no table line targets them, names the old spellings or
has them as witness (evidence/CENSUS.txt). They relocate only to their string and the GetProcAddress import (the alc entry points are
always resolved from the module's export table, never through alGetProcAddress), so they bind nothing of the stand-in model.

## Names (one source: inferred, not proven)
Basis `one-source:gamecoda-sdk` (evidence/SDKCMP.txt, bounded): IsALCExtensionPresent 67 / 67 bytes, 27 / 27 instructions; GetALCString
50 / 50, 18 / 18; 0 structural, 1 layout-only each. Each is the only SDK member of its shape (single candidate in the leads file).

## Header (B's engine/CSalOpenAL.h; add-only, default off; tell account B: wraps two opaque lines B wrote)
`FABLE_RETAIL_CSALOPENAL_ALC_QUERIES` (needs CODA_OPENAL_BUFFER_PASS26): declares the two private members after B's friend line, names
the slots `m_pIsALCExtensionPresent` +0x24 / `m_pGetALCString` +0x28 in place of B's `Opaque024[8]`, and the device handle `m_pDevice`
+0xFC in place of the last 4 bytes of B's `Opaque0f4[0x0c]`; both of B's lines are wrapped in `#ifdef ... #else ... #endif`, not changed.
The device slot exists only on the path where DIMENSION_PARAMS_PASS31 and FABLE_RETAIL_CSALOPENAL_EAXGET are off: **do not define the
macro with either** (the rows would not compile: m_pDevice undeclared). `m_pDevice` is a descriptive member name (the SDK object gives
offsets, not member names). Proof: logs/ppid.txt (24 includers `same`, control: the run rows DIFF), evidence/B_ROWS_REGRADE.txt (21 of 21
landed row includers PASS ns and strict in a sandbox root, no overlay).

## Landing caution
The rows reach engine/CSalOpenAL.h through engine/CSalOpenALVoice.h (RN-NFB30-1).

## Not clean / inferred
- One-source names (the SDK). The slot and device member names are descriptive. That the SDK Create path is where retail expands these
  two in line is inferred (not checked).
- Tests are the HEAD standalone tests, unchanged, PASS; they still spell their local model `CAudioContext`.
- HEAD's strict grade shows LEAF_MISMATCH on both (bare payload leaves); the new rows give full symbols.

## Gates
evidence/GATES.txt.
