// NUISystem::CMorphingSprite::GetGRaphicIndices() -- the GraphicIndices map (+0x18C) by reference; the capital R is the PDB spelling
// Leaf: ?GetGRaphicIndices@CMorphingSprite@NUISystem@@UAEAAV?$map@KKU?$less@K@std@@V?$allocator@U?$pair@$$CBKK@std@@@2@@std@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00555110, thiscall.
// Identity: slot 149 of the class's retail RTTI vftable 0x0124A49C; Ego_r.pdb and FableWin.pdb both list the method, and the class tables of both
//   donors hold it at the matching slot. The body has byte-identical twins elsewhere; the slot separates them.
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/NUISystem_CMorphingSprite.h"

std::map<unsigned long, unsigned long>& NUISystem::CMorphingSprite::GetGRaphicIndices()
{
    return GraphicIndices;
}
