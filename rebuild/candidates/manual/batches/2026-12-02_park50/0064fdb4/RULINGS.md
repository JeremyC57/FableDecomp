# Existing naming ruling

DrawAt's only raw name-gate failure is 004365B0. R-NF435-1 in docs/HANDOFF.md permits the physically bound CVectorMap LowerBound spelling in TC queries at 0040F020 and 004365B0. DrawAt checks the hero's TCI_TARGETING component through CThing::PeekTC. Its call uses the const CVectorMap<ETCInterfaceType,CTCBase*,CKeyPairCompareLess<ETCInterfaceType,CTCBase*> >::LowerBound overload. The symbol matches the existing physical owner and the caller emits the exact 60-byte implementation.

The grouped link also contains the pre-existing strong 0041A7E0 C2DBoxF constructor. DrawAt emits an unreferenced 39-byte pick-any copy with no relocations, identical in full bytes and COMDAT selection to 0064822A and 0064D404. The 0064822A batch previously documented two further identical pick-any copies. The strong object has the same complete code and no relocations. The baseline links already diagnose this symbol in both orders. The new two-symbol unit introduces no new diagnosed symbol. PHYSICAL_LINK.tsv checks the actual prevailing constructor in each order.

The raw-first operator's self name is checked against its full decorated function-template name and its physically proved argument order. Its leaf and GetPItem relocation pass the stock name classifier. The paired physical lookup and the independent LLVM corpus are retained alongside the exact raw reports.
