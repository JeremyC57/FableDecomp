# B_HARMLESS_1: the vector members of CEngineTextureDecal and the reader of the particle program take their names

Account B link-first kit (B7), plan HL. Built with `respell_batch.py prep / build --harmless --pk-debt` (hand row edits; `logs/B_HARMLESS_1.tsv`, `logs/HAND.tsv`, `logs/edits.patch`).
Built at __BASE__. Gated at __GATED__.

**Problem.** Three rows define or call STLport's helpers and the vector members of `CEngineTextureDecal` in spellings that no other row has: without the allocator argument, or with a second global `__false_type`. 0x0070B240 copies the vector of `CCompositeBlendDesc` through a stand-in class.

| Row | At HEAD | Kit | Source |
|---|---|---|---|
| 0x0070B240 | `vector<CEngineTextureDecal>` without allocator, public; calls 0x0070AA50, 0x0070AAF0, 0x0070B1C0, 0x005BB346 by own spellings | `std::vector<CEngineTextureDecal>::_M_insert_overflow`, protected, on the shared STLport headers | the shared vector header; `push_back` 0x0070B350 is in Ego_r.pdb and FableWin.pdb |
| 0x0070B350 | calls 0x0070B240 as a public member | calls the protected member | the same |
| 0x0070AAF0 | takes a global `__false_type`; calls 0x005BAF28 the same way | `std::__uninitialized_fill_n<CEngineTextureDecal*, unsigned, CEngineTextureDecal>` with `std::__false_type` | the shared header |
| 0x00AE3C30 | self name as before | `CParticleProgram::ReadFromFile` gets its self line; its copy of 0x009B71B0 is now equal to the home | Ego_r.pdb and FableWin.pdb |

**Still open.** 0x005BB346 and 0x005BAF28 keep two names through callers outside the kit.

**Copies.** `logs/ALLCOPIES.txt`. __OUTSIDE__
Five copies differ from retail's body and are used under the owner's rule on harmless copies; `DIFFCOPY_REF.tsv` names them and `DIFFCOPY_OK.txt` says how each was shown to do the same, `logs/EMU_VALID.txt` has the commands and the output: in 0x0070B240 the copy constructor of `vector<CCompositeBlendDesc>` 0x005BB346 (87 bytes, retail 55) and `__uninitialized_copy` 0x0070AA50 (156, retail 155); in 0x0070AAF0 0x005BB346 (87); in 0x00AE3C30 `_M_insert_overflow` 0x00A71550 (210, retail 279) and `_M_fill_insert` 0x00A96F00 (305, retail 311) of `vector<C3DTriangle2>`.
Cures tried for 0x0070B240 0x005BB346: FABLE_RETAIL_STLP_VECTOR_COPY_DECL_ONLY: the row matches and the copy is gone, but the copy of 0x0070AA50 then has 60 bytes (retail 155) and that of 0x0070AAF0 56 (retail 135) in place of 156 and 135, so it is no gain.
Cures tried for 0x0070B240 0x0070AA50: an `extern template` line for it together with FABLE_RETAIL_STLP_VECTOR_COPY_DECL_ONLY: the row does not match (222 bytes, retail 218). A vector opt-in with /d2inlT41 to T50 gives the home bytes, but the row needs no flag, and the copy without it does the same.
Cures tried for 0x0070AAF0 0x005BB346: FABLE_RETAIL_STLP_VECTOR_COPY_DECL_ONLY: the row does not match (56 bytes, retail 135), because retail expands the copy constructor here.
Cures tried for 0x00AE3C30 0x00A71550: an `extern template` line for vector<C3DTriangle2>::_M_insert_overflow: the row does not match (2310 bytes, other registers).
Cures tried for 0x00AE3C30 0x00A96F00: an `extern template` line for vector<C3DTriangle2>::_M_fill_insert, as the row has for two other vectors: the row does not match (2310 bytes, other registers).
0x0070B240 and 0x0070AAF0 also hold a 56-byte `_Vector_base(n, a)` of `CCompositeBlendDesc` (home 0x005BAA6B, 54 bytes), unreferenced. PK_DEBT.tsv names the landed emitter 0x0070B1C0 (comdat_cmp: IDENTICAL, bytes and relocation names).

**No home.** NOHOME_BOOK.tsv: `__uninitialized_fill_n` of `C3DTriangle2` in 0x00AE3C30, 48 bytes, called only by the two copies above; the landed row 0x00AC2A80 emits the same copy (comdat_cmp: IDENTICAL).

**EXPECTED_MOVES (__NM__).** __MOVES__

**Tests.** Unchanged. None includes its row.

**Local classes.** `logs/LOCAL_MODELS.tsv` lists every class model that a row of the kit writes itself: __LOCALCOUNT__. 

## Landing

- Queue subject: land: B_HARMLESS_1, the CEngineTextureDecal vector members and CParticleProgram::ReadFromFile take their names, 4 rows
- Body: 4 rows, no header. First kit with used copies that differ in bytes and are shown to do the same (DIFFCOPY_OK.txt).
