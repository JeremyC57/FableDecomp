// CRegionScriptDef::operator=(const CRegionScriptDef& other) -- the implicit copy assignment: CParentDefClassBase::operator= 0x00431ED0, then the four longs +0x3C..+0x48
// Leaf: ??4CRegionScriptDef@@QAEAAV0@ABV0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00F29F70, 45 bytes, `ret 4`; reached only by the tail jump of CRegionScriptDef::Copy 0x00F29F60 (landed), which
// retail placed directly before it.
// TU (Option S, the thin-row pattern of 0x0043E420): the compiler-generated assignment is a pick-any COMDAT of retail's script-def translation
// unit, landed as CScriptDef::operator= 0x00F2A250's file, which defines FABLE_RETAIL_CREGIONSCRIPTDEF_IMPLICIT_ASSIGN and carries the inline
// CRegionScriptDef::Copy / Alloc block (Copy's `*this = *def` instantiates it; the kept copy sits right behind Copy). The Copy row's own file
// declares operator= out of line and so does not emit it (DIFFER 5v45 with that parent). 
// Identity: FableWin.pdb S_GPROC32 CRegionScriptDef::operator= ??4CRegionScriptDef@@QAEAAV0@ABV0@@Z (register_defs.obj, 76 bytes in the debug
//   build; one PDB).
#include "../src/compiled/00/f2/CScriptDef_operator_00f2a250.cpp"
