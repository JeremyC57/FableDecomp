# Const attacker-map iterator

Both original PDBs identify the const iterator and the pre-increment return by reference. The corrected stock STLport instantiation is 62 bytes and requires no relocation. Its global increment copy is 44 exact bytes. The independent fixture walks seven differently rooted and branched trees, checks every successor through end(), and verifies that pre-increment returns the original iterator by reference. All 49 increments pass with LLD and Microsoft LINK in both executable modes. The 006E97F0 port and the existing 008BF800 caller identify the same mapped type.
