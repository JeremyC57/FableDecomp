# Landing fix3_r3 (2026-12-10, account A, agent FIX3): 0x00BF7400 CLandscapeBackgroundTreeNode::LoadHeader, now byte-exact

The row was in the landed catalog but never byte-matched (DIFFER(1444v1929); full scan 2026-12-09). Re-authored on the existing shared headers
(tree node PASS22 + UPDATEBACKGROUNDLOD, inline CDataInputStream reads, C3DBoundingBox SETMINMAX), symbol unchanged; RELOCATION_MATCH
non-strict and strict, test PASS. Pairs: 20 relocations, all ReadWithSrcChunkOverflow -> 0x00993CA0 (bound). pk 12 inline NOADDR, no NEQ;
purity genuine. No header, table, catalog or T3 change.
