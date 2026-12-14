# Navigation initializer trials

The earlier checked-index candidate compiled to 1,659 bytes. It rotated the switchable-blockage loop differently. Replacing only the subscript with the STLport 4.6.2 operation produced 1,691 bytes and changed the outer block order. Further trials covered CArray bounds reporting, container growth, destruction, enum case ordering and the grid traversal.

The published source checks the next index at the row boundary, snapshots the constructor's enum output and uses the ordinary CArray subscript. It compiles to the full 1,665-byte body. NAV_PRIMARY.tsv records the resolved hash, NAV_TARGETS.tsv covers all 54 fields, and NAV_CONDITIONS.tsv covers the source conditions. PROBES.md records the source-order inference and linked tests.

The earlier exact comparison in diagnostics/ retains its unsupported first-cell choice for reproducibility. The published source performs the preferability lookup directly with nodes[c1].
