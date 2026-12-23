// CEnginePrimitiveManagerParticleMeshGroup::`scalar deleting destructor'(unsigned int) -- run the destructor, then free the object when flag bit 0 is set
// Leaf: ??_GCEnginePrimitiveManagerParticleMeshGroup@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00BC3C00, 30 bytes, thiscall, `ret 4`.
// Identity (proven, chunk c673): slot 0 of vtable 0x012A63B8; scalar form; FableWin.pdb ??_GCEnginePrimitiveManagerParticleMeshGroup@@UAEPAXI@Z.
// Callees: CEnginePrimitiveManagerParticleMeshGroup::~CEnginePrimitiveManagerParticleMeshGroup 0x00BC3C20 (??1CEnginePrimitiveManagerParticleMeshGroup@@UAE@XZ), operator delete 0x00BFE9BC.
// Naming wave 16: landed as the free __fastcall CEnginePrimitiveManagerParticleMeshGroup_scalar_deleting_destructor
//   calling CEnginePrimitiveManagerParticleMeshGroup_dtor; re-authored on the proven compiler-generated ??_G (name-only: bytes unchanged).
void __cdecl operator delete(void* p);                   // 0x00BFE9BC

template <class T> class CArray;
class CEngineScene;

class CEnginePrimitiveManagerParticleMeshGroup {
public:
    CEnginePrimitiveManagerParticleMeshGroup(CArray<CEngineScene*>&);   // ??0CEnginePrimitiveManagerParticleMeshGroup@@QAE@AAV?$CArray@PAVCEngineScene@@@@@Z
    virtual ~CEnginePrimitiveManagerParticleMeshGroup(); // 0x00BC3C20 (??1CEnginePrimitiveManagerParticleMeshGroup@@UAE@XZ)
};

namespace {
// Fidelity: scaffolding, not retail: a local copy of the object uses the vtable, so this unit emits it and with it the ??_G. The constructor
// stands in its own row and is only declared above. Internal to this unit.
void ReferenceVtable(const CEnginePrimitiveManagerParticleMeshGroup& other) { CEnginePrimitiveManagerParticleMeshGroup copy(other); }
}
