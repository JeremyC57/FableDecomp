# NE3_PLAIN_ADDR_1: the last typed-in variable addresses become names, 17 rows

Built with `respell_batch.py prep / build --headers` (hand row edits: `logs/edits.patch`; NUMBER_SYMBOL.tsv). Built at bfafb86bb4 with main's merged tools (gate_patches_3.patch, which holds number_symbol.py); the gate needs them in the tree.

**Problem.** Sixteen getters returned a retail address as a plain number (`return 0x013B8B54` in effect). In a linked build the variable stands somewhere else, so every caller would have read foreign memory. 0x012240A0 constructed the global string table in an object of 1 byte, though it has 0x38.

**Rows.**
- Fourteen string getters of the inventory screens now return the string object their address belongs to. The names are landed ones: the initializer rows of the same objects define them.
- 0x0088FC40 and 0x0088FC50 are now what they are in both PDBs: `CGameScriptInterface::GetActiveGossipCategories` and `GetIsGossipForPlayer`, slots 885 and 889, returning the static maps of `CTCAIScratchpad`.
- 0x012240A0 constructs a whole `CDefStringTable` (engine/CDefStringTable.h, opt-in for constructor 0x009D4DB0 and destructor 0x009D4E90). The object is 0x38 bytes now. Its code is unchanged. It gains its `// Leaf: _$E1` line, which the strict leaf check of gate step 4 needs.

**Proof.** The getters: `leafeq --number-symbol`, one line per number in NUMBER_SYMBOL.tsv; the exe and HEAD hold the number there, and the name stands for that one address. These rows go from MATCH to RELOCATION_MATCH.

**Limit.** The fourteen strings are file-private in retail (anonymous namespace), and here the getter and the initializer are two files. So their objects spell the name with two hashes, and a plain link cannot join them; the trial build bridges them by address. LK2 confirmed on 2026-12-23 that all fourteen getters are bound by address, with a test that uses the real linker.

**Tests.** All 17 include their row's source. A getter test fails when the getter returns another object; the table's test checks its size and that it is constructed once and destroyed once.

**Header users.** engine/CDefStringTable.h has three landed includers. `--headers` finds 0x00402510 and 0x009D4A40 unchanged. It flags one, the row 0x012240A0 itself, which takes the new opt-in. No file was resolved by hand.

## Landing
- Queue subject: `land: seventeen rows name the variables they had as typed-in addresses, and the string table is constructed at its full size (NE3_PLAIN_ADDR_1)`
- Body: `Link-first (NE4, kit NE3_PLAIN_ADDR_1): fourteen string getters of the inventory screens, CGameScriptInterface::GetActiveGossipCategories 0x0088FC40 and GetIsGossipForPlayer 0x0088FC50 return the named object instead of a retail address written as a number (first kit with NUMBER_SYMBOL.tsv), and 0x012240A0 constructs a whole CDefStringTable. One guarded header opt-in. Built at bfafb86bb4.`
