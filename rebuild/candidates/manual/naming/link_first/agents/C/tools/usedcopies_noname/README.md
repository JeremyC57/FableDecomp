# usedcopies.py: a line for used copies that call a name without a home (NONAME)

Patch for builder CB1's `usedcopies.py` (the copy kept under `agents/C/state/RESCUE/CB1/t/`), and a test. By account C, builder CB3, 24 December 2026.

**Why.** The tool compares the bytes of a used copy with Fable.exe and checks every call whose name has a home. A call to a name without a home was not checked and not printed, so the copy read as equal. Found in 0x008D5020 and 0x008D5110: a local class declared `~CIntelligentPointer();`, so the copy of its deleting destructor called `??1?$CIntelligentPointer@$$CBVCThing@@@@UAE@XZ`, which no landed row defines. Fable.exe calls 0x00A01C10 there, the destructor of the base class.

**What changes**
1. A used copy with equal bytes that calls a name without a home gives a line with seven columns: row, `NONAME`, home of the copy, `CALL` and the name, the address Fable.exe calls there with the name of its row, `defined here` or `not defined here` (whether the object holds a function of that name itself), and the name of the copy. These lines do not change the exit code.
2. The name of the function that Fable.exe calls is the row's own one: from `self_symbols.tsv`, or, when that table has no name for the row, from the `// Leaf:` line of its landed source. Only when there is neither, a name bound to the address in `reloc_bindings.tsv` is printed.
3. Names that differ only in the hash of an anonymous namespace (`?A0x` and eight digits) are the same name and give no line.
4. A home outside the image counts as a difference now ("home is outside the image", exit code 1). Before, it stopped the tool with a TypeError.

Everything else is printed as before.

**Test.** `python3 test_usedcopies_noname.py [FILE]`, beside `usedcopies.py`. 12 cases, no compiler and no Fable.exe. On the file before the patch 8 of them fail (the new lines and the TypeError); the four cases that check the old behaviour pass on both.

**Not covered.** Copies whose own name has no home at all; calls through a pointer; data references.

**Second version, same day.** The first version did not read the `// Leaf:` line. `self_symbols.tsv` lists only a part of the landed rows (34,106 lines for 58,961 landed sources), so a call to a function that is landed under exactly the called name was printed as NONAME when a caller had bound an older name to the address. Example: 0x005408F0 is landed as `??1CEditBox@NUISystem@@UAE@XZ`, and the tool printed `?CEditBox_dtor@@YIXPAUCEditBox@@@Z`. In a scan of 1,252 rows 44 of 365 lines were wrong in this way, all in the direction "too many"; the 28 functions concerned define the called name in their compiled objects. No line that is right was missing.
