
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

## R-B2-3 (2026-12-20) explicit instantiation of an STLport member over a PRIVATE nested class of a shared engine header
Case: split_unknown selves 0x00990430 (_Rb_tree<unsigned long, pair<const unsigned long, CThreadedFileManager::CFileObject*>,..>::erase(iterator),
binder CThreadedFileManager::RemoveObject 0x0098EB20) and 0x00BE0BF0 (_Rb_tree<long, pair<const long,
CEngineStaticMapFileBlockManager::CFileBlock>,..>::insert_unique, binder CEngineStaticMapFileBlockManager::AddRequest 0x00BE06B0) would go
onto stlport/fable_map.h as explicit instantiations (the B_STDFIND / B_STDTPL form), but the element is a private nested class in
engine/CThreadedFileManager.h / engine/CEngineStaticMapFileBlockManager.h, and VC7.1 applies access checking to names in an explicit
instantiation (C2248). Options: (a) a guarded, default-off, add-only header opt-in that re-declares/opens only the nested class name to
public for such TUs (precedent: engine/CDefinitionManager.h FABLE_RETAIL_CDEFINITIONMANAGER_CINSTANTIATEDEFINFO_DECL, which declares the
nested CInstantiatedDefInfo under public: for TUs without its layout; access does not change mangling or bytes; gate 4b proves includers
unchanged); (b) a `friend` line in the header under an opt-in; (c) hold such rows. Recommendation: (a), one opt-in per class, used only
by the row. Both rows held until answered; no header touched.
