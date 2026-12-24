// CEngine::OnPostDeviceReset() -- when a restore is due, restores the video memory and reports whether it worked; else true
// Leaf: ?OnPostDeviceReset@CEngine@@EAE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B25D00. Private virtual (Ego_r.pdb, FableWin.pdb), inherited from the base at +0x0C:
//   ecx is that base, so the flag at +0xBD of the engine is read at [ecx+0B1h] and the call passes ecx - 0Ch.
// Callee: SmartRestoreComponentVideoMemory 0x00B24500; it returns 0, 1 or 2 (no PDB lists the enumerators), 2 where it gives up.
class CEngineBase0C { public:
    virtual ~CEngineBase0C();
    unsigned char _pad[0x8];
};
class CDeviceResetNotify { public:
    virtual bool OnPostDeviceReset();
};
class CEngine : public CEngineBase0C, public CDeviceResetNotify { public:
    enum ESmartRestoreComponentVideoMemoryResult { };
    unsigned char _pad10[0xad];
    unsigned char RestoreRequired;                                   // +0xBD of the engine, +0xB1 of this base
private:
    ESmartRestoreComponentVideoMemoryResult SmartRestoreComponentVideoMemory();   // 0x00B24500
    virtual bool OnPostDeviceReset();
};
bool CEngine::OnPostDeviceReset()
{
    if (RestoreRequired)
        return SmartRestoreComponentVideoMemory() != 2;
    return true;
}
