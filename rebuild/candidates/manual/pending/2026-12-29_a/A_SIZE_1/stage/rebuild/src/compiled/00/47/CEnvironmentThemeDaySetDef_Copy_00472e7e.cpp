// CEnvironmentThemeDaySetDef::Copy(const CDefClassBase* other) -- copy every member of another CEnvironmentThemeDaySetDef: `*this = *(const CEnvironmentThemeDaySetDef*)other;`
// Leaf: ?Copy@CEnvironmentThemeDaySetDef@@UAEXPBVCDefClassBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00472E7E, 5 bytes: a thiscall tail call, `jmp` to CEnvironmentThemeDaySetDef::operator= 0x00472E83.
// Identity (NF425, 2026-11-25): self ?Copy@CEnvironmentThemeDaySetDef@@UAEXPBVCDefClassBase@@@Z: RTTI placement + Ego_r/FableWin;
//   target ??4CEnvironmentThemeDaySetDef@@QAEAAV0@ABV0@@Z: bound at 0x00472E83 (owner Leaf); Ego_r/FableWin name set; its body opens
//   with a call of the ancestor operator= ??4CParentDefClassBase (0x00431ED0): a derived class's assignment.
// Respell (NF425): was the stand-in self _CEnvironmentThemeDaySetDef_Copy; now the real virtual member, so the RTTI-placed name is
//   defined.
// Header: engine header engine/CEnvironmentThemeDaySetDef.h does not declare Copy / operator= in any landed prelude tried (header
//   debt); a local class over its RTTI direct base CParentDefClassBase engine/CParentDefClassBase.h.
// Size mode: 0x00472E7E is no multiple of 16, so the file was compiled for size (VC7.1 puts a function compiled for speed on a multiple of 16).
#pragma optimize("s", on)
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "rebuild_abi.h"
#include "engine/CParentDefClassBase.h"

class CEnvironmentThemeDaySetDef : public CParentDefClassBase
{
public:
    virtual void Copy(const CDefClassBase* other);
    CEnvironmentThemeDaySetDef& operator=(const CEnvironmentThemeDaySetDef& other);
};

void CEnvironmentThemeDaySetDef::Copy(const CDefClassBase* other)
{
    *this = *(const CEnvironmentThemeDaySetDef*)other;
}
