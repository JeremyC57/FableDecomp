// CTCDRumble::OnInitialActivate() -- take the rumble def from the thing's def, start a camera earthquake at the thing, then rumble the hero's controller (scaled by distance unless the rumble is global) and time the rumble's life from its length
// Leaf: ?OnInitialActivate@CTCDRumble@@UAEXXZ
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Naming wave 18: the global stand-in g_FramesPerSecond (0x01375550) is the protected static long CMainGameComponent::ConstantFPS, read through the
//   inline static accessor GetConstantFPS() as retail code outside the class does (name-only: the bytes are unchanged).
//
// Retail 0x007F1930, 391 bytes (plain `ret`; vtable 0x012408BC slot 6, the CTCBase OnInitialActivate slot -- the catalog's
// "CTCDRumble::vfunc_6").
// Callees: CDefClassBase::GetSubDef<const CRumbleDef>(CDefPointer*) @ 0x007F1EE0, CTCBase::GetWorld @ 0x00686A70, the current game
// camera's virtual slot 9 (+0x24, fetch its camera manager), CGameCameraManager::SetEarthquakeAt(const C3DVector&, float, float,
// bool) @ 0x00699560, CThing::GetPos @ 0x004C73D0, CTCBase::GetPlayerManager @ 0x00686D40, CPlayerManager::GetMainPlayer @
// 0x00449970, CPlayer::GetPControlledCreature @ 0x00487DC0, the distance falloff exp(k * |a - b|^2) @ 0x007F1840 (`__fastcall`, two vectors),
// CThing::GetJoystickDeviceNumber @ 0x004C7CA0, the joystick device's virtual slot 17 (+0x44, start a rumble), `_ftol` @ 0x00BFEA70,
// the defs' virtual slot 1 on release. Globals: g_pInputManager 0x013B8388 (joystick table +0x2c, 8-byte entries),
// CMainGameComponent::GetConstantFPS() 0x01375550.
// Layout = Ego_r.pdb CTCDRumble (0x20): PDef +0x0c, Strength +0x10, Length +0x14, GlobalRumble +0x18, LifeTimer +0x1c; CWorld
// PCurrentGameCamera +0x34; CInitRumble {MaxLevel, Smoothness, AttackTime, DecayTime, Cumulative}; CThing PDef +0x70, Dead bit 0
// of +0x91.
// Shape: the joystick device is a named value local read BEFORE the CInitRumble is built (retail loads it between the
// scale fmul and the init stores); building init first, or binding the device as const&, reorders the tail.
// Shape: the def pointer assignment is the inline CDefPointer::operator= (release + clear, then add a reference); the decay and
// attack times are locals computed before the hero fetch; the falloff scale defaults to 1 in the def's dead frame slot.
#include "engine/C3DVector.h"

// Name fix (PLAN3 S2_SPLIT26H): the self is Ego_r.pdb / FableWin.pdb ?OnInitialActivate@CTCDRumble@@UAEXXZ (release tcd_rumble.obj, 391 bytes in
//   Ego_r; ??_7CTCDRumble@@6B@ 0x012408BC slot 6 = 0x007F1930, the CTCBase OnInitialActivate slot, rtti-vtables-full.tsv); was the non-virtual
//   ?OnInitialActivate@CTCDRumble@@QAEXXZ (declared virtual in place on the landed model; no layout change). The callee 0x007F1EE0 is
//   ??$GetSubDef@VCRumbleDef@@@CDefClassBase@@QBE_NPAV?$CDefPointer@$$CBVCRumbleDef@@@@@Z (was the row-local
//   ?GetSubDef@CThingBaseDef@@QBE_NPAV?$CDefPointer@$$CBVCRumbleDef@@@@@Z with a same-TU stand-in body over a made-up FindSubDef callee). The
//   def side moves onto the new shared engine/CRumbleDef.h (the inline StatGetTypeName under FABLE_RETAIL_CRUMBLEDEF_TYPENAME_INLINE,
//   FableWin.pdb), CThingBaseDef.h and CDefinitionManager.h, whose visible noinline FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY does the
//   stand-in's job; its pick-any COMDAT is object-identical to the home 0x007F1EE0's. PDef = def is the shared CDefPointer::operator=.
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCE
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY
#define FABLE_RETAIL_CRUMBLEDEF_TYPENAME_INLINE
#include "fable_string.h"
#include "engine/CThingBaseDef.h"
#include "engine/CRumbleDef.h"
#include "engine/CDefinitionManager.h"

