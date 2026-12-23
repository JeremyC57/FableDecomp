CHUNKEDFILE for account B: every class table of CChunkedFileChunk, CChunkedFileSuperChunk and the classes built on them
(research RS3, 2026-12-23; written against FullDecomp af7b31d799, `git apply --check` passes there).

What is here
  chunkedfile.diff   79 rows and 1 header, 87 table copies put right. New complete file texts: rebuild/...
  EDITS.tsv          one line per file. "K3_12 row" in the group column = a row your plan K3_12 edits too (12 of them).
  PROVEN.tsv         one line per row: every row was compiled (VC7.1, the row's own flags) and compared with Fable.exe.

What was checked for all 79 rows
  The row's own function has retail's bytes (address fields masked), its call targets are retail's by name, and every
  class table that the edit is for has retail's function in every slot.
What was not run: verify_and_land.py, the behaviour tests, the link gate. Do that at landing.

How it fits with K3_12
  The class names are the ones K3_12 uses (CChunkedFileChunk, CChunkedFileSuperChunk, CChunkedFileRawDataChunk; no _Retail).
  The 12 shared rows: keep your source if you have finished it, and take only the lists of virtual functions from here. With your
  sources each class must declare all its virtual functions, else the table stays wrong. The four rows 0x00AA7590, 0x00AA76D0,
  0x00AA7850 and 0x00AA8490 are written with the shared headers here, and their own functions get the K3_12 names.
  0x00AA83B0: my text still takes `const SChunkInfo&`; K3_12's name is the copy constructor (AAE@ABV0@@Z). Yours is the better name.
  Your plan's rows 0x00A9A2E0, 0x00A9C960, 0x00A9CE20 and 0x00AA75C0 write no table of this group, so they are not here.
  Header: only one new opt-in, FABLE_RETAIL_CCHUNKEDFILESUPERCHUNK_REMOVEALLSUBCHUNKS (one declaration, no layout change). It is used
  by 0x00AA8490 only. The retail branches of CChunkedFileChunk.h and CChunkedFileSuperChunk.h already had the right order.

Pitfalls
  GetAsSuperChunk: the version without const must be declared first (VC7.1 lays overloads out in reverse; slot 6 is the non-const one).
  12 rows are marked "copy differs": the object also emits a copy of a deleting destructor or destructor that is not byte-equal
  to retail's own. The row's function and table are right; the copy is dropped by the linker when the right row comes first.
  0x00AC29C0: C3DMeshFilePartitionChunk has no GetChunkDescription of its own in retail (slot 1 is the base's 0x00AA75D0).
  0x00AC5190: CMapFilenames is a class nested in C3DMeshFileEngineMaterialChunk with the base CIVCountedPointeeBase (slot 1 = Delete).
  Not in this group: 0x00C347B0 (a class of the libpk library, table 0x012B4F9C, no PDB name).
