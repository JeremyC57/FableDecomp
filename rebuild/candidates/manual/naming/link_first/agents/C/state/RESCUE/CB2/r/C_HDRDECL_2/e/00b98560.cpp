// CEngineSceneMap::`scalar deleting destructor'(unsigned int flags)
// Leaf: ??_GCEngineSceneMap@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B98560, 40 bytes, slot 0 of the class table 0x012A3E60.
// Name: the PDB name sets. The destructor is the implicit one of both PDBs: ~vector 0x00B97AF0 for GridLevels at +0x18, then
// ~CBaseClassNonCopyable 0x0099A300; bit 0 of the argument frees the object, which is returned. The compiler emits this function with the
// class table, so the row includes the unit of CEngineScene::GetMapAt 0x00B94BF0, which constructs the class.
#include "../src/compiled/00/b9/CEngineScene_GetMapAt_00b94bf0.cpp"
