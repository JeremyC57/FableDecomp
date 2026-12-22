// CProfileManager::`scalar deleting destructor'(unsigned int flags) -- the destructor 0x009F9020, then operator delete when bit 0 of the flags is set; returns this
// Leaf: ??_GCProfileManager@@QAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x009A6BB0, 30 bytes, thiscall, `ret 4`. Non-virtual form (the class has no vftable slot for it); compiler-generated.
// Name: FableWin.pdb has this spelling (object ./Debug/lib_system_manager.obj, symbol 83); one PDB set is enough.
// Callees: ??1CProfileManager@@QAE@XZ 0x009F9020, operator delete 0x00BFE9BC.
// Was the stand-in ?VecDel@T@@QAEPAXI@Z.
// CProfileManager has no engine header: declared here with its out-of-line destructor only (as in the landed 0x009A73B0).
// Fidelity: the helper below is scaffolding, not retail: it destroys an object, so that VC7.1 emits the deleting destructor as a pick-any COMDAT. Never called.
class CProfileManager {
public:
    ~CProfileManager();                            // 0x009F9020 (Ego_r.pdb / FableWin.pdb ??1CProfileManager@@QAE@XZ)
};

namespace {
void EmitCProfileManagerDeletingDestructor(CProfileManager* p)
{
    p->~CProfileManager();
}
}
