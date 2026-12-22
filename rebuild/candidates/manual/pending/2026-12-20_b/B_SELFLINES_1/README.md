# B_SELFLINES_1: 266 rows record the name their object really defines, so the duplicate-definition check can see them

Account B link-first kit (B7), tables only (TABLE_ONLY): `rebuild/oracles/self_symbols.tsv`, and the descriptive_names.tsv line of 0x006F3530 with its full name instead of the shortened one. No source, header, test, catalog or manifest change.
Built at 61ffd082fe. Gated at 1ce12e7c12.

**Problem.** For these rows the table has no self line, or one with an older stand-in name (`CVillagePeopleDef_GetSizeofClass`), while the row's object defines another symbol. The gate's strong-definition check, the link and the tracker
compare by that line, so a second definition of such a function stays unseen.

**Change.** 142 lines are new, 124 replace the line of their address. Each names the symbol the object defines: all of them were compiled from the present sources with their catalog flags and read back.
The 124 rows with a replaced line are listed as owners, so the gate compiles, grades and tests them; their objects are HEAD's.

**Rule for a replaced or added line.** The new name is never a step back. A row whose present line or `// Leaf:` line has the PDB name while its object has a stand-in spelling stays out: it needs a retyped source, not a table line.
The same holds where landed callers bind the better name. These 49 rows, with both names and the reason, are in `logs/LEFT_OUT.tsv`. 0x004E8C1A is one of them for another reason: with its line the check reports the strong copy in 0x007C99F0,
a real duplicate that a separate kit removes; its line follows after that.

**Duplicates found.** The gate's check covers owners only, so it was also run by itself over all added lines. For 11 more rows it found a second landed definition with a different, used body: 0x00568150, 0x00673700, 0x0074CD10, 0x007B6D70,
0x0081A710, 0x00A535F0, 0x00A74840, 0x00A7E930, 0x00AB13D0, 0x00B7AF60, 0x00BDB670. Their lines are left out until the other copy is fixed; the other definers are in `logs/LEFT_OUT.tsv`. The remaining lines give no clash.

**Stand-in names.** Some rows still define a stand-in, and the line says so: it records what the object has, it does not approve the name.

**EXPECTED_MOVES (10).**
- 0x0085B840 goes from unmeasured to agree_std, 0x006F3530 from unmeasured to agree_descriptive (its name is on the descriptive list).
- 0x00593E10, 0x00594706, 0x00594B59, 0x00594C77, 0x005F85AB, 0x005F85F1, 0x006568F2 and 0x00656A40 go from standin to split_unknown. Nothing gets worse: the callers bind another stand-in name than the home defines. The tracker could not
  see that while the line was missing.

**Leaf comments.** Many of these rows have a shortened `// Leaf:` line. It is a comment and stays; the graded self line has priority.
