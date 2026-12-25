// Naming (NF449 gen, 2026-11-25): callee-only respell of this row's base / member construct calls to the PDB constructor spelling
//   (T1 tracker; target self rows' Leaf): the row's own bodiless model ctor takes the PDB parameter types, call sites pass *x:
//   0x00686800 ??0CTCBase@@QAE@AAVCThing@@@Z (was ??0CTCBase@@QAE@PAVCThing@@@Z)
// Leaf: ??0CTCTeleporter@@QAE@AAVCThing@@@Z
// CTCTeleporter::CTCTeleporter(CThing& parent) -- constructor: CTCBase(parent), own vtable, null PDef, Active/Activated false, HeroInsideRadius true, empty PParticle, WaitingForTutorialToFinish false, then fetches the teleporter definition into PDef
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Retail: Fable.exe @ 0x007DFEE0, 84 bytes (`ret 4`, vtable 0x0126FDA4).
// Callees: CTCBase::CTCBase(CThing*) 0x00686800 (manifest "CEngineSubPrimitive2DClockSprite" is
//          propagated), CBaseIntelligentPointer::CBaseIntelligentPointer 0x00A01B10 (then the
//          CIntelligentPointer<CThing> vtable 0x01238C6C), CDefClassBase::GetSubDef<CTeleporterDef>
//          (CDefPointer*) 0x007E0540 on the parent thing's definition (+4 -> +0x70).
// Layout: Ego_r.pdb CTCTeleporter (0x1C, packed): PDef +0x0C, Active +0x10, Activated +0x11,
// HeroInsideRadius +0x12, PParticle +0x13 (unaligned 8-byte intelligent pointer), 
// WaitingForTutorialToFinish +0x1B -- no engine header, so a local `#pragma pack(1)` model.
// Shape: every store follows the vtable store: PDef and PParticle are member objects with inline
//        constructors, the three flags are init-list bytes (immediates), WaitingForTutorialToFinish
//        is a body assignment (scheduled after the PParticle vtable store, between the two parent
//        loads); `&PDef` is formed once (`lea edi,[esi+0Ch]`) for the trailing GetSubDef call, which
//        re-reads the parent from the CTCBase member.
// Naming (NF456, r454b): the constructor takes `CThing&`, ??0CTCTeleporter@@QAE@AAVCThing@@@Z as both PDB name sets spell it (was ??0CTCTeleporter@@QAE@PAVCThing@@@Z); a reference passes the same pointer, so the object is unchanged.
class CThing;
// Naming (wfr3 C06): the sub-def call is the member template declared in engine/CDefClassBase.h (declaration only;
//   CDefClassBase_GetSubDef.h is not included, so the call stays out of line) on the shared engine/CDefPointer.h handle:
//   ??$GetSubDef@VCTeleporterDef@@@CDefClassBase@@QBE_NPAV?$CDefPointer@$$CBVCTeleporterDef@@@@@Z, the target's own self (was the stand-in ?GetSubDef_007e0540@CDefClassBase@@QAE_NPAUCDefPointer@@@Z
//   over row-local CDefClassBase / CDefPointer models). CTeleporterDef is only named here (forward declaration).
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CDefClassBase.h"
#include "engine/CDefPointer.h"
class CCharString; class CEnginePrimitivePrepareInfo; class CPersistContext; class CTCBase; class CTCParamsBase; enum ETCInterfaceType;
namespace NTCMessages { class CMessageBase; }
class CTeleporterDef;

struct CThingDefs {
    unsigned char _pad[0x70];
    CDefClassBase* m_pDefinition;                       // +0x70
};

#pragma pack(push, 1)
class CBaseObject;
class CBaseObjectPointer;
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"


class CTCBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ~CTCBase();
protected:
    virtual void OnSerialise(CPersistContext &, bool);
public:
    virtual void OnRemove();
    virtual void ConstructFromParams(const CTCParamsBase &);
    virtual void OnCreate();
    virtual void InitialActivate();
    virtual void OnInitialActivate();
    virtual void RenderUpdate(float);
    virtual bool HasFrameUpdate() const;
    virtual void FrameUpdate();
    virtual void BulletTimeFrameUpdate();
    virtual void DrawPreparePrimitivesForRendering(const CEnginePrimitivePrepareInfo &);
    virtual void Copy(const CTCBase &);
    virtual void OnDie();
    virtual void OnKill();
    virtual void OnLevelUnload();
    virtual void OnSetInLimbo(bool);
    virtual bool Validate(CCharString &) const;
    virtual bool IsFreeForDeletion() const;
    virtual bool IsSerialiseCreatable() const;
    virtual bool IsSerialisableForHeroState() const;
    virtual ETCInterfaceType GetInterfaceType() const = 0;
    virtual CCharString GetClassTypeName() const = 0;
    virtual bool IsComponentSerialisable() const;
    virtual bool IsDriver() const;
    virtual bool IsCopyable() const;
    virtual void GlobalUpdate(bool);
    virtual void HandleMessage(const NTCMessages::CMessageBase &);
public:
    CThingDefs* m_pParentThing;                         // +0x04
    unsigned char _pad_0x08[0x4];
    CTCBase(CThing& parent);                            // 0x00686800
};

class CTCTeleporter : public CTCBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual CCharString GetClassTypeName() const;
    virtual ~CTCTeleporter();   // 0x007DFE20, called by the deleting destructor 0x007E0600
    virtual void FrameUpdate();
    virtual bool HasFrameUpdate() const;
    virtual bool IsComponentSerialisable() const;
    virtual void OnSerialise(CPersistContext &, bool);
public:
    CDefPointer<const CTeleporterDef> PDef;             // +0x0c
    bool Active;                                        // +0x10
    bool Activated;                                     // +0x11
    bool HeroInsideRadius;                              // +0x12
    CIntelligentPointer<CThing> PParticle;                      // +0x13
    bool WaitingForTutorialToFinish;                    // +0x1b
    CTCTeleporter(CThing& parent);
};
#pragma pack(pop)

CTCTeleporter::CTCTeleporter(CThing& parent)
    : CTCBase(parent), Active(false), Activated(false), HeroInsideRadius(true)
{
    WaitingForTutorialToFinish = false;
    m_pParentThing->m_pDefinition->GetSubDef(&PDef);
}