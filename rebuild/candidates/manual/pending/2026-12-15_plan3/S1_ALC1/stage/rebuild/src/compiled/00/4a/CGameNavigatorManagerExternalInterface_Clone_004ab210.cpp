// Leaf: ?Clone@CGameNavigatorManagerExternalInterface@@UBEPAVCNavigatorManagerExternalInterface@@XZ
// CGameNavigatorManagerExternalInterface::Clone() -- heap copy of this 8-byte interface object (vtable + world pointer)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004AB210, length 35 bytes.
// Callees: operator new @ 0x00BFEA1A. Vtable 0x01238C58 (CGameNavigatorManagerExternalInterface slot 2 = this function).
// Shape: `new CGameNavigatorManagerExternalInterface(*this)` with the implicit copy constructor inlined (vtable store, World copy)
// under operator new's null test. Layout from the PDB (size 8: vptr, CWorld* World).
class CWorld;
class CNavigatorManagerExternalInterface;                                // the PDB base (Clone's covariant return is spelt with it)

class CGameNavigatorManagerExternalInterface { public:
    virtual ~CGameNavigatorManagerExternalInterface();                   // slot 0 @ 0x004A9260
    virtual void Initialise();                                           // slot 1
    virtual CNavigatorManagerExternalInterface* Clone() const;           // slot 2 @ 0x004AB210
    CWorld* World;                                                       // +0x04
};

// Naming (N3 S1_LV2): Ego_r + FableWin ?Clone@CGameNavigatorManagerExternalInterface@@UBEPAVCNavigatorManagerExternalInterface@@XZ (the base-typed
// return of the virtual); the copy is handed back as its base view (the base starts the object, offset 0).
CNavigatorManagerExternalInterface* CGameNavigatorManagerExternalInterface::Clone() const
{
    return (CNavigatorManagerExternalInterface*)new CGameNavigatorManagerExternalInterface(*this);
}