
## R-B2-1 (2026-12-20) 0x009E3800 CPixelFormat::GetByteColourDepth: leafeq fails only on a data relocation's symbol + addend
The home on engine/CPixelFormat.h (FABLE_RETAIL_CPIXELFORMAT_CONVERT inline + address-of helper) grades RELOCATION_MATCH and is the PDB
name (Ego_r + FableWin, symbol map P2; binders 0x009F31C0 ... already call it). The landed row reads an invented global
`?g_pixFmtTable@@3PAUPixFmtEntry@@A` with addend 0 (its `bits` member first); the header reads `GD3DFormats[FormatIndex].BitDepth` =
`?GD3DFormats@@3QBVCD3DFormatInfo@@B` with addend 8. Same retail bytes and target address, but leafeq compares raw bytes, so the
4-byte addend differs (`movl 0x8(,%eax,4)` v `movl (,%eax,4)`) and neither objeq_rename nor leafeq can prove it.
Question: may a kit prove such a row by grade (RELOCATION_MATCH before and after, pk_all NEQ 0) plus a stated data-symbol map line
`g_pixFmtTable = GD3DFormats+8`, or should it wait for a tool change (leafeq accepting a data map with an addend)? Held until answered.

## R-B2-2 (0x009C6D60 /d2inlT114 follow-up): blocked on the build tool
The edit is ready ($S/p9_b2/k13/src/std_destroyaux_009c6d60.cpp: line 2 `// Inline-budget: /d2inlT114 ...`, `// Flags: /d2inlT114`,
`// Revisit: inline-depth ...`). Try grade RELOCATION_MATCH with the flag; its ??1CBufferChunk@CFileInstaller@@QAE@XZ copy is comdat_cmp
IDENTICAL to the B_PICKHOME_1 home 0x009C6020 (compiled from the kit source, same flag). But `respell_batch.py build` refuses it ("the
source // Flags: line differs from the catalog CompilerFlags (/d2inlT114 v ): hand") and has no flag-change route (no respell pair, so a
CATALOG_EDITS line `009c6d60 CompilerFlags - /d2inlT114` cannot come from it). Also the home is only queued (d42413bf57), not applied to
rebuild/src at the tip, so a gate at tip sees no home for the new destructor spelling. Question: should this go as a CATALOG_EDITS-only kit
built by another tool (which?), or ride along A's landing of B_PICKHOME_1? Held until answered; nothing staged.
