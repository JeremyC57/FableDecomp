// CCompositeSurfaceCache::CCompositeSurfaceCache(CEngineSurfaceCompositionManager& owner) -- a resource-list entry for one composited surface: owner, empty current and cached morphs, null graphic frame and managed texture, zero bank index and last-used frame
// Leaf: ??0CCompositeSurfaceCache@@QAE@AAVCEngineSurfaceCompositionManager@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B2C400, 91 bytes, thiscall, `ret 4`, returns this. Stores the class table 0x012A116C after CResource::CResource() 0x009FBEC0; the member at +0x50
//   stores 0x0129C880 (CManagedTexture) after CBaseClass::CBaseClass() 0x0099A2D0.
// Layout: engine/CCompositeSurfaceCache.h.
// Thin row: the function has no code of its own here. It is a COMDAT of the object of 0x00B2D9F0 CEngineSurfaceCompositionManager::UpdateDiskCache, byte for byte and with the
//   same relocations as in Fable.exe. FableWin.pdb has both functions in engine_surface_composition_manager.obj, and UpdateDiskCache expands this constructor (0x00B2DAC4 to 0x00B2DB2C).
#include "../src/compiled/00/b2/CEngineSurfaceCompositionManager_UpdateDiskCache_00b2d9f0.cpp"
