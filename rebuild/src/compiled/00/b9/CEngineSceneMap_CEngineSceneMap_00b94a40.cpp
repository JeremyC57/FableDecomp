// CEngineSceneMap::CEngineSceneMap(CEngineScene*, unsigned long, const C2DBoxF&) -- base CBase(), own vtable, empty GridLevels array, then Initialise(scene, maxLevels, area)
// Leaf: ??0CEngineSceneMap@@QAE@PAVCEngineScene@@KABVC2DBoxF@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B94A40, length 51 bytes.
// Callees: CBaseClassNonCopyable::CBaseClassNonCopyable @ 0x0099A2F0; CEngineSceneMap::Initialise(CEngineScene*, unsigned long,
// const C2DBoxF&) @ 0x00B949A0 (the manifest labels that body as the constructor: it stores the
// scene at +0x24 and MaxLevels at +0x14, copies the box into Area at +4 and builds the grid levels).
// Vtable 0x012A3E60 = CEngineSceneMap. Retail layout = Ego_r.pdb minus 4 after the CArray: Area
// +4, MaxLevels +0x14, GridLevels (CArray<CCountedPointer<CEngineSceneGrid>>, 12 bytes) +0x18,
// Scene +0x24; size 0x28. The manifest's "CColourConverter" label is propagated.
// Unit: both stand in engine_scene_grid.cpp (FableWin.pdb); the function is in the file of GetMapAt 0x00B94BF0, which expands it and is included below (no code of its own).
#include "../src/compiled/00/b9/CEngineScene_GetMapAt_00b94bf0.cpp"
