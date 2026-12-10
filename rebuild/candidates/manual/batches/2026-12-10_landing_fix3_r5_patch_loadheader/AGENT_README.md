# r5_patch_loadheader (agent FIX3)

One row: 0x00BF3A90 CEngineLandscapePatch::LoadHeader
(`?LoadHeader@CEngineLandscapePatch@@QAEXAAVCMemoryDataInputStream@@@Z`, Ego_r.pdb and FableWin.pdb; FableWin 0x02DFB9F0).

- HEAD: DIFFER(192v205) non-strict / LEAF_MISMATCH strict. It was a hand-written word copy on `candidates/landscape_patch_compiled.h`,
  with a pad model of the stream and a static 3-argument ReadWithSrcChunkOverflow.
- New: RELOCATION_MATCH non-strict and strict, test PASS (tl.sh and vland, pass pattern `LOADHEADER_TEST PASS`, as catalogued).
- CEngineLandscapePatch has no header outside `_quarantine/`, so, under ruling RN-FIX1-1 option (a), the row models the class locally:
  - Ego_r layout from struct_layouts_egor.tsv, sizeof 72, with static asserts.
  - Nested CFileHeader from Ego_r type 0x5CD92 (FilePos, DataSize, BoundingBox, ForegroundNeeded; sizeof 36; both constructors compiler-generated per the method list 0x5CD91, so the row declares none).
- Body, in FableWin statement order (verified for the zeroing: FableWin 0x02DFBA11 calls the compiler-generated ??0CFileHeader, then zeroes FilePos, DataSize and ForegroundNeeded in LoadHeader itself, then pushes 0x24): CFileHeader header; zero FilePos, DataSize and ForegroundNeeded; stream.Read(&header, sizeof(header));
  then copy into FileDataSize, FilePos, BoundingBox and the ForegroundNeeded bit.
  The stream uses the shared `engine/CDataInputStream.h` inline Read.
- No header, table, catalog, descriptive-name, T3 or relabel change. The symbol is the same as HEAD's. EXPECTED_MOVES has one line: 00bf3a90 unmeasured to agree_pdb (HEAD has no Leaf comment and no binding; from nstat.py, not tracker-run).
- The new test includes the row (`../src/compiled/00/bf/CEngineLandscapePatch_LoadHeader_00bf3a90.cpp`). It covers:
  - a buffered read with ForegroundNeeded set;
  - ForegroundNeeded cleared, with the other flag bits kept;
  - a chunk-overflow read through a recorder.
  It also checks that untouched members stay unchanged.
- Debt: `candidates/landscape_patch_compiled.h` loses this includer; other CEngineLandscapePatch rows still use it.
- Land order: independent of r1 to r4.
