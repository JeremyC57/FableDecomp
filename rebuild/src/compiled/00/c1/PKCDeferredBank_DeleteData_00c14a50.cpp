// PKCDeferredBank::DeleteAtmos(LHA::CAtmos*) -- drop the entries of an atmos from both registries, then delete it
// Leaf: ?DeleteAtmos@PKCDeferredBank@@QAEXPAVCAtmos@LHA@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C14A50.
// Name: descriptive: the argument is deleted through slot 7, which is ~CAtmos in the LHA::CAtmos type record of both PDBs (slot 0 there is DeleteMe, the caller 0x00C2C750); PKCDeferredBank
//   implements LHA::CAtmosSystem. HEAD had the stand-in DeleteData(CData_00c14a50*).

namespace LHA {
class CAtmos {
public:
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03();
    virtual void Slot04(); virtual void Slot05(); virtual void Slot06();
    virtual ~CAtmos();                                         // slot 7 (+0x1c)
};
}

class CResourceRegistry {
public:
    void ReleaseOwnerEntries(void* owner);                     // 0x00C2A640
};

class CInstanceRegistry {
public:
    void DestroyOwnerInstances(void* owner);                   // 0x00C2BC10
};

class PKCDeferredBank { public:
    void* m_vtable;                                            // +0x00 (0x012B29F8)
    long m_4;
    CResourceRegistry*   m_pRegistryA;                         // +0x08
    CInstanceRegistry*   m_pRegistryB;                         // +0x0c
    void DeleteAtmos(LHA::CAtmos* atmos);
};

void PKCDeferredBank::DeleteAtmos(LHA::CAtmos* atmos)
{
    m_pRegistryA->ReleaseOwnerEntries(atmos);
    m_pRegistryB->DestroyOwnerInstances(atmos);
    delete atmos;
}
