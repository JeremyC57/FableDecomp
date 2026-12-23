// NUISystem::CMesh::CMesh(long def) -- the CChangingStateComponent base (0x0052CC50 with the def), the three vtables of this class (0x01249F9C at +0, 0x01249F74 at +4, 0x01249F6C at +0x18), the CBase-derived record at +0x164 constructed (CBaseClass @ 0x0099A2D0, its vtable 0x0122F598, its +4 cleared), the byte +0x1a0 cleared, then GetDataFromDef (0x005500B0)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00550190, length 78 bytes.
// Callees: CChangingStateComponent::CChangingStateComponent @ 0x0052CC50, CBaseClass::CBaseClass @ 0x0099A2D0, 0x005500B0 (labelled CScrollingViewport::GetDataFromDef). Shape: `this` in esi, the record in edi, one zero register, `ret 4`.
#define FABLE_RETAIL_CCHANGINGSTATECOMPONENT
#include "engine/NUISystem_CChangingStateComponent.h"
class CEnginePrimitiveHandle; class CIEngine; class CRightHandedSet; enum EEngineGraphicType;
namespace NUISystem { class CComponent; }
namespace NUISystem {
}
#include "engine/CBaseClass.h"                         // CBaseClass() 0x0099A2D0, ~CBaseClass 0x0099A2E0 (slot 0), implicit copy
struct SRecordBody_00550190 { long m_4; SRecordBody_00550190() : m_4(0) { } };
struct CBatchRecord_0122f598 : CBaseClass {             // vtable 0x0122F598
    virtual void v00();
    SRecordBody_00550190 m_body;                   // +0x04: an embedded object with an inline constructor (its store follows the vtable store)
    CBatchRecord_0122f598() : CBaseClass(), m_body() { }
};

namespace NUISystem {
class CMesh : public CChangingStateComponent {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ~CMesh();
    virtual void Draw(CIEngine &, CEnginePrimitiveHandle *, long, long*, NUISystem::CComponent *);
    virtual unsigned long GetMeshIndex();
    virtual void SetMeshIndex(unsigned long);
    virtual void SetHeight(unsigned long);
    virtual void SetWidth(unsigned long);
    virtual void SetAnimationIndex(unsigned long);
    virtual void SetMeshType(EEngineGraphicType);
    virtual void Initialise();
    virtual void Update(float);
    virtual void SetOrientation(CRightHandedSet &);
 public:                    // vtables 0x01249F9C / 0x01249F74 / 0x01249F6C
    unsigned char _tail_of_base[8];                      // the shared base class is 8 bytes shorter than retail's
    CBatchRecord_0122f598 m_record;                // +0x164
    unsigned char         _pad16c[0x34];
    bool                  m_1a0;                   // +0x1a0
    CMesh(long def);
    void GetDataFromDef();                         // 0x005500B0
};
}

NUISystem::CMesh::CMesh(long def)
    : CChangingStateComponent(def), m_record(), m_1a0(false)
{
    GetDataFromDef();
}