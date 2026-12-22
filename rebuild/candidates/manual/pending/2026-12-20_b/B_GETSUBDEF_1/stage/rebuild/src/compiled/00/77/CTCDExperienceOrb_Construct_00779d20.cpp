// CTCDExperienceOrb::Construct(const C3DVector& position) -- place the orb's physics at the position (default facing), then give its graphic appearance the graphic of the thing's appearance def and flag the appearance for update
// Leaf: ?Construct@CTCDExperienceOrb@@AAEXABVC3DVector@@@Z
// Link-first (strong-copy rows, 2026-12-22): GetSubDef<CAppearanceDef> 0x0042B0A2 is the shared template of engine/CDefinitionManager.h under its PDB
//   name, body visible, where the row defined its own strong CThingBaseDef / CDefClassBase member; the def classes come from the shared headers.
// Plan phase 4 (2026-11-05), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Grade: RELOCATION_MATCH -- the real GetSubDef<CAppearanceDef> body (0x0042B0A2) in the TU lets the out pointer share the dead position slot; the physics TC is the call's object expression through an inline CThing::GetPhysicsTC() accessor (loaded into edi before the params temporary)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00779D20, 239 bytes (`ret 4`, 0x28-byte frame = the physics params object).
// Callees: CBaseClassNonCopyable ctor @ 0x0099A2F0 / dtor ~CBaseClassNonCopyable @ 0x0099A300 (the CTCParamsPhysicsBase temporary,
// vtable 0x0125C818), the physics TC's virtual slot 3 ConstructFromParams (+0x0c), CDefClassBase::GetSubDef<CAppearanceDef>
// @ 0x0042B0A2 (byte-twin label "GetSubDef<CAbilityDef>"), the defs' virtual slot 1 on the last release.
// Layout: CThing PhysicsTC +0x60, PTCGraphicAppearance +0x64, PDef +0x70 (retail); CTCParamsPhysicsBase (Ego_r.pdb, as the landed
// ctor 0x006A06E0): Position +0x04, Rhs +0x10 (Up 0,0,1 / Forward 0,1,0 here); CAppearanceDef Graphic +0x25 (packed);
// retail CTCGraphicAppearance Graphic +0x44 (CEngineGraphic, 14 bytes, pack(2)), the update-flag byte +0x59.
// Shape: the physics TC is read into a named local before the params temporary is built inline (base ctor, vtable, a
// memberwise position copy, immediate Rhs stores) and destroyed through the base dtor (no user dtor); the def lookup is the
// hand-written add-ref/GetSubDef/release on the thing's def with the out pointer zeroed between the load and its null test
// (GOTCHAS chunk 166), the out pointer homed in the dead `position` slot; the graphic is a 3-dword + word struct copy.
// GetSubDef is a CDefClassBase template instantiated in this TU, so its real body is defined here (auto_inline off,
// noinline): name temp -> virtual slot 14 index lookup -> definition manager GetDef -> ref-counted assignment to *out.
// NF181 (2026-11-20, q11902): the local CBaseClassNonCopyable default ctor is protected (Ego_r.pdb / FableWin.pdb
//   ??0CBaseClassNonCopyable@@IAE@XZ, engine/CBaseClassNonCopyable.h); access only, was public (QAE).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_RELEASE_DELETES
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_GLOBAL_BODY
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCE
#define FABLE_RETAIL_CTHINGBASEDEF
#define FABLE_RETAIL_CAPPEARANCEDEF_COMPLETE
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_CAPPEARANCEDEF_SIZE_BODY
#include "fable_string.h"
#include "engine/CThingBaseDef.h"
#include "engine/CAppearanceDef.h"
#include "engine/CDefinitionManager.h"
#include "engine/C3DVector.h"
class CRightHandedSet { public:
    C3DVector Up;
    C3DVector Forward;
    CRightHandedSet() : Up(0.0f, 0.0f, 1.0f), Forward(0.0f, 1.0f, 0.0f) { }
};
struct CBaseClassNonCopyable {
protected:
    virtual ~CBaseClassNonCopyable();   // slot 0 (retail scalar deleting dtor; was placeholder v00); 0x0099A300
public:
    protected: CBaseClassNonCopyable(); public:                            // 0x0099A2F0
};
class CTCParamsBase : public CBaseClassNonCopyable { public: };
class CTCParamsPhysicsBase : public CTCParamsBase { public:           // vtable 0x0125C818
    C3DVector       Position;                           // +0x04
    CRightHandedSet Rhs;                                // +0x10
    CTCParamsPhysicsBase(const C3DVector& position) : Position(position) { }
    virtual void v00();
};
class CTCPhysicsBase { public:
    virtual void v00(); virtual void v01(); virtual void v02();
    virtual void ConstructFromParams(CTCParamsBase* params);   // slot 3 (+0x0c)
};
struct CTCGraphicAppearance {
    unsigned char  _pad00[0x44];
    CEngineGraphic Graphic;                             // +0x44
    unsigned char  _pad52[0x59 - 0x52];
    unsigned char  UpdateFlags;                         // +0x59
};
class CThing { public:
    unsigned char         _pad00[0x60];
    CTCPhysicsBase*       PhysicsTC;                    // +0x60
    CTCPhysicsBase* GetPhysicsTC() const { return PhysicsTC; }
    CTCGraphicAppearance* PTCGraphicAppearance;         // +0x64
    unsigned char         _pad68[0x70 - 0x68];
    CDefPointer<const CThingBaseDef> PBaseDef;             // +0x70
    CDefPointer<const CThingBaseDef> GetPBaseDef() const { return PBaseDef; }
};
class CTCDExperienceOrb { public:
    virtual void v00();
    CThing* ParentThing;                                // +0x04 (CTCBase)
    private:
    void Construct(const C3DVector& position);
    public:
};

void CTCDExperienceOrb::Construct(const C3DVector& position)
{
    ParentThing->GetPhysicsTC()->ConstructFromParams(&CTCParamsPhysicsBase(position));
    CThing* thing = ParentThing;
    CTCGraphicAppearance* appearance = thing->PTCGraphicAppearance;
    CDefPointer<const CAppearanceDef> def;
    thing->GetPBaseDef()->GetSubDef(&def);
    if (appearance) {
        appearance->Graphic = def->Graphic;
        appearance->UpdateFlags |= 2;
    }
}
