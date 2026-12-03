# UNITS/GUILDSEAL (P50AUDIT, park50 audit fix, 2026-12-03): 0x0064A9C8 NPlayerGui::CDrawGuildSeal::DisplayNextMessage

One row + one add-only header opt-in (HEADERS_GUILDSEAL.diff against the current rebuild/include/stlport/fable_thing_bitset.h;
HEADERS/ holds the full new header). Lock P50AUDIT. Land the header first, then the run.

Audit finding (block): the row opened `optimize("y",off)` / `("s",on)` before every include and toggled `("s",off)` / `("ty",on)`
around `stlport/fable_thing_bitset.h`, whose FABLE_RETAIL_STLP_THING_BITSET_SPEED_OWNER_PASS26 explicit specialization gives the
leaf-referenced pick-any `std::bitset<274>::test` its owner's speed body (0x00410DE0, 63 bytes). With the pragmas below the includes,
that copy went NEQ (31 v 63).

What the probes showed (NOTES in ../../NOTES.md):
1. Header block around the PASS26 specialization (early include, ending `optimize("", on)`): the leaf went DIFFER (1167 v 1182). An
   explicit optimize state tags every function defined after it: the CIVCountedPointer Release that HEAD expanded in the size-mode
   leaf became a call. Untagged header inlines (no pragma seen) take the TU's final state instead (the audit probe).
2. Declaration only (drop PASS26; the row already defines FABLE_RETAIL_STLP_BITSET_TEST_DECL): leaf RM, no test copy, but
   CThing::HasTC (pick-any, bound 0x004118C0, EQ 58 at HEAD) became an 8-byte jump: it no longer expands test. A copy that matched
   at HEAD and stops matching holds (nf203).
3. **Adopted:** a new opt-in `FABLE_RETAIL_STLP_THING_BITSET_TEST_SPEED_LATE_P50` in fable_thing_bitset.h, included LAST (after every
   header that uses test; it requires FABLE_RETAIL_STLP_BITSET_TEST_DECL, `#error` otherwise): the same specialization body under
   `optimize("s", off)` / `("ty", on)`, then `optimize("", on)`. Being last, it tags nothing else; HasTC sees the body and expands it.
   Leaf 1182 raw EQUAL, relocations same, .drectve EQUAL, same defined / undefined symbol sets; pk: test EQ 00410de0 63, HasTC EQ
   004118c0 58, 0 NEQ. Only NOADDR (leafref n / reach n) copies change size; those have no retail address.

Row: drops the row-head pragma, the ty toggle, the PASS26 define and the early include; defines the new macro and includes
fable_thing_bitset.h last; keeps its own size pragma right before the function (after every include, F519-3). The test prelude
mirrors it.

Includer closure: fable_thing_bitset.h is included by 3 landed rows (0x0064B1AC, 0x0064B8B3, this one); the new block is appended
inside its own #ifdef, so the other two preprocess identically: both compiled with the new header are OBJ EQUAL to HEAD. Scaffolding
conditions: RULINGS_TAKEN.md R2 (condition 1 with HasTC changing along with the specialization).
