// NParticleEngine::CPSCRenderMesh::GetGUIName() -- the component's editor name: "Mesh Renderer"
// Leaf: ?GetGUIName@CPSCRenderMesh@NParticleEngine@@UBE?AVCCharString@@XZ
// Renamed (fistp pass, 2026-10-24) from NTCScriptedControl::CActionDoCreatureAction::GetActionName @ 00/b0/CActionDoCreatureAction_GetActionName_00b05a90.cpp: vtable slot 6 of NParticleEngine::CPSCRenderMesh; Ego_r.pdb lists GetGUIName / StaticGetGUIName on the particle component classes; literal "Mesh Renderer"
// (was: NParticleEngine::CPSCRenderMesh::GetGUIName (returns CCharString by value))
// retail 0x00b05a90: build CCharString from literal @0x129f534 with len -1.

class CCharString { public:
    char* m_data;
    CCharString(const char* s, long len);
};

// CCharString::CCharString: landed row 0x0099EBF0; not defined here.

namespace NParticleEngine {
class CPSCRenderMesh { public:
    virtual CCharString GetGUIName() const;
};
}

CCharString NParticleEngine::CPSCRenderMesh::GetGUIName() const {
    return CCharString("Mesh Renderer", -1);
}
