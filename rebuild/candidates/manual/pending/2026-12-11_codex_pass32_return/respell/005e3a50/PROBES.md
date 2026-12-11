# std::sort<CCharString*>

The original global stand-in at 005E3A50 matched the instructions under a different COFF name. The shared STLport two-argument template uses the original raw-pointer range, std::less<CCharString>, inline __lg and final insertion sort, and the three out-of-line algorithms. VC7.1.3077 emits 115 bytes and four REL32 operands. Its RET is followed by 13 CC bytes. BINDINGS.tsv lists the old and new symbols and the shared-header opt-in.

The standalone and physically selected owner each passed 1,552 ranges from 0 to 96 with varied order and duplicate keys. The test checks the depth budget, the first 16 and remaining subranges, the empty case, both boundaries and the key counts. The integrated UseObject action links this object and the radius owner first and last. Both link orders select the physical sort at its canonical symbol and pass 8,192 scenarios. Full code, operand and selection records are under rows/006a03a0.
