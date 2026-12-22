// LHNetworkLib::LSocketServer::`scalar deleting destructor'(unsigned int flags) -- the destructor 0x0090AA40, then operator delete when bit 0 of the flags is set; returns this
// Leaf: ??_GLSocketServer@LHNetworkLib@@QAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0090BB50, 30 bytes, thiscall, `ret 4`. Non-virtual form (the class has no vftable slot for it); compiler-generated.
// Name: FableWin.pdb has this spelling (object debug/LServerSocket.obj, symbol 26); one PDB set is enough.
// Callees: ??1LSocketServer@LHNetworkLib@@QAE@XZ 0x0090AA40, operator delete 0x00BFE9BC.
// Was the stand-in ?VecDel@T@@QAEPAXI@Z.
// LSocketServer has no engine header: declared here with its out-of-line destructor only (the landed 0x009A73B0 CProfileManager form).
// Fidelity: the helper below is scaffolding, not retail: it destroys an object, so that VC7.1 emits the deleting destructor as a pick-any COMDAT. Never called.
namespace LHNetworkLib {
class LSocketServer {
public:
    ~LSocketServer();                              // 0x0090AA40 (Ego_r.pdb / FableWin.pdb ??1LSocketServer@LHNetworkLib@@QAE@XZ)
};
}

namespace {
void EmitLSocketServerDeletingDestructor(LHNetworkLib::LSocketServer* p)
{
    p->~LSocketServer();
}
}
