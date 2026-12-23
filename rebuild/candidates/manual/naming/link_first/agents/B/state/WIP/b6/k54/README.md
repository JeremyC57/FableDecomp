# B_LOCALDETAIL_DTOR: 7 rows, the local detail primitives' class tables hold the right names in every slot

Account B link-first kit (B6), the rows left out of B_DELDTOR_4. Built at __BASE__. Gated at __GATED__. No header edit.

**Problem.** Four retail class tables, 0x012A7DB0, 0x012A7E04, 0x012A82AC and 0x012A82D8, belong to CLocalDetailPrimitiveBase and the three classes derived from it.
- Slot 4 of three of them, 0x00BDF6D0, had a made-up signature on a row-local class.
- Slot 0 of the first, 0x00BDF720, carried the name of the root class whose table its body stores, `??_GCMovableResource`. Slot 0 of the second, 0x00BDFD60, was a free function under a stand-in name.
- The three constructors and 0x00BFBC50 emitted short or wrong tables from local models, and unequal copies of the deleting destructors 0x0041C500, 0x00BDFD60, 0x00BFBC50 and 0x00BFBD80. The copy of 0x00BFBD80 in 0x00BFAC70 gave the block to the global `operator delete` and not to the landscape memory manager.

**Fix.**
- **0x00BDF6D0** is `CLocalDetailPrimitiveBase::RenderUpdate` on the shared header engine/CLocalDetailPrimitiveMeshZSpriteBatch.h.
- **Constructors 0x00BDFB50, 0x00BFAA80 and 0x00BFAC70.** Their classes list the ten virtual functions of the tables, take CMovableResource and CEnginePrimitiveHandle from the shared headers, and declare the class's own `operator delete`.
- **Deleting destructors 0x00BDF720, 0x00BDFD60 and 0x00BFBC50** are thin rows. VC7.1 emits them beside the class table, in the unit of the constructor: 0x00BDFB50 for the first two, 0x00BFAA80 for the third (OPTION_S.tsv; the form of the landed 0x004192B0). The base class is abstract, so its deleting destructor needs a derived class; the real one brings it out, and no helper class is left.

**Names.**
- 0x00BDF6D0: FableWin.pdb. The landed override 0x00BFAD90 has the same signature.
- 0x00BDF720 and 0x00BDFD60: slot 0 of 0x012A7DB0 and 0x012A7E04; FableWin.pdb has both, Ego_d.pdb the ??_E alias of the first.
- `operator delete` of CLocalDetailPrimitiveMesh: FableWin.pdb has the one-parameter form, which passes a null owner on to 0x00BF9920. Retail expands it in 0x00BDFD60 (`xor edx,edx`).

**Homes.** Strong to pick-any, bytes unchanged. Homes: 0x00BDFD60. 0x00BDF720 and 0x00BFBC50 are compiler-generated and were pick-any before.
@DEF@

**Tests.** Unchanged. All 7 pass.

**Proof.** Every edited row grades MATCH or RELOCATION_MATCH, and its graded function equals HEAD's under the respelt names (LEAFEQ.tsv).

**Debt.** None. @D@

**Copy without a landed row.** NOHOME_BOOK.tsv books `??_GCMovableResource@@UAEPAXI@Z` at 0x009D5110, slot 0 of the table 0x0129B860. reloc_bindings.tsv has the address under the ??_E alias.

**Census.** The residual-text census was run for rows without a cache entry at HEAD: @C@.

**Left.**
- Slot 3 of all four tables, CMovableResource::Verify 0x009D5100, has the right name; account A holds the row.
- 0x00A2F190, 0x00B8DA80, 0x00BB99A0, 0x00BC2280, 0x00BF73A0 and 0x00BF8D10 put `v00` into slot 0 of CMovableResource's table.

**Moves.** EXPECTED_MOVES.tsv (@M@).

## Landing
- Queue subject: `land: 7 rows, the class tables of the local detail primitives name every slot right, @M@ tracker moves`
- Body: `Link-first (account B, B6, kit B_LOCALDETAIL_DTOR): RenderUpdate 0x00BDF6D0 and the deleting destructors 0x00BDF720 and 0x00BDFD60 take their own names, three deleting destructors become thin rows of the constructors that emit them, and the constructors emit the full class tables from the shared base classes. Leaves unchanged; no header edit. Built at __BASE__.`
