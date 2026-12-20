# B_PICKHOME_2: seven landed stand-in selves take their PDB names on the shared headers as the homes of inline bodies other objects also emit, so their PDB-spelt callers bind them

**Replaces B_PICKHOME_1**, which A sent back because step 6b read 33 definers / 32 identical. This kit folds in the 0x009C6D60
/d2inlT114 follow-up, so the ~CBufferChunk copy there is identical too and 6b reads all-identical. The other seven selves, their
sources and HAND lines are B_PICKHOME_1's, rebuilt at a fresh base.

Account B link-first kit (B2, group 2: wrong binding, split_fixable). Built with `respell_batch.py prep / build --headers` (hand row
edits; `logs/B_PICKHOME_2.tsv`, `logs/HAND.tsv`, `logs/edits.patch`). Built at c22d5a243a. Gated at b1fa8730e1: `KIT_B_PICKHOME_2_GATES_PASS` (`logs/land_check.log`).

**Problem.** Each of these rows had a local-model stand-in self while its callers (and the table) spell the PDB name, so the callers
resolved to a copy of the same body in another object: a pick-any copy of a shared-header inline, or (0x00A02C00) the strong copy row
0x00A02DF0 defined above its body. A plain strong home would clash with those pick-any copies (LNK2005: a no-duplicates COMDAT against a
pick-any one, checked with the lane linker), so every home here is rule-3 form (a) or (b): the inline body, emitted as this row's pick-any
COMDAT by a scaffolding helper (explicit-instantiation address-of form, private / protected members too; for the destructor and the
constructor, which have no address, an array delete / an in-place construction), each comdat_cmp IDENTICAL to the other copies checked.

**Rows (9).** All self respells onto shared headers, names in Ego_r.pdb and FableWin.pdb; grades as before or better (pk_all NEQ 0).
- 0x009CBB90 `?Align@CBankFile@@QBEKK@Z` (P1), engine/CBankFile.h (NF72 declaration FABLE_RETAIL_CBANKFILE_ALIGN), inline on it + helper,
  form (a). MATCH. Copy IDENTICAL: row 0x009CE8D0's local CBankFile::Align. (Row 0x009CE370's header copy is the same text.)
- 0x009CC6F0 `?SetInfo@CBankFileEntryUpdateData@@AAEXABV?$CArray@D@@@Z` (private, P1), engine/CBankFileEntryUpdateData.h's inline
  (FABLE_RETAIL_CBANKFILE_READENTRIES_PASS26) + helper, form (b); operator new[] / delete[] declared as the landed row did (import thunks
  0x00BFEB22 / 0x00BFEB1C). RELOCATION_MATCH.
- 0x009C3330 `?FreeBuffer@CFileInstaller@@IAEXPAVCBufferChunk@1@@Z` (protected), engine/CFileInstaller.h, inline in the row as the
  landed 0x009C3FB0 spells it + helper, form (a). RELOCATION_MATCH. Copy IDENTICAL: 0x009C3FB0's.
- 0x009C6020 `??1CBufferChunk@CFileInstaller@@QAE@XZ` (P1), engine/CFileInstaller.h, inline in the row + helper (array delete), form (a);
  keeps the landed `// Flags: /d2inlT114`. RELOCATION_MATCH.
- 0x009C6D60 (std::__destroy_aux<CFileInstaller::CBufferChunk*>; in band, not on B_LIST; no pause file lists it). This is a hand row:
  respell_batch has no route for a flag-only change.
  - Its source gains `// Flags: /d2inlT114` (with `// Inline-budget:` and `// Revisit: inline-depth` lines), and CATALOG_EDITS.tsv adds
    `CompilerFlags = '/d2inlT114'` (precedent pending/2026-12-14_pass33_rows/g11). The home 0x009C6020 carries the same flag.
  - At that budget, the pick-any ~CBufferChunk copy this TU emits is comdat_cmp IDENTICAL to the home's: 98 bytes, against 69 at the
    default budget, because Deallocate is now expanded.
  - The leaf is comdat_cmp IDENTICAL to HEAD's (LEAFEQ, no rename), and the row stays RELOCATION_MATCH. Its pk_all NEQ lines fall from
    2 to 0. The code is unchanged; only comment lines and the flag are added.
  - The row keeps its landed local model of CBufferChunk, unchanged from HEAD, so it is listed in HDR_AS_HEAD.txt (non-strict regrade).
    Porting it onto engine/CFileInstaller.h is a separate change.
- 0x00A02C00 `?GrowFreeArea@CHandleBasedMemoryPool@@AAE_NAAPAVCHeader@1@@Z` (private, P1), engine/CHandleBasedMemoryPool.h
  (FABLE_RETAIL_CHANDLEBASEDMEMORYPOOL_DEFRAG), the body of row 0x00A02DF0 inline + helper, form (a). RELOCATION_MATCH. Its four callee
  calls now spell the PDB names (HAND.tsv lines with targets): CombineAreas 0x00A01E40, FindFreeArea 0x00A01ED0, MoveArea 0x00A028F0,
  CombineAdjacentAreas 0x00A02470.
