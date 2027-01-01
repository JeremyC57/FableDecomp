// Flags: 
// Leaf: ?DrawMap@CMiniMapDisplay@@IAEXABVCEnginePrimitivePrepareInfo@@ABVC2DBoxF@@E_N@Z
// CMiniMapDisplay::DrawMap(const CEnginePrimitivePrepareInfo& info, const C2DBoxF& box, unsigned char alpha, bool front) -- draw the minimap sprite (switching the prison-courtyard map on the hero's height and the Headsman's Hill half on its y), then its markers
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Naming wave 18: the global stand-in g_pMainGameComponent (0x013B86A0) is the protected static CMainGameComponent::PMainGameComponent, read through the
//   inline static accessor Get() as retail code outside the class does (name-only: the bytes are unchanged).
// Retail 0x0082BE60, 511 bytes, `ret 0x10`.
// Callees: CPlayerManager::GetMainPlayer 0x00449970 (label "Catch" is wrong), GetPControlledCreature 0x00487DC0, __fastcall
//   PeekGuiDef 0x00438570, the hero's position getter 0x004C73D0 (label "CVertexBufferWin32::DoSizeof" is wrong),
//   CCharString(const char*, long) 0x0099EBF0 / ~CCharString 0x0099EAE0, the gui def's minimap-name map find
//   0x0042B467 (node pointer; value at +0x14), __fastcall NPlayerGui::GFToScreen(const C2DBoxF&) 0x00643BEF, CEnginePrimitive2DSprite ctor 0x0041BEB0, CIEngine slot 23 (+0x5C)
//   SetPersistentPrimitive, DrawMarkers 0x0082B7E0.
// Constants: PRISON_MINIMAP_CHANGE_Z 0x01272580 (courtyard height), HEADSMANS_HILL_MINIMAP_CHANGE_Y 0x01272584 (hill split). Strings 0x01253D24 / 0x01253D5C.
// Layout (retail; the PDB-generated engine/CMiniMapDisplay.h has the 16-byte debug vectors and lists):
//   MapPrimitiveHandles +0x04 (3-word vector), MarkerPrimitiveHandles +0x10, MiniMapGraphic +0x1C, Markers +0x20
//   (list head), MarkerFlashFade +0x24 (0x1c), the four map flags +0x40..+0x43. CEnginePrimitivePrepareInfo Engine
//   +0x34 (PDB). CPlayerGuiDef minimap map +0x94C. Hero flag byte +0x91 bit 0. Main game component 0x013B86A0
//   (PPlayerManager +0x1C).
// Shape: the layer is an initialised local overwritten under `!front`; the courtyard names are named CCharStrings in
//   their own blocks (one frame slot); C2DBoxF needs its user copy constructor, else the ToScreenBox result is copied
//   into a second frame temporary and the call is hoisted ahead of the sprite constructor's argument pushes.
class CCharString { public:
    void* m_pData;
    CCharString(const char* text, long length);    // 0x0099EBF0
    ~CCharString();                                // 0x0099EAE0
};
class C2DVector { public:
    float x, y;
    C2DVector(float ax, float ay) : x(ax), y(ay) { }
};
#include "engine/C3DVector.h"
class C2DBoxF { public:
    C2DVector TopLeft, BottomRight;
    C2DBoxF(const C2DBoxF& other) : TopLeft(other.TopLeft), BottomRight(other.BottomRight) { }
};
namespace NPlayerGui { C2DBoxF __fastcall GFToScreen(const C2DBoxF& box); }   // 0x00643BEF
enum EEngine2DLayer;                                  // NF104 q4944: the ctor's enum parameters (Ego_r.pdb / FableWin.pdb spelling of 0x0041BEB0); the
enum EEnginePrimitiveBlendMode;                       //   forward declarations as engine/CEngineInternalPrimitive2DAnimatedMesh.h writes them
enum EEngineInterpolationSet;
struct CEnginePrimitive2DSprite {                  // 0x54 bytes
    unsigned char _data[0x54];
    CEnginePrimitive2DSprite(unsigned __int64 id, const C2DBoxF& box, EEngine2DLayer layer, unsigned long graphic,
        unsigned long frame, EEnginePrimitiveBlendMode blend, EEngineInterpolationSet interpolation, float a, float b, unsigned char alpha,
        unsigned char red, unsigned char green, unsigned char blue, unsigned long flags,
        const C2DVector& uv0 = C2DVector(0.0f, 0.0f), const C2DVector& uv1 = C2DVector(0.0f, 0.0f));   // 0x0041BEB0
};
class CEnginePrimitiveHandle;
class CIEngine { public:
    virtual void e00(); virtual void e01(); virtual void e02(); virtual void e03(); virtual void e04(); virtual void e05(); virtual void e06(); virtual void e07();
    virtual void e08(); virtual void e09(); virtual void e10(); virtual void e11(); virtual void e12(); virtual void e13(); virtual void e14(); virtual void e15();
    virtual void e16(); virtual void e17(); virtual void e18(); virtual void e19(); virtual void e20(); virtual void e21(); virtual void e22();
    virtual void SetPersistentPrimitive(CEnginePrimitiveHandle& handle, const CEnginePrimitive2DSprite& primitive, unsigned long flags);   // slot 23 (+0x5C)
};
class CEnginePrimitivePrepareInfo { public:
    unsigned char _pad00[0x34];
    CIEngine*     Engine;                          // +0x34
};
class CThing { public:
    const C3DVector& GetPos() const;          // 0x004C73D0
};
struct CHero : public CThing {
    unsigned char _pad00[0x91];
    unsigned char Flags91;                         // +0x91
};
class CThingPlayerCreature : public CHero { };
class CPlayer { public: CThingPlayerCreature* GetPControlledCreature() const; };      // 0x00487DC0
// CPlayerManager: the shared model engine/CPlayerManager.h (Ego_r.pdb CPlayerManager; the five accessors declared
//   there with their retail addresses: GetPlayer 0x004498C0 / 0x00449910, GetMainPlayer 0x00449970 / 0x00449960,
//   GetMainPlayerNumber 0x00449700).
#include "engine/CPlayerManager.h"
   // 0x00449970
