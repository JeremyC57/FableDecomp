# 00986B10 · STLport list iterator conversion

The 13-byte conversion copies the cursor. The functions at 00986B20 and 00986B30 form a consecutive three-method group with this conversion. The first returns the address of the payload at node offset 8. The second follows the first link and returns the iterator by reference. Each ends before a distinct alignment gap. The three explicit instantiations and both registered base helpers were independently checked, with zero different bytes and no relocations.

The following four-, two- and three-filter constructors at 00986B40, 00986B60 and 00986B80 occur in that order in FableWin starting at 02C804F0. Their corresponding search templates at 00986D90 and 00986E30 call 0049C770, CThingSearchTools::PeekClassList() const. The PDB signature of this getter and its shared header both give a constant list of CClass pointers. This is the basis for the STLport traits and payload choice. The body alone cannot distinguish all four-byte specializations. No direct or data xref to the conversion was found.

The test uses 2,080 circular list positions and checks source independence, returned references, null payloads and wraparound. The map places all three functions in the optimized subject.
