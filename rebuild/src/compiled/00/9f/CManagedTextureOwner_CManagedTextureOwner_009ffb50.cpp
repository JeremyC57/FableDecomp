// CManagedTextureOwner::CManagedTextureOwner() -- the base constructor, then the class table
// Leaf: ??0CManagedTextureOwner@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x009FFB50, 18 bytes: CResource::CResource() 0x009FBEC0, then the class table 0x0129C848.
// Both PDBs mark the constructor as compiler-generated. The class has no Alloc factory, so its empty body stands in the class (engine/CManagedTextureOwner.h,
//   FABLE_RETAIL_CMANAGEDTEXTUREOWNER_CTOR_INLINE).
// Thin row: the function has no code of its own here. It is a COMDAT of the object of 0x00B2D9F0 CEngineSurfaceCompositionManager::UpdateDiskCache, byte for byte and with the
//   same relocations as in Fable.exe. FableWin.pdb has the function in the same object, engine_surface_composition_manager.obj.
#include "../src/compiled/00/b2/CEngineSurfaceCompositionManager_UpdateDiskCache_00b2d9f0.cpp"