class CMainGameComponent {
protected:
    static CMainGameComponent* PMainGameComponent;      // 0x013B86A0 ?PMainGameComponent@CMainGameComponent@@1PAV1@A (protected static; ESTABLISHED_SPELLINGS)
public:
    static CMainGameComponent* __fastcall Get() { return PMainGameComponent; }   // Ego_r / FableWin ?Get@CMainGameComponent@@SIPAV1@XZ (inline)
private: public:
    unsigned char   _pad00[0x1c];
    CPlayerManager* PPlayerManager;                // +0x1C
};
struct CMinimapNode {                              // map<CCharString, long> node
    unsigned char _pad00[0x10];
    CCharString   Name;                            // +0x10
    long          Graphic;                         // +0x14
};
#define FABLE_RETAIL_STLP_TREE_MFIND_DECL
#define FABLE_RETAIL_STLP_TREE_CONSTFIND
#include "stlport/fable_map.h"
struct CMinimapMap { };   // 0x0042B467
class CPlayerGuiDef { public:
    unsigned char _pad00[0x94c];
    CMinimapMap   Minimaps;                        // +0x94C
};
#define FABLE_RETAIL_CPLAYERGUI_PEEKGUIDEF_DECL
#include "engine/CPlayerGui.h"                   // CPlayerGui::PeekGuiDef 0x00438570

class CMiniMapDisplay { public:
    void*                   __vftable;
    CEnginePrimitiveHandle* MapPrimitiveHandles[3];       // +0x04 vector (start, finish, end)
    CEnginePrimitiveHandle* MarkerPrimitiveHandles[3];    // +0x10
    long                    MiniMapGraphic;               // +0x1C
    void*                   Markers;                      // +0x20
    unsigned char           MarkerFlashFade[0x1c];        // +0x24
    bool                    MiniMapIsPrisonCourtyard1;    // +0x40
    bool                    MiniMapIsPrisonCourtyard2;    // +0x41
    bool                    MiniMapIsHeadsmansHillNorth;  // +0x42
    bool                    MiniMapIsHeadsmansHillSouth;  // +0x43
protected: void DrawMarkers(const CEnginePrimitivePrepareInfo& info, const C2DBoxF& box, unsigned char alpha, bool front); public:   // 0x0082B7E0
    bool IsThingAsPosBeingDrawn(const C3DVector& pos) const;
protected: void DrawMap(const CEnginePrimitivePrepareInfo& info, const C2DBoxF& box, unsigned char alpha, bool front);
};

