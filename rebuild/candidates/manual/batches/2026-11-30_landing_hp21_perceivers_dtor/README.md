# HP21 perceivers dtor (2026-11-30): 0x00441C20 / 0x00442D30 on a new engine/NPlayerGui_CDrawPerceivers.h, plus 0x004378F0 / 0x00437900

The checks are in `2026-11-30_landing_hp21_airres_724010/README.md`.

- **The new header** (add-only), from the Ego_r layout:
  - real members, with the Things type matching the Ego_r layout line (`list<CIntelligentPointer<const CThing>>`);
  - sizeof 0x40 asserted;
  - the ctor, Draw, AddPerceivingThing and RemovePerceivingThing declared, all in both PDB sets. Their comment addresses match
    reloc_bindings (0x0064A2DB, 0x0064639C).
  - **HP21-3:** EPerceivedState and EPerceivedAllegiance are forward-declared at global scope. No source on disk gives a scope:
    struct_layouts_egor, the PDB name sets, and the row sources that mention them were grepped.
- **0x00441C20 / 0x00442D30:**
  - Both leaves are raw-equal. 0x00442D30's self is now `??_GCDrawPerceivers@NPlayerGui@@QAEPAXI@Z` (FableWin, one PDB), and its catalog
    is relabelled.
  - Scratch 0x0043B570 gate: the three Perceivers copies go NEQ -> EQ, and nothing else changes.
  - Strict: 0x00441C20 goes HEADER_POLICY -> PASS.
- **HP21-4:** 0x00441C20's `clear()` callee is now the STLport `_List_base<CIntelligentPointer<const CThing>, allocator<...>>::clear`
  spelling, at the same target 0x0043F230.
  - pk_all `--leaf` shows no copy: the call is an external reference, and reloc_identity places it at 0x0043F230.
  - It is a compiler-derived std name, so it needs no descriptive line. 0x0043F230 stays split_unknown, with 4 spellings.
- **HP21-1:** 0x004378F0 and 0x00437900 joined the unit because the new header would have flipped them strict PASS -> HEADER_POLICY.
  The coordinator's objeq, HEAD v landed, gives SYMS_EQUAL SECTIONS_EQUAL for both; the raw files differ only in the COFF timestamp
  (RHP13-2).
- **Table:** one replace and one add. Definer link: the same 4 HEAD duplicates, +0, and the control adds +1.
