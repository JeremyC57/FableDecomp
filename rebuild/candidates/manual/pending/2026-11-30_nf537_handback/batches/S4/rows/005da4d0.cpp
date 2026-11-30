// CTCWeapon::SetAiming @ 0x005da4d0
// if (this->m_aiming == -1) this->m_aiming = 0;
// Leaf: ?SetAiming@CTCWeapon@@QAEXXZ
// NF537 (2026-11-30; item 4, NF533-1 screen): thiscall, the Ego_r.pdb / FableWin.pdb spelling ?SetAiming@CTCWeapon@@QAEXXZ (was the
//   __fastcall stand-in QAI: the same ecx this); engine/CTCWeapon.h does not declare SetAiming.
class CTCWeapon { public:
    char pad[0x14];
    int m_aiming; // +0x14
    void SetAiming();
};

void CTCWeapon::SetAiming() {

    if (m_aiming == -1)
        m_aiming = 0;
}