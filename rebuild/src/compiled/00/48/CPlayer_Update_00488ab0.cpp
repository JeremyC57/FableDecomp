// CPlayer::Update() -- per-frame player tick: set up the initial player mode once loading has finished, count the respawn delay down, and keep the world map's record of this player's position in step with the controlled creature
// Leaf: ?Update@CPlayer@@QAEXXZ
// (Ego_r.pdb / FableWin.pdb ?Update@CPlayer@@QAEXXZ: the engine/CPlayer.h FABLE_RETAIL_PLAYER declaration. NF551 moved the body off the
// CPlayer_Methods carrier onto the header class. Retail inlines InitialiseIfUninitialised (out of line at 0x00488A80); its body is
// spelled in place, so this object defines no copy of 0x00488A80's strong self. SetupInitialPlayerMode is the
// FABLE_RETAIL_PLAYER_SWITCHCHARACTERS declaration.)
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00488AB0, length 111 bytes.
// Callees: CDisplayEngine::IsInitialFadeActive @ 0x004349E0, CPlayer::SetupInitialPlayerMode @ 0x004887C0,
// CBaseIntelligentPointer::GetPItem @ 0x00A01B50 (twice), CThing::PeekPos @ 0x006A4D00, the world's GetWorldMap
// (vtable slot 12, +0x30), CWorldMap::SetPlayerPos(long, const C3DVector&, ELoadType) @ 0x005063E0.
// Layout: engine/CPlayer.h (Component +0x14, World +0x1C, Number +0x28, ControlledCreature +0x2C,
// PlayerRespawnDelay +0x3C); InitialPlayerModeSet is retail +0x216 (PDB +0x21E: PlayerModes is 8 bytes narrower).
// Shape: the landed CPlayer::InitialiseIfUninitialised body (0x00488A80) in place first; the position update is
// `World->GetWorldMap()->SetPlayerPos(Number, creature->PeekPos(), 0)` (world in edi, its vtable read after the
// argument pushes).
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_PLAYER_SWITCHCHARACTERS
#include "engine/CPlayer.h"

// LF1 (link-first, 2026-12-19): the component's +0x28 word is PDisplayEngine (CMainGameComponent, boost::scoped_ptr<CDisplayEngine>), and the
//   out-of-line 0x004349E0 is Ego_r.pdb / FableWin.pdb ?IsInitialFadeActive@CDisplayEngine@@QBE_NXZ (engine/CDisplayEngine.h declaration).
#define FABLE_RETAIL_CDISPLAYENGINE_ISINITIALFADEACTIVE_DECL
#include "engine/CDisplayEngine.h"

struct CMainGameComponentCalls {
    unsigned char _pad_0x00[0x28];
    CDisplayEngine* PDisplayEngine;                                   // +0x28
};

class C3DVector;
class CThingPhysical { public:
    const C3DVector& PeekPos() const;                   // 0x006A4D00
};
struct CThingCalls : public CThingPhysical {
};

class CBaseObject;
class CBaseObjectPointer;
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"

// NF108 (2026-11-19, q4648): the CWorldMapCalls stand-in (typedef long ELoadType) replaced by the shared engine/CWorldMap.h retail
//   branch with its SETPLAYERPOS opt-in: ?SetPlayerPos@CWorldMap@@QAEXJABVC3DVector@@W4ELoadType@1@@Z (Ego_r.pdb / FableWin.pdb, nested ELoadType).
#define FABLE_RETAIL_CWORLDMAP
#define FABLE_RETAIL_CWORLDMAP_SETPLAYERPOS
#include "engine/CWorldMap.h"

struct CWorldCalls {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04(); virtual void v05();
    virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual CWorldMap* GetWorldMap();                       // slot 12 (+0x30)
};

static inline CBaseIntelligentPointer& ControlledCreaturePointer(CPlayer* player)
{
    return *reinterpret_cast<CBaseIntelligentPointer*>(player->ControlledCreature);
}

void CPlayer::Update()
{
    if (!InitialPlayerModeSet) {                                  // CPlayer::InitialiseIfUninitialised (0x00488A80), in place
        if (!reinterpret_cast<CMainGameComponentCalls*>(this->Component)->PDisplayEngine->IsInitialFadeActive()) {
            InitialPlayerModeSet = true;
            SetupInitialPlayerMode();
        }
    }
    if (PlayerRespawnDelay > 0)
        --PlayerRespawnDelay;
    if (ControlledCreaturePointer(this).GetPItem())
        reinterpret_cast<CWorldCalls*>(World)->GetWorldMap()->SetPlayerPos(Number, ((CThingCalls*)ControlledCreaturePointer(this).GetPItem())->PeekPos(), CWorldMap::WAIT_FOR_LOAD);
}
