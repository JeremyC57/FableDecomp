# HP24 landing, MiniMap: 0x00443CF0 `??1` + 0x00444E90 `??_G` on HEAD's CDrawMiniMap.h `_TYPED_PASS26` class (RHP24-2)

The landing's common checks are in `../2026-11-30_landing_hp24_melee_dtor/README.md`.

- **RHP24-2:** the briefed new header `engine/NPlayerGui_CDrawMiniMap.h` would be a second definition of `NPlayerGui::CDrawMiniMap`,
  which `engine/CDrawMiniMap.h` already defines under `_CLASS` / `_TYPED_PASS26` (11 landed rows). The new header does not land; it
  stays in the hand-back (`HEADERS/`). The rows land in HP24's `alt_typed/` form instead: they define `_TYPED_PASS26` and include
  `engine/CDrawMiniMap.h`, with no header change.
- **Proof the form carries the gates:**
  - HP24 compiled both forms, and the objects are objeq-identical (SYMS_EQUAL / SECTIONS_EQUAL). So the pk, definer-link, callee and
    tracker results carry over.
  - The coordinator reran the source-level gates on the landed alt_typed text:
    - strict HEADER_POLICY: 0 warnings for both rows;
    - name_gate, HEAD v landed: 0x00443CF0 FAIL (7) -> PASS, and 0x00444E90 FAIL (4) -> PASS. The HEAD failures were the local ElemA /
      VBase / SubObj28 / T models, the CMiniMapDisplay header, and the stand-in selves.
  - pk_all `--leaf` on all four landed HP24 objects (`$S/land_2026-11-30_landing_hp24_*`): 0 NEQ, and each `# leaf` line names the row's
    self (Melee 3 EQ each, MiniMap 2 EQ each).
  - Only comments changed between HP24's alt_typed files and the landed rows (they now name `_TYPED_PASS26` / RHP24-2).
- **The selves:**
  - 0x00443CF0: the made-up `?ClearPrimitiveHandles@@YIXPAVCMiniMapDisplay@@@Z` -> `??1CDrawMiniMap@NPlayerGui@@QAE@XZ` (Ego_r + FableWin).
  - 0x00444E90: `?VecDel@T@@QAEPAXI@Z` -> `??_GCDrawMiniMap@NPlayerGui@@QAEPAXI@Z` (FableWin, one PDB).
  - Both relabel to module `NPlayerGui::CDrawMiniMap`.
- **HP24's gates:**
  - Raw-equal 115 / 30 (the stop rule did not fire); pk 0 NEQ.
  - The RHP20-1 scratch 0x0043B570 flips exactly the three MiniMap copies to EQ.
  - Definer link: duplicates 3 -> 3, added 0; the control adds +1.
- **Table:** 2 replaces and 1 add.
  - The replaces: `@ElemA_dtor@4` -> `??1CCharString` (0x0099EAE0) and `@Sub28_clear@4` -> `??1CMiniMapDisplay` (0x00442610).
  - The add: `??1CDrawMiniMap` at 0x00443CF0, witnessed by 0x00444E90.
- **Hand lines (R495-2):**
  - HAND_TABLE_CHANGES.tsv: `?v00@CDrawMiniMap@NPlayerGui@@UAEXXZ 00643de5 0064e83f`. The HEAD ctor object 0x0064E83F emits
    `??_7CDrawMiniMap@NPlayerGui@@6B@` with that made-up slot 0 (llvm-objdump), and retail 0x0125A634 slot 0 is 0x00643DE5. So
    0x00643DE5 now reads split_unknown, until the ctor moves onto the PDB ClearPrimitivesIfNecessary (NF517 K1's form; research HOLDS).
  - R495_2_REWITNESS.tsv: `?Cleanup_00443cf0@T@@QAEXXZ 00443cf0 00445350` (RHP23-1).
- **T3:** nf334 line 2854 (0x00442610) is closed by this unit (T3_CLOSED.tsv). It is not a unit row's own address, so it was closed by
  hand.
- **The flat `engine/CDrawMiniMap.h`:** 12 landed rows include it. Consolidating it with the typed class is later header-lane work.
