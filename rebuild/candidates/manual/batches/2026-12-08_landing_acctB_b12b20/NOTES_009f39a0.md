# 0x009F39A0 CSurface::CopyToMemory -- MATCHED (RELOCATION_MATCH), b1208 run 20 (B12B)
- The manifest label "_global::CSurface_CopySurfaceData" is descriptive; the proven name is ?CopyToMemory@CSurface@@QAEXPBVC2DBoxI@@PAX0J@Z
  (Ego_r.pdb 0x00B476B0 + FableWin.pdb 0x030C7BC0). The coordinator should key the row by that Leaf (addmatch: module CSurface, method CopyToMemory).
- Source: 009f39a0.cpp (copy in differ/), test 009f39a0_test.cpp (vt PASS), payload.json / oracle.tsv, vland.log (strict PASS, no WARN).
- Grades: 3 (a2 MATCH on its first compile; a1 was SRC_FAIL, missing C2DBoxI GetWidth/GetHeight opt-ins; final source graded twice).
- Key: FableWin /Od 0x030C7BC0 statement for statement, locals from FableWin.pdb lib_surface.obj (pf is a const reference to the
  GetPixelFormat temporary). The asserts (strings read from FableWin) compile out, so dest_rect is dead; the old draft's local model
  of the copy rectangle was the residue. Same defines as the landed sibling 0x009F3B00 (LOCK_BODY + C2DEXTENTSI_INITIALISE) plus
  CPIXELFORMAT_ISLINEAR, CPIXELFORMAT_BYTECOLOURDEPTH_OUTOFLINE, C2DBOXI_GETWIDTH / GETHEIGHT.
- Header: new add-only opt-in FABLE_RETAIL_CSURFACE_COPYTOMEMORY (hdr/README.md); pinned 0.
- Pick-any: Lock 0x009F33E0 (leaf-called), GetPixelFormat 0x009F2F60, Unlock 0x009F2DC0, GetDimensions 0x009F2F90 EQ.
  NEQ, not leaf-referenced, bound at HEAD: CSurface::GetWidth 0x00415BD0 / GetHeight 0x00415BF0 (our copies expand GetDesc under
  DIMENSIONS_INLINE; retail's call GetDimensions). Debt, queued; booked with `// Pick-any:` lines. The landed sibling 0x009F3B00 uses
  the same DIMENSIONS_INLINE and calls these two, so its object likely holds the same copies (not checked here).
- NAME_FIXES: none for landed spellings (the manifest label is not a landed name).
