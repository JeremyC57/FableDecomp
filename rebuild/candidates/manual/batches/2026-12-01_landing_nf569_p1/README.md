# NF569 landing (2026-12-01): two one-binder closures (P1: CWorld dtor pair onto boost::checked_delete; P2: CGameTimeManager ctor)

Hand-back: `pending/2026-12-01_nf569_handback/` (21 of 28 pool rows probed: 2 ported, 15 header_lane (HEADER_QUEUE F569-1..16), 4 held,
7 not reached). Rulings RN569-1 / RN569-2 in BRIEF_NF_BATCH.md. agree_pdb 32,659 -> 32,663 (0x004ADD30 / 0x004AE080 / 0x006BB860 /
0x006BB940 split_fixable -> agree_pdb).

## Runs
- **P1** (0x004A6AB0 + 0x004AE8A0, one unit): the CheckedDelete stand-ins -> FableWin `??$checked_delete@V...@boost@@`; one NF531-1
  `/alternatename`; two table deletes. Three non-PDB stand-in pairs kept unchanged (RN569-2 debt).
- **P2** (0x006BBC30): `CGenericVarVector` -> `std::vector<CGenericVar>` through std forward declarations (RN569-1); the console stand-ins
  respelled onto `CCountedPointer<CConsole>::Reset` / `CTBaseSingleton<CConsole>::PClass` (R499-2); two table replaces.

## Coordinator checks
- Old-spelling census: the two CheckedDelete stand-ins appear only in P1's two rows; the `CGenericVarVector` ConsoleSet* spellings only in
  0x006BBC30 (0x0049ED30's own `CGenericVarVector` model emits no ConsoleSet* symbol). The console stand-ins have no table line; 0x00687FD0
  still uses them (F569-17).
- RN569-2's condition: the three kept pairs are identical in HEAD's and the new object (callee evidence).
- P2's gained copies (0x00413520 Reset, 0x004132F0 DeleteData, 0x00414C90 Get) are template members (always pick-any) and read EQ.
- land_all: pre, lander 2 + 1 landed / 0 held, multi-target 21 -> 21, tracker exactly the 4 expected moves, pk clean. Witness derived 8 + 2
  slot adds whose vftable relocations are identical in HEAD's objects (pre-existing debt); applying them would make three symbols
  multi-target (21 -> 24): not applied (R525-2).
- T3: 4 lines closed into `naming/T3_CLOSED_NF569.tsv`; 6 pulled and restored.
