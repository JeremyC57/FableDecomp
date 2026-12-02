# Inputs

Wine 11 with VC7.1 cl.exe 13.10.3077 and link.exe 7.10.3077 compiled and linked the checked objects. Ghidra 12.1 used the FableTLC project. The supplied Drive archive and local retail archive had the same 2,077,262,830 bytes and SHA-256. All three raw debug databases matched the SHA-256 values recorded in the branch’s 2026-11-22 pass-28 handoff. The retail executable is the comparison oracle. The debug files supply names and layouts.

| Input | SHA-256 |
| --- | --- |
| Retail archive | 977e003b08e3c63a60488672de2d77c3cc6998fa97409f7ee36b29d2b6ef96a8 |
| Retail Fable.exe | 41dc91090ae853715ac06d2e9fc96e5d545381d197ed55d624c642f34509ac10 |
| Ego_d.pdb | d7aa26ef34d4c1857e7cebf035f4a897b77751b9d5ca308535a618062efbeae1 |
| Ego_r.pdb | 8d2a921be7f4732eef4e6dcd9a239ef979bda0fee793c20d38ab5b51fdbcf573 |
| FableWin.pdb | b2d87182f556f8c3d8fbb6b71f5491d1cb4111f8abb7cb7cb0cda269609b72cb |

NAMES.tsv distinguishes names in the branch’s extracted indexes from literal spellings found in the supplied PDBs. Debug virtual addresses and retail addresses can differ.
