// CObjectAugmentationsDef::Copy(const CDefClassBase* other) -- copy every member of another CObjectAugmentationsDef: `*this = *(const CObjectAugmentationsDef*)other;`
// Leaf: ?Copy@CObjectAugmentationsDef@@UAEXPBVCDefClassBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004EC16F, 5 bytes: a thiscall tail call, `jmp` to CObjectAugmentationsDef::operator= 0x004EC174.
// Identity (NF425, 2026-11-25): self ?Copy@CObjectAugmentationsDef@@UAEXPBVCDefClassBase@@@Z: RTTI placement + Ego_r/FableWin; target
//   ??4CObjectAugmentationsDef@@QAEAAV0@ABV0@@Z: bound at 0x004EC174 (owner Leaf); Ego_r/FableWin name set; its body opens with a call
//   of the ancestor operator= ??4CDefClassBase (0x00431F10): a derived class's assignment.
// Respell (NF425): was the stand-in self _CObjectAugmentationsDef_Copy; now the real virtual member, so the RTTI-placed name is
//   defined.
// Header: engine header engine/CObjectAugmentationsDef.h does not declare Copy / operator= in any landed prelude tried (header debt); a
//   local class over its RTTI direct base CSubDefClassBase engine/CSubDefClassBase.h.
// Size mode: 0x004EC16F is no multiple of 16, so the file was compiled for size (VC7.1 puts a function compiled for speed on a multiple of 16).
#pragma optimize("s", on)
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "rebuild_abi.h"
#include "engine/CSubDefClassBase.h"

class CObjectAugmentationsDef : public CSubDefClassBase
{
public:
    virtual void Copy(const CDefClassBase* other);
    CObjectAugmentationsDef& operator=(const CObjectAugmentationsDef& other);
};

void CObjectAugmentationsDef::Copy(const CDefClassBase* other)
{
    *this = *(const CObjectAugmentationsDef*)other;
}
