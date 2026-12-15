// CEngineResourceManager::Render(SRenderRequest* request) -- for the full-reload request (+4 == 0x40000000): flush the global graphics device's owner at +0x6c, then the graphic data bank at +0x954 reloads with 1
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B3B7C0, length 44 bytes.
// Callees: the global accessor @ 0x009A4EC0 (returns the device record @ 0x013CA618), the owner's flush @ 0x009F8200 (on the object at +0x6c of it), the bank's
// reload @ 0x009FD100 (on +0x954, argument 1). Shape: the request word is compared with the immediate before `this` is used; `ret 4`.
// Leaf: ?Render@CEngineResourceManager@@UAEXABVCEngineComponentRenderParams@@@Z
// Name fix (PLAN3 S2_E2V, RTTI vtable slot + Ego_r.pdb): the member is virtual in retail (its vftable slot, RTTI class CEngineResourceManager); the local model
//   declares it public virtual, taking the PDB `const CEngineComponentRenderParams&` (forward-declared; read through the row's request view), with the vptr word taking the first 4 bytes of the old leading pad (same layout).
struct CDeviceOwner_009f8200 {
};

class CSystemManager { public:
    unsigned char         _pad[0x6c];
    CDeviceOwner_009f8200* m_pOwner;               // +0x6c
};
CSystemManager* __fastcall GFGetSystemManager();   // 0x009A4EC0

class CGraphicDataBank { public:
    void SetReduceSizeFrameDelay(unsigned long delay);   // 0x009FD100 (Ego_r / FableWin ?SetReduceSizeFrameDelay@CGraphicDataBank@@QAEXK@Z)
};

struct SRenderRequest_00b3b7c0 {
    long m_a;
    long m_kind;                                   // +0x04
};

class CEngineComponentRenderParams;
class CEngineResourceManager { public:
    unsigned char     _pad[0x950];
    CGraphicDataBank* m_pDataBank;                 // +0x954
    virtual void Render(const CEngineComponentRenderParams& params);
};

// Naming (NF443 gen, 2026-11-25): callee-only rebind of this row's calls to their PDB spellings (T1 tracker; the target
//   self rows' Leaf / PDB name sets), through a bodiless declaration or the row's own model (no layout; rulings r2/r3, NF438 q1 friend):
//   0x009F8200 ?FrameEnd@CGraphicBankManager@@QAEXXZ (was ?Flush@CDeviceOwner_009f8200@@QAEXXZ)
class CGraphicBankManager { public: void FrameEnd(); };
void CEngineResourceManager::Render(const CEngineComponentRenderParams& params)
{
    const SRenderRequest_00b3b7c0* request = reinterpret_cast<const SRenderRequest_00b3b7c0*>(&params);
    if (request->m_kind == 0x40000000) {
        reinterpret_cast<CGraphicBankManager*>(GFGetSystemManager()->m_pOwner)->FrameEnd();
        m_pDataBank->SetReduceSizeFrameDelay(1);
    }
}