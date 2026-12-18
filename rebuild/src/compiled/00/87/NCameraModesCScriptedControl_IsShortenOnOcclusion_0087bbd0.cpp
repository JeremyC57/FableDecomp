// NCameraModes::CScriptedControl::IsShortenOnOcclusion() const -- the scripted camera mode asks its script module whether to shorten the camera on occlusion
// Leaf: ?IsShortenOnOcclusion@CScriptedControl@NCameraModes@@UBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0087BBD0, 11 bytes, thiscall, a tail jump through the module's slot 3 (+0xC).
// Identity: slot 6 of CScriptedControl's vtable 0x0125C58C (the only reference); Ego_r.pdb + FableWin.pdb name sets
//   ?IsShortenOnOcclusion@CScriptedControl@NCameraModes@@UBE_NXZ; Ego_r donor order Update / IsShortenOnOcclusion / IsStretchAroundHero
//   = retail 0x0087BBC0 / 0x0087BBD0 / 0x0087BBE0 (as the landed Update row 0x0087BBC0 records).
// Callee: CScriptModuleBase vtable 0x01255F74 slot 3 = 0x005ED0F0, the landed ?IsShortenOnOcclusion@CScriptModuleBase@NCameraModes@@UBE_NXZ
//   (slot 4 = 0x00854030 IsStretchAroundHero, landed).
// Model: the landed sibling Update 0x0087BBC0's local model (PScriptModule, CCountedPointer, Data first, at +0xa4), with the module's
//   slots 2..4 declared (Ego_d.pdb names IsFinished / IsShortenOnOcclusion / IsStretchAroundHero, all const).
#include "engine/CCountedPointer.h"

namespace NCameraModes {
class CScriptModuleBase { public:                                   // vtable 0x01255F74
    virtual ~CScriptModuleBase();                            // slot 0
    virtual void Update() = 0;                               // slot 1 (_purecall)
    virtual bool IsFinished() const;                         // slot 2
    virtual bool IsShortenOnOcclusion() const;               // slot 3 0x005ED0F0
    virtual bool IsStretchAroundHero() const;                // slot 4 0x00854030
};
class CBase { public:                                               // retail sizeof 0xa4
    virtual ~CBase();                                        // slot 0
    unsigned char _body[0xa4 - 4];
};
class CScriptedControl : public CBase { public:                     // vtable 0x0125C58C
    CCountedPointer<CScriptModuleBase> PScriptModule;        // +0xa4 (PDB +0xc8)
    virtual bool IsShortenOnOcclusion() const;
};

bool CScriptedControl::IsShortenOnOcclusion() const
{
    return PScriptModule->IsShortenOnOcclusion();
}
}
