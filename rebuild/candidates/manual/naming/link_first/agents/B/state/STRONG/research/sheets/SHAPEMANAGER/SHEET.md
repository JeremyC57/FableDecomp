# SHAPEMANAGER (home 007624e0, caller 00762e10; Option S unit)

## Names
- 007624e0 CTCShapeManager::CreateShape: self right (both PDBs); landed 00762d80, 00762f50, 00762fd0 bind it so (read). 00761200, 00761f40, 00762e10: selves unchanged.
- NShape::CShape::GetPoints in the unit is an INFERRED name.

## Rows to edit
- 007624e0 = OWNER: recipes/007624e0.cpp. Stays strong; IDENTICAL to the landed home (objects on disk).
- 00761200, 00761f40, 00762e10 = THIN: thin/<addr>.cpp. recipes/00762e10.cpp is the same unit with the other Leaf line and only shows that it grades. 00761200 and 00761f40 have no open claim: claim them with the kit.
- 00762e10: binds the right names of 006f0810, 0075b8d0, 007624e0, 00762580, 00764d10 after the change; its own strong copies of 007624e0 and 00761200 go.
- reloc_bindings line ??0CPointVector... for 006f0810 STAYS (00762ab0 and 00b12ef0 still bind it). See tables.tsv.

## Settled, do not decide again
- Parents first: the landed owner emits a strong copy of 007642c0 CCountedPointer<NShape::CShape>::Reset. The unit's text makes it pick-any, so the kit itself clears it. Say this in the README.
- Name-only errors of other homes that stop 6b from pairing the unit's copies; compare them with comdat_cmp and --sym-b, do not respell here:
  0075b8d0 (??4?$vector@VC3DVector@@@std@@... lacks the allocator) and 00762440 (??0CBasicShape@NShape@@QAE@JABU?$CRetailVector@...; right first argument is CTCShapeManager&, second a std::vector).
- First Option S kits get a look by A before queueing.

## Compare before the build (no home object on disk)
- 0075b560, 00763a10, 007642c0: homes pick-any in source.
- 00765080 ??_GCClosedShapeBase, 00764fc0 ??_GCShape, 007650d0 ??_GCTrack: homes are compiler-made deleting destructors from row-local models. If one is strong in its object, that copy blocks the kit.

## Known collision, not solved here
- Landed 00762620 CShape::StatOnSerialise emits a STRONG copy of 00761f40 (IDENTICAL, compared). It exists at HEAD and the kit does not change it. It needs that body visible, so it should join this Option S unit later. Say so in the README.

STATUS: READY TO TRY (the six copies above must be compared; the unit is graded)