// File statics: the names are in all three PDBs; Ego_r.pdb and FableWin.pdb have the two side by side in mini_map_display.obj, as Fable.exe has them.
// Only the two functions below read them.
static const float PRISON_MINIMAP_CHANGE_Z = 51.0f;              // 0x01272580
static const float HEADSMANS_HILL_MINIMAP_CHANGE_Y = 4740.0f;    // 0x01272584

// 0x00829D20; its row includes this one.
bool CMiniMapDisplay::IsThingAsPosBeingDrawn(const C3DVector& pos) const
{
    if (MiniMapIsPrisonCourtyard1 && pos.Z > PRISON_MINIMAP_CHANGE_Z)
        return false;
    if (MiniMapIsPrisonCourtyard2 && pos.Z <= PRISON_MINIMAP_CHANGE_Z)
        return false;
    if (MiniMapIsHeadsmansHillNorth && pos.Y <= HEADSMANS_HILL_MINIMAP_CHANGE_Y)
        return false;
    if (MiniMapIsHeadsmansHillSouth && pos.Y > HEADSMANS_HILL_MINIMAP_CHANGE_Y)
        return false;
    return true;
}

void CMiniMapDisplay::DrawMap(const CEnginePrimitivePrepareInfo& info, const C2DBoxF& box, unsigned char alpha, bool front)
{
    CHero* hero = CMainGameComponent::Get()->PPlayerManager->GetMainPlayer().GetPControlledCreature();
    if (!hero || (hero->Flags91 & 1) || MiniMapGraphic <= 0)
        return;
    long layer = 0x44;
    if (!front)
        layer = 0x47;
    CPlayerGuiDef* def = const_cast<CPlayerGuiDef*>(&CPlayerGui::PeekGuiDef());
    if (MiniMapIsPrisonCourtyard1 && hero->GetPos().Z > PRISON_MINIMAP_CHANGE_Z) {
        CMinimapNode* node;
        {
            CCharString name("MINIMAP_PRISONCOURTYARD2", -1);
            node = reinterpret_cast<CMinimapNode*>(reinterpret_cast<const std::map<CCharString,long>*>(&def->Minimaps)->find(name)._M_node);
        }
        MiniMapGraphic = node->Graphic;
        MiniMapIsPrisonCourtyard1 = false;
        MiniMapIsPrisonCourtyard2 = true;
    } else if (MiniMapIsPrisonCourtyard2 && hero->GetPos().Z <= PRISON_MINIMAP_CHANGE_Z) {
        CMinimapNode* node;
        {
            CCharString name("MINIMAP_PRISONCOURTYARD1", -1);
            node = reinterpret_cast<CMinimapNode*>(reinterpret_cast<const std::map<CCharString,long>*>(&def->Minimaps)->find(name)._M_node);
        }
        MiniMapGraphic = node->Graphic;
        MiniMapIsPrisonCourtyard1 = true;
        MiniMapIsPrisonCourtyard2 = false;
    } else if (MiniMapIsHeadsmansHillNorth && hero->GetPos().Y <= HEADSMANS_HILL_MINIMAP_CHANGE_Y) {
        MiniMapIsHeadsmansHillNorth = false;
        MiniMapIsHeadsmansHillSouth = true;
    } else if (MiniMapIsHeadsmansHillSouth && hero->GetPos().Y > HEADSMANS_HILL_MINIMAP_CHANGE_Y) {
        MiniMapIsHeadsmansHillNorth = true;
        MiniMapIsHeadsmansHillSouth = false;
    }
    CEnginePrimitive2DSprite sprite(0, NPlayerGui::GFToScreen(box), (EEngine2DLayer)layer, MiniMapGraphic, 0, (EEnginePrimitiveBlendMode)2, (EEngineInterpolationSet)0, 0.0f, 0.0f, alpha,
        0x80, 0x80, 0x80, 2);
    info.Engine->SetPersistentPrimitive(*MapPrimitiveHandles[0], sprite, 0xc0);
    DrawMarkers(info, box, alpha, front);
}

#ifdef _MSC_VER
// The unit's copy of map<CCharString, long>::find is the size form, as the function itself 0x0042BEF2 (20 bytes; 21 without this line). DrawMap does not call it.
#pragma optimize("s", on)
#endif
