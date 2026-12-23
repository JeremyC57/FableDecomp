// CEnginePrimitive2DViewportManager::RenderSubPrimitive(CEngineSubPrimitiveBase& subPrimitive, ERenderPassType pass) -- render a 2D viewport with its alpha mask made current, then reset the current alpha mask
// Leaf: ?RenderSubPrimitive@CEnginePrimitive2DViewportManager@@UAEXAAVCEngineSubPrimitiveBase@@W4ERenderPassType@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00BE2190, 89 bytes, thiscall, `ret 8`.
// Identity (proven): Ego_r.pdb ?RenderSubPrimitive@CEnginePrimitive2DViewportManager@@UAEXAAVCEngineSubPrimitiveBase@@W4ERenderPassType@@@Z;
//   the sub-primitive's Parent (+0x0C) is the CEngineInternalPrimitive2DViewport whose AlphaMaskInfo (+0x64, 0x2C bytes)
//   is copied into the manager's AlphaMaskInfo (+0x0C) before ?Render@CEngineInternalPrimitive2DViewport@@QAEXXZ 0x00BE1E70.
// Unit: row 0x00BE21F0 holds this function (FableWin has both in engine_primitive_2d_viewport.obj).
#include "../src/compiled/00/be/CEngineInternalPrimitive2DViewport_CEngineInternalPrimitive2DViewport_00be21f0.cpp"
