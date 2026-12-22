# SR6: CThingSearchTools GetAllThings, list and vector members, libpk getters

34 rows, 47 route lines. No kit was built and no gate was run; every result below is a trial (try.sh, then recheck.py).

Names: 28 PROVEN, 6 DESCRIPTIVE (libpk: 00c28120 00c2f070 00c2f190 00c2f2b0 00c3ab20 00c3b0b0). PROPOSALS OK.
Routes: 42 TRIED_OK (one of them, 0055ecb0, is the self only), 5 TRIED_DIFF (2 OPEN, 3 with one differing pick-any copy).
HIDDEN.tsv: 36 lines at first; 30 were the right names; the last 6 are all 0083ebd0 (see ROUTES.tsv).

## Recipes that generalise
- Real type on the shared header, STL helper visible but out of line (OVERFLOW_OUTOFLINE, RESIZE_OUTOFLINE, PUSHBACK_NOINLINE,
  LIST_PUSHFRONT_NOINLINE). A bare declaration lets the argument escape and changes the caller.
- VC7.1 does not rely on register use across a COMDAT. If retail keeps a scratch register over a call, the callee was an ordinary
  function in the same TU: Option S unit (00c3ab20, 00c3b0b0, 0066bc10, 00657ba0, 0070d100, 00aeb060).
- Class-template helper called out of line (PKCAutoDelete::Release): in-class body with noinline gives a pick-any copy equal to the home.
- `#pragma optimize("", on)` after the last function of a size-mode TU keeps its pick-any STL copies in speed mode.
- NUISystem CComponent pointers in a speed-mode TU: FABLE_RETAIL_COMPONENT_COUNTED_POINTER_OWNERS_PASS32 gives the size-mode copies.

## Not clean
- 008a89d0 (0052b270): 280v276, the result vector stays unescaped in retail.
- 0092e950 (00725f10): 309v308, one lea against add in the box computation.
- 00599d5c: bytes match, strong copy gone; pick-any 00412330 differs from its home.
- 005e3c60, 005dd440: bytes match; pick-any 00471a09 CAnimationEntry::operator= is a speed-mode copy of a size-mode home.
- 005518e0, 00551bc0 pass, but keep the landed `#pragma inline_depth(0)` around one constructor; no natural cause found.

## Rulings needed
1. char_traits: shared header has `class` (V), PDBs have `struct` (U) 380 of 380. 36 landed selves are V. 0083ee10 needs U.
   A repo-wide change may be better than the opt-in STLP_STRING_TRAITS_STRUCT.
2. 0055ecb0 is file-local (anonymous namespace): Option S with 005615c0 and 00561dc0.
3. LIBPK_BANKRECORDS respells about 18 rows outside the lanes (list in ROUTES.tsv).

## headers.patch
Guarded opt-ins, except one reformatted line (SSampleIndexNode in libpk/CBankProcessor.h, same tokens).
CThingFilter_HasFreeActionPoint.h is a copy of SR11's new header: land it once. libpk/PKCAutoDelete.h is new.
CThingSearchTools.h is not changed.
