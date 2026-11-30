// CPlayer::UpdateFreeCamera() -- per-frame free-camera update: remember last frame's camera, and while the free camera is in use with a controlled creature, either point the camera at the creature's graphic helper point (YZ tracking) or turn it to face that point in XY (plain tracking), then publish the working camera as the free camera
// Leaf: ?UpdateFreeCamera@CPlayer@@QAEXXZ
// (Ego_r.pdb / FableWin.pdb ?UpdateFreeCamera@CPlayer@@QAEXXZ, public: the engine/CPlayer.h FABLE_RETAIL_PLAYER declaration. NF551 moved
// the body off the CPlayer_Methods carrier onto the header class; the free-camera flags are the header's retail-offset members
// UsingFreeCamera / FreeCameraTrackingPlayer / FreeCameraTrackingPlayerYZ +0x220..+0x222, the carrier's accessors file-local helpers.)
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Plan phase 2 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end().
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004884D0, length 331 bytes (+ int3 padding), plain `ret`.
// Identity: Ego_r.pdb / FableWin.pdb `?UpdateFreeCamera@CPlayer@@QAEXXZ`.
// Callees: CBaseIntelligentPointer::GetPItem 0x00A01B50 (twice on ControlledCreature), CVectorMap<ETCInterfaceType,
// CTCBase*>::LowerBound 0x0040F020 (inline lookup of type 0x5B = CTCGraphicAppearance, bit 27 of +0x28),
// NGraphicAppearance::CTCGraphicAppearance::GetStaticFocalPos() const 0x004C10E0 (Ego_r / FableWin
// ?GetStaticFocalPos@CTCGraphicAppearance@NGraphicAppearance@@QBE?AVC3DVector@@XZ, the shared header's PASS22_STATICFOCAL
// declaration; a C3DVector through a hidden pointer),
// CCamera::PointAt(const C3DVector&) 0x00A0C2B0, CCamera XY-angle setter 0x00A0C570 (takes the angle in turns),
// the fmod intrinsic `_CIfmod` 0x00BFEB28; pool constants 1/(2*pi) 0x01237F08, 0.0f 0x0122DEDC, 1.0f 0x0122DED8,
// 1.0 (double) 0x01237F00.
// Layout: engine/CPlayer.h for ControlledCreature +0x2C and the three CCamera blocks (CurrentFreeCamera +0x40,
// FreeCamera +0x78, OldFreeCamera +0xB0, 0x38 bytes each, copied with `rep movsd`). Retail's flag block sits 8 bytes
// below the PDB (PlayerModes is a narrower list in retail, as the landed SetControlledCreature 0x00487CF0 shows:
// InitialPlayerModeSet +0x216), so UsingFreeCamera / FreeCameraTrackingPlayer / FreeCameraTrackingPlayerYZ are read
// at retail +0x220/+0x221/+0x222: the header's members.
// Shape: the YZ-tracking arm (+0x222) is tested first and is an if/else-if with the XY arm (VC duplicates the tail
// copy into the first arm); the camera position is a `const C3DVector&` local (retail reads Y as [esi+4]);
// HasTC + the landed ternary GetTC with an uninitialised component pointer (the miss arm loads the dead key
// slot); the angle is atan2 in turns wrapped into [0,1) by fmod.
#define FABLE_RETAIL_PLAYER
#include "engine/CPlayer.h"
#include <math.h>

class CTCBase;
class CBaseObject;

#include "engine/C3DVector.h"

class CCamera { public:                                        // 0x38 bytes
    C3DVector Position;                                 // +0x00
    unsigned char _body[0x38 - 0x0c];
    void PointAt(const C3DVector& target);              // 0x00A0C2B0
    void SetAngleXY(float turns);                       // 0x00A0C570
};

#define FABLE_RETAIL_CTHING
#include "engine/CThing.h"
#include "engine/CVectorMap.h"
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;

#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_PASS22_STATICFOCAL
#include "engine/NGraphicAppearance_CTCGraphicAppearance.h"   // GetStaticFocalPos() const 0x004C10E0
using NGraphicAppearance::CTCGraphicAppearance;

class CBaseIntelligentPointer {
public:
    virtual void v00();
    CBaseObject* PItem;                                 // +0x04
    CBaseObject* GetPItem() const;                      // 0x00A01B50
};
template <class T> class CIntelligentPointer : public CBaseIntelligentPointer {
public:
    T* GetPItem() const { return (T*)CBaseIntelligentPointer::GetPItem(); }
};

static inline CIntelligentPointer<CThing>& ControlledCreaturePointer(CPlayer* player) { return *reinterpret_cast<CIntelligentPointer<CThing>*>(player->ControlledCreature); }
static inline CCamera& CurrentCamera(CPlayer* player) { return *reinterpret_cast<CCamera*>(player->CurrentFreeCamera); }
static inline CCamera& FreeCam(CPlayer* player) { return *reinterpret_cast<CCamera*>(player->FreeCamera); }
static inline CCamera& OldCam(CPlayer* player) { return *reinterpret_cast<CCamera*>(player->OldFreeCamera); }

void CPlayer::UpdateFreeCamera()
{
    OldCam(this) = FreeCam(this);
    if (UsingFreeCamera && ControlledCreaturePointer(this).GetPItem()) {
        CThing* creature = ControlledCreaturePointer(this).GetPItem();
        CTCGraphicAppearance* appearance;
        if (creature->HasTC(TCI_GRAPHIC_APPEARANCE_NEW))
            appearance = ((CTCGraphicAppearance*)&creature->GetTC(TCI_GRAPHIC_APPEARANCE_NEW));
        if (FreeCameraTrackingPlayerYZ) {
            C3DVector target = appearance->GetStaticFocalPos();
            CurrentCamera(this).PointAt(target);
        } else if (FreeCameraTrackingPlayer) {
            C3DVector target = appearance->GetStaticFocalPos();
            const C3DVector& from = CurrentCamera(this).Position;
            float angle = (float)(atan2(target.X - from.X, target.Y - from.Y) * 0.15915494f);
            if (angle < 0.0f || angle >= 1.0f) {
                angle = (float)fmod((double)angle, 1.0);
                if (angle < 0.0f)
                    angle += 1.0f;
            }
            CurrentCamera(this).SetAngleXY(angle);
        }
    }
    FreeCam(this) = CurrentCamera(this);
}