- 0x00A02DF0 (PartialDefragment; owner of the old strong copy, in band, not on B_LIST): its GrowFreeArea definition (retail same-TU order, above the
  body) is now `inline`; the row stays RELOCATION_MATCH, its pick-any copy is comdat_cmp IDENTICAL to 0x00A02C00's (HAND map-only line).
- 0x00993C10 `?SetPositionAssumeWithinSourceChunk@CDataInputStream@@IAEXK@Z` (protected), engine/CDataInputStream.h's inline
  (FABLE_RETAIL_CDATAINPUTSTREAM_CHUNKSEEK) + helper, form (b). MATCH.
- 0x00B98A50 `??0CEngineSubPrimitiveBase@@QAE@PAVCEngineInternalPrimitiveBase@@@Z` (P2), engine/CEngineSubPrimitiveBase.h's inline
  constructor + helper (in-place construction under `#pragma inline_depth(0)`), form (b), with the implicit destructor
  (FABLE_RETAIL_PASS22_PRIMITIVE_IMPLICIT_DESTRUCTORS) as row 0x00B9C110 has it, so the vtable and scalar deleting destructor this TU now
  also emits are comdat_cmp IDENTICAL to that home's (first gate stopped at step 5 on a changed ??_G copy without it). The ??_G copy the leaf reaches (vtable slot 0) is booked in NOHOME_BOOK.tsv as `addr:00b9c110` (it grades EQ there). RELOCATION_MATCH.
  Constructor copies IDENTICAL: rows 0x00BBC130, 0x00BB1780, 0x00B9C110.

**Headers.** None changed.

**Catalog.** One CompilerFlags edit (CATALOG_EDITS.tsv): 0x009C6D60 `-` -> `/d2inlT114`.

**Table.** Four deletes / four adds: the stand-in spellings of GrowFreeArea's callees (only 0x00A02C00 bound them) give way to their
PDB spellings at the same addresses (0x00A02DF0 already called those).

**Link items cleared (7 addresses, group 2 wrong binding).** 0x009CBB90, 0x009CC6F0, 0x009C3330, 0x009C6020, 0x00A02C00, 0x00993C10,
0x00B98A50: each self is now the spelling its callers use. 0x009CBB90, 0x009C3330, 0x009C6020 and 0x00993C10 stay split_fixable in the
tracker on other binders' stand-in spellings (`?Align@CBankFileAsync@@`, `?FreeBuffer@CFileInstaller@@QAEXPAUCBufferChunk@@@Z`,
`?Dtor_009c6020@T@@`, `?SetPositionAssumeWithinSourceChunk@CMemoryDataInputStream@@`), alias-fixable (group 4), not this kit's.

**Home changes.** All seven selves are homes of inline bodies (forms above); one copy retired: 0x00A02DF0's strong GrowFreeArea (now a
pick-any copy, IDENTICAL). REVIEW: inline + helper home forms, including the destructor / constructor helpers.

**Rows touched that are in band, not on B_LIST.** 0x00A02DF0 and 0x009C6D60 (no pause file lists either); the four GrowFreeArea callees 0x00A01E40, 0x00A01ED0, 0x00A028F0, 0x00A02470 get table lines only (no source edit).

**Moves (7).** 009cc6f0, 00a02c00, 00b98a50 split_fixable -> agree_pdb; 00a01e40, 00a01ed0, 00a02470, 00a028f0 split_unknown ->
split_fixable (their binder now spells the PDB names; their own selves are stand-ins, outside this kit).

**Findings.** 0x009E3800 CPixelFormat::GetByteColourDepth was in this unit. A's data-addend leafeq change has since landed (6549b2ae79), so the row follows in its own kit.

**Left.** 0 lines.

## Landing
- Queue subject: `land: seven stand-in selves (CBankFile::Align, CBankFileEntryUpdateData::SetInfo, CFileInstaller::FreeBuffer, ~CBufferChunk, CHandleBasedMemoryPool::GrowFreeArea, CDataInputStream::SetPositionAssumeWithinSourceChunk, CEngineSubPrimitiveBase ctor) take their PDB names on the shared headers as homes of inline bodies, with 0x009C6D60's ~CBufferChunk copy at the home's inline budget, 9 rows, 7 tracker moves (B kit B_PICKHOME_2, replaces B_PICKHOME_1)`
- Body: `Link-first group 2 (account B, B2): each self was a local stand-in while its callers spelt the PDB name and resolved to a copy elsewhere. Each row now emits the PDB spelling from the shared header's inline (or its own inline text) through a scaffolding helper, as a pick-any COMDAT comdat_cmp IDENTICAL to the other copies; 0x00A02DF0's strong GrowFreeArea becomes inline; GrowFreeArea's four callee calls take their PDB spellings (table 4 deletes / 4 adds); 0x009C6D60 takes the home's /d2inlT114 so its ~CBufferChunk copy is identical (catalog CompilerFlags). Built at c22d5a243a: 7 moves expected.`
