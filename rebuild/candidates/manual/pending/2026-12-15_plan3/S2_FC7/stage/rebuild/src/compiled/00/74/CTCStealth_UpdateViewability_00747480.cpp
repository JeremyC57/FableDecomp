// CTCStealth::UpdateViewability() -- the owner is viewable, except while sneaking in an engine theme whose def's stealth factor (+0x88) exceeds 1e-4
// Leaf: ?UpdateViewability@CTCStealth@@AAEXXZ
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00747480, length 119 bytes.
// Callees: CThing::GetPos @ 0x004C73D0 (returns const C3DVector&; manifest label "CVertexBufferWin32::DoSizeof" is propagated),
// CTCBase::GetWorldMap @ 0x00686D30, CWorldMap::GetStrongestEngineThemeAt(const C3DVector&, long&) const @ 0x0063ADF0 (Ego_r.pdb; engine/CWorldMap.h), CTCBase::GetDefinitionManager
// @ 0x006869D0, CDefinitionManager::GetDef<CEngineThemeDef>(long, CDefPointer*) @ 0x0063F3A0 (manifest instantiation "<CThingPhysicalSwitchDef>"
// is a byte twin), the def's virtual slot 1 (destroy). Constant 1e-4f @ 0x0129BA3C.
// Layout: CTCStealth Viewable +0x0C, Sneaking +0x0F (retail = PDB); engine theme def CoverValue at +0x88.
// Shape: the position is a named reference local (GetPos runs before the pushes); the def pointer's null-safe dtor merges with the
// `if (def.Get())` test; `value > 1e-4f` gives `fcomp ; test ah,41h ; jne`.
#include "engine/C3DVector.h"
class CThing { public:
    const C3DVector& GetPos() const;       // 0x004C73D0
};
#define FABLE_RETAIL_CWORLDMAP
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_CWORLDMAP_STRONGESTTHEME
#include "engine/CWorldMap.h"   // ?GetStrongestEngineThemeAt@CWorldMap@@QBEJABVC3DVector@@AAJ@Z, 0x0063ADF0
// Family (c) (PLAN3 S2_FC5): the def side comes from the shared headers (was a local CEngineThemeDef / CDefPointer / CDefinitionManager
//   model and a same-TU stand-in GetDef body over the made-up FindDef_CDefinitionManager_GetDef_0 callee, which defined the PDB-named
//   pick-any COMDAT ??$GetDef@VCEngineThemeDef@@@CDefinitionManager@@QBE_NJPAV?$CDefPointer@$$CBVCEngineThemeDef@@@@@Z with 25 fake bytes).
//   The visible GETDEF_GLOBAL_BODY with the REREAD SetDynamicCast compiles to the home 0x0063F3A0's 108 B /O2 copy (as 0x007F0300, NF49).
//   The def's +0x88 float is Ego_r CoverValue (Ego_r +0x8C; retail 4 below, as engine/CEngineThemeDef.h's MinimapTheme +0x90 and the
//   landed 0x007F0300's MaterialDef +0x8C); it was the made-up StealthFactor.
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_GLOBAL_BODY
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#include "fable_string.h"
#include "engine/CDefClassBase.h"
#include "engine/CDefPointer.h"
#include "engine/CDefinitionManager.h"
#include "engine/CGameDefinitionManager.h"
class CEngineThemeDef : public CDefClassBase { public:            // Ego_r.pdb CEngineThemeDef (the shared header is the minimap PASS31 variant); retail offsets
    unsigned char _pad_0x25[0x88 - 0x25];
    float         CoverValue;                                   // +0x88
};
class CTCBase { public:
    virtual void v00();
    CThing* ParentThing;                        // +0x04
    bool ToBeRemoved;                           // +0x08
    bool IsInGlobalUpdateTCs;                   // +0x09
protected:
    const CGameDefinitionManager& GetDefinitionManager() const;   // 0x006869D0 (Ego_r.pdb / FableWin.pdb IBE)
    CWorldMap& GetWorldMap();   // 0x00686D30 (Ego_r.pdb CTCBase, protected)
};
class CTCStealth : public CTCBase { public:
    bool Viewable;                              // +0x0c
    bool Smellable;                             // +0x0d
    bool Hearable;                              // +0x0e
    bool Sneaking;                              // +0x0f
    private:
    void UpdateViewability();
    public:
};

void CTCStealth::UpdateViewability()
{
    Viewable = true;
    if (Sneaking) {
        const C3DVector& position = ParentThing->GetPos();
        long weight;
        long theme = GetWorldMap().GetStrongestEngineThemeAt(position, weight);
        CDefPointer<const CEngineThemeDef> def;
        GetDefinitionManager().GetDef(theme, &def);
        if (def.Get()) {
            if (def->CoverValue > 1e-4f)
                Viewable = false;
        }
    }
}