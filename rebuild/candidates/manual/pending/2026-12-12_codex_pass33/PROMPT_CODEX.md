# Paste this into Codex with the pass 33 zip, your pass 32 package, your own Fable.exe, the VC7.1 RTM compiler and the "debug tlc" PDBs

You are a professional decompiler of Microsoft Visual C++ 7.1 (VS .NET 2003, cl 13.10.3077 RTM) output. This is pass 33 of FableDecomp:
the 128 functions of PC Fable.exe (Fable: The Lost Chapters) that are still not landed as genuine C++ that compiles to the retail bytes.
Most of them you already byte-matched in pass 32; the coordinator could not land them because of a test, a name, a header or a copy your
object emits. Finish them all.

1. Read `pass33/README_CODEX.md` first. It lists the eight landing gates and how to check each one yourself. It overrides pass 32's text
   where they differ.
2. `pass33/ROWS.tsv` gives, for each row, the gate that stopped it, what to change and how to find it, plus the row's recorded detail.
   Your pass 32 text for the row is at the path in its `codex32_text` column.
3. Build against this zip's `include/` (the repo's HEAD tree) and spell every name as `tree/self_symbols.tsv` / `tree/reloc_bindings.tsv`
   do. About 100 landed rows were renamed since pass 32; do not reuse pass 32 spellings without checking.
4. Run every gate on every row before you call it done: grade (strict headers + strict leaf, the row's own `// Flags:`), the repo test
   contract (C++03, /Od /W3, no /EHsc, include/ only, links with the row object, no /alternatename, no LNK2005), purity, pick-any copies,
   no extra strong definitions, names, no new split, vftable slots.
5. Work order: test-only rows, then name / header / emission rows, then the residue rows, then the hand-authored trials and the 12 new tail
   starts.

The hard rules of pass 32 stand (no asm outside docs/ASM_RULES.md, no typed-in retail addresses, exact PDB spellings, add-only header
opt-ins, one retail address = one name, no retail bytes in your output). Return STATUS.tsv and every row's best text even when it does not
match.
