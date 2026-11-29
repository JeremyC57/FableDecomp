// CSoundReceiverLH::Commit() -- when the owner's device exists, copy three vectors (+4, +0x1c, +0x10) into locals and hand them to the device's target object (slot 12)
// Plan phase 4 (2026-11-05), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AACFB0, length 108 bytes. Callees: device virtual slot 6 (+0x18) returns the fog target, its slot 12 (+0x30).
// Shape: memberwise copies need a user copy ctor on the vector; the owner pointer is a named local (kept in eax).
#include "engine/C3DVector.h"
struct CFogTarget {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10(); virtual void v11();
    virtual void SetFog(const C3DVector& a, const C3DVector& b, const C3DVector& c);   // slot 12
};
struct CDevice {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05();
    virtual CFogTarget* GetFogTarget();   // slot 6
};
struct COwner { unsigned char _pad[0x40]; CDevice* m_pDevice; };
class CSoundReceiverLH { public:
    void*     _vf;
    C3DVector m_a;      // +0x04
    C3DVector m_c;      // +0x10
    C3DVector m_b;      // +0x1c
    COwner*   m_pOwner; // +0x28
    void Commit();
};
void CSoundReceiverLH::Commit()
{
    COwner* const& owner = m_pOwner;
    if (owner->m_pDevice) {
        C3DVector a = m_a;
        C3DVector b = m_b;
        C3DVector c = m_c;
        owner->m_pDevice->GetFogTarget()->SetFog(a, b, c);
    }
}
// Naming (NF493, 2026-11-29): self ?UpdateFogColour@CShaderRenderManager@@QAEXXZ (0x009897C0's name, NF492: a different function) -> ?Commit@CSoundReceiverLH@@QAEXXZ, best guess (one-source:caller-binding): the table already binds this name here from the landed caller 0x00AAD060; CSoundReceiverLH is the RTTI class of ??_7CSoundReceiverLH@@6B@ (0x0129E76C, its ctor 0x00AAD020 follows this function); the callers are CSoundReceiverLH virtuals (NF492). No PDB set has a CSoundReceiverLH name.
