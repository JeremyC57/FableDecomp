# 0x00C298D0 std::vector<PKCHandleBasedMemoryPool::CHandleInfo>::_Insert_n -- BLOCKED (B12A run 2, 2026-12-08; 0 grades)
Not graded this run: the obstacle is the toolchain and landed callee names, both outside this agent's authority.
1. No genuine VC7.1 RTM <vector> on the lane (re-checked today): $S/wine/vc71rtm/include/vector and $S/wine/vc71/include/vector are
   symlinks to WinDDK 3790.1830 inc/crt/vector (0 occurrences of `_Insert_n`); no other copy on the machine or in the repo.
   The park50 primary (542 B, RELOCATION_MATCH) was built against the owner's D:\Tools\vc71 headers; it cannot be compiled here.
2. Callee names (park50 research/00c298d0/name-gate.txt; pending/2026-12-04_interior_rows/README.md): landed _Xlen 0x00C28DC0 and
   _Ufill 0x00C29840 carry public QBE/QAE spellings (Dinkumware VC7.1 has them protected IBE/IAE); 0x00C28FA0 and 0x00C29340 are
   still placeholders (std::fill / std::_Uninit_copy instantiations with the genuine header). Strict relocations fail until the
   coordinator respells them. Class spelling: PKCHandleBasedMemoryPool (owner naming 2026-12-03, libpk/PKCHandleBasedMemoryPool.h).
Unblock: run on a machine with D:\Tools\vc71 (or put VC7.1's <vector> on the lane), build with /O2 /Oy /W3 /EHsc /Gr /MD from
pending/2026-12-04_interior_rows/00c298d0/, respell the four callees, land the catch blocks 0x00C29A30 / 0x00C29A3C with it.