class CThing {
public:
    unsigned char _pad00[0x70];
    CDefPointer<const CThingBaseDef> PDef;              // +0x70 (CThing.h's PBaseDef member type)
    unsigned char _pad74[0x91 - 0x74];
    unsigned char Dead : 1;                             // +0x91 bit 0
    const C3DVector& GetPos() const;               // 0x004C73D0
    long GetJoystickDeviceNumber() const;               // 0x004C7CA0
};
class CThingPlayerCreature : public CThing { };
class CPlayer { public:
    CThingPlayerCreature* GetPControlledCreature() const;                             // 0x00487DC0
};
// CPlayerManager: the shared model engine/CPlayerManager.h (Ego_r.pdb CPlayerManager; the five accessors declared
//   there with their retail addresses: GetPlayer 0x004498C0 / 0x00449910, GetMainPlayer 0x00449970 / 0x00449960,
//   GetMainPlayerNumber 0x00449700).
#include "engine/CPlayerManager.h"
class CGameCameraManager { public:
    void SetEarthquakeAt(const C3DVector& position, float strength, float length, bool global);   // 0x00699560
};
class CAIGameCameraBase { public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08();
    virtual bool GetGameCameraManager(CGameCameraManager** out);   // slot 9 (+0x24)
};
class CWorld { public:
    unsigned char      _pad00[0x34];
    CAIGameCameraBase* PCurrentGameCamera;              // +0x34
    bool GetGameCameraManager(CGameCameraManager** out) { return PCurrentGameCamera->GetGameCameraManager(out); }
};
struct CInitRumble {
    float MaxLevel;                                     // +0x00
    float Smoothness;                                   // +0x04
    float AttackTime;                                   // +0x08
    float DecayTime;                                    // +0x0c
    bool  Cumulative;                                   // +0x10
    CInitRumble(float maxLevel, float smoothness, float attackTime, float decayTime, bool cumulative)
        : MaxLevel(maxLevel), Smoothness(smoothness), AttackTime(attackTime), DecayTime(decayTime), Cumulative(cumulative) { }
};
struct CJoystickDevice {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04(); virtual void v05();
    virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16();
    virtual void StartRumble(long type, const CInitRumble* init, bool replace);   // slot 17 (+0x44)
};
struct CJoystickEntry {
    CJoystickDevice* Device;
    long             Index;
};
class CInputManager { public:
    unsigned char   _pad00[0x2c];
    CJoystickEntry* Joysticks;                          // +0x2c
};
extern CInputManager* GPInputManager;                   // 0x013B8388 ?GPInputManager@@3PAVCInputManager@@A
class CMainGameComponent {
protected:
    static long ConstantFPS;                             // 0x01375550 ?ConstantFPS@CMainGameComponent@@1JA (protected static)
public:
    static long __fastcall GetConstantFPS() { return ConstantFPS; }   // Ego_r / FableWin ?GetConstantFPS@CMainGameComponent@@SIJXZ (inline)
};
// Naming (NF481 gen): 0x007F1840 ?GetRumbleDistanceAttenuationAtPos@NRumble@@YIMABVC3DVector@@0@Z (was ?RumbleDistanceFalloff@@YIMABVC3DVector@@0@Z, FREE)
class C3DVector;  // NF481: forward declaration
namespace NRumble { float __fastcall GetRumbleDistanceAttenuationAtPos(C3DVector const &, C3DVector const &); }  /* NF481: PDB declaration (bodiless, r3) */   // 0x007F1840

class CTCBase {
public:
    virtual ~CTCBase();
    CThing* ParentThing;                                // +0x04
    bool    ToBeRemoved;                                // +0x08
    bool    IsInGlobalUpdateTCs;                        // +0x09
protected:
    CPlayerManager& GetPlayerManager();   // 0x00686D40
    CWorld& GetWorld() const;   // 0x00686A70
};
class CTCDRumble : public CTCBase {
public:
    CDefPointer<const CRumbleDef> PDef;                 // +0x0c
    float Strength;                                     // +0x10
    float Length;                                       // +0x14
    bool  GlobalRumble;                                 // +0x18
    long  LifeTimer;                                    // +0x1c
    virtual void OnInitialActivate();                   // slot 6 (the CTCBase OnInitialActivate override)
};

void CTCDRumble::OnInitialActivate()
{
    CDefPointer<const CRumbleDef> def;
    ParentThing->PDef->GetSubDef(&def);
    PDef = def;
    CGameCameraManager* cameraManager;
    if (GetWorld().GetGameCameraManager(&cameraManager)) {
        CThing* thing = ParentThing;
        cameraManager->SetEarthquakeAt(thing->GetPos(), Strength, Length, GlobalRumble);
    }
    float decayTime = Length * 0.8f;
    float attackTime = Length * 0.2f;
    CThing* hero = GetPlayerManager().GetMainPlayer().GetPControlledCreature();
    if (hero && !hero->Dead) {
        float scale = 1.0f;
        if (!GlobalRumble) {
            CThing* thing = ParentThing;
            scale = NRumble::GetRumbleDistanceAttenuationAtPos(thing->GetPos(), hero->GetPos());
        }
        long joystick = hero->GetJoystickDeviceNumber();
        CJoystickDevice* device = GPInputManager->Joysticks[joystick].Device;
        CInitRumble init(scale * Strength, 0.5f, attackTime, decayTime, false);
        device->StartRumble(4, &init, false);
        LifeTimer = (long)(CMainGameComponent::GetConstantFPS() * Length);
        return;
    }
    LifeTimer = -1;
}