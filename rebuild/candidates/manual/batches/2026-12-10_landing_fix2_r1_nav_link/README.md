# Landing fix2_r1 (2026-12-10, account A, agent FIX2): 0x00A7A650 CNavQuadTree::LinkToNeighbouringMaps, now byte-exact

The row was in the landed catalog but never byte-matched (DIFFER(275v264); full scan 2026-12-09). It now uses the shared engine/CNavQuadTree.h
with its existing opt-ins (no header change) and drops the local overlay and made-up helpers; new behaviour test. RELOCATION_MATCH PASS,
non-strict and strict, 0 WARN; purity genuine; pk_all 1 EQ + 5 inline NOADDR, no NEQ. No table or catalog change.
