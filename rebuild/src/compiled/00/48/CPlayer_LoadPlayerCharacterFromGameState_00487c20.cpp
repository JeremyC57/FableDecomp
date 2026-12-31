// CPlayer::LoadPlayerCharacterFromGameState(const CPlayerSave& save) -- after a load: bring in the saved character's region, find the character by UID, move the player's map position onto it and adopt it as the player character
// Leaf: ?LoadPlayerCharacterFromGameState@CPlayer@@AAE_NABVCPlayerSave@NPlayerManager@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00487C20, 192 bytes (+ int3 padding), `ret 4`.
// Callees: the world's GetWorldMap (vtable slot 12, +0x30, three times) and GetThingManager (slot 3, +0xC),
//   CWorldMap::GetRegionNumberFromName(const CCharString&) 0x004FC210, CWorldMap::LoadRegion 0x00500540,
//   CThingManager::GetPThingWithUID(__int64) 0x0051ED80 (catalogued "CStopWatch::GetTicks"), CThing::GetPos 0x004C73D0
//   (catalogued "CVertexBufferWin32::DoSizeof"), CWorldMap::SetPlayerPos(long, const C3DVector&, ELoadType) 0x005063E0,
//   CBaseIntelligentPointer ctor 0x00A01B10 / SetPItem 0x00A01B90 / GetPItem 0x00A01B50 / dtor 0x00A01C10.
// Shape: CPlayerSave (Ego_r.pdb: CharacterUID ulong64 +0, RegionName CCharString +8). Every world-map call goes back
//   through the world's virtual GetWorldMap (the arguments are pushed first, then the vtable read). The success path is nested
//   (`if (region != 0) { ... if (thing != 0) { ...; return true; } } return false;`) so both failures share the one
//   short epilogue at the end. The adopt step is
//   `PlayerCharacter = CIntelligentPointer<CThingPlayerCreature>(thing)`: a temporary intelligent pointer (vtable
//   0x01231C4C) built in the frame, copied with the inline operator= (`SetPItem(other.GetPItem())`) and destroyed. The
//   world is held in ebx for the SetPlayerPos call: VC reads `World` before evaluating the GetPos argument.
//   Members (World +0x1C, Number +0x28, PlayerCharacter +0x34) from engine/CPlayer.h.
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGPLAYERCREATURE
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CPLAYER_LOADPLAYERCHARACTERFROMGAMESTATE
#include "engine/CPlayer.h"

class CCharStringData;
#define FABLE_RETAIL_CCHARSTRING
#include "engine/CThing.h"
namespace NPlayerManager {
class CPlayerSave {                                         // Ego_r.pdb NPlayerManager::CPlayerSave
public:
    unsigned __int64 CharacterUID;                          // +0x00
    CCharString      RegionName;                            // +0x08
};
}

class C3DVector;
class CBaseObject;

class CThingPlayerCreature;
class CThingManager { public:
    CThing* GetPThingWithUID(unsigned __int64 uid);                   // 0x0051ED80
};

class CWorldMap { public:
    // NF108 (2026-11-19, q4648): ELoadType is nested in CWorldMap (Ego_r.pdb / FableWin.pdb LF_ENUMERATE WAIT_FOR_LOAD 0,
    //   DONT_WAIT_FOR_LOAD 1; engine/CWorldMap.h), so LoadRegion 0x00500540 is ?LoadRegion@CWorldMap@@QAEXJW4ELoadType@1@_N@Z and
    //   SetPlayerPos 0x005063E0 is ?SetPlayerPos@CWorldMap@@QAEXJABVC3DVector@@W4ELoadType@1@@Z (both PDBs; was typedef long / bool).
    enum ELoadType { WAIT_FOR_LOAD = 0, DONT_WAIT_FOR_LOAD = 1 };
    long GetRegionNumberFromName(const CCharString& name) const;          // 0x004FC210
    void LoadRegion(long region, ELoadType loadType, bool b);             // 0x00500540
    void SetPlayerPos(long player, const C3DVector& position, ELoadType loadType);   // 0x005063E0
};

struct CWorldCalls {
    virtual void v00(); virtual void v01(); virtual void v02();
    virtual CThingManager* GetThingManager();               // slot 3 (+0xC)
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08();
    virtual void v09(); virtual void v10(); virtual void v11();
    virtual CWorldMap* GetWorldMap();                       // slot 12 (+0x30)
};

#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#include "engine/CIntelligentPointer.h"
#include "engine/CThingPlayerCreature.h"

// Typed views of the header's opaque members, for the function below.
struct CPlayer_Methods : CPlayer {
    CWorldCalls* GetWorld() { return reinterpret_cast<CWorldCalls*>(World); }
    CIntelligentPointer<CThingPlayerCreature>& PlayerCharacterPointer() { return *reinterpret_cast<CIntelligentPointer<CThingPlayerCreature>*>(this->PlayerCharacter); }
};

bool CPlayer::LoadPlayerCharacterFromGameState(const NPlayerManager::CPlayerSave& save)
{
    CPlayer_Methods* self = static_cast<CPlayer_Methods*>(this);
    long region = self->GetWorld()->GetWorldMap()->GetRegionNumberFromName(save.RegionName);
    if (region != 0) {
        self->GetWorld()->GetWorldMap()->LoadRegion(region, CWorldMap::WAIT_FOR_LOAD, true);
        CThing* thing = self->GetWorld()->GetThingManager()->GetPThingWithUID(save.CharacterUID);
        if (thing != 0) {
            self->GetWorld()->GetWorldMap()->SetPlayerPos(Number, thing->GetPos(), CWorldMap::WAIT_FOR_LOAD);
            self->PlayerCharacterPointer() = CIntelligentPointer<CThingPlayerCreature>((CThingPlayerCreature*)thing);
            return true;
        }
    }
    return false;
}