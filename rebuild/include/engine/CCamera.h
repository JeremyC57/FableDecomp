#ifndef FABLE_ENGINE_CCAMERA_H
#define FABLE_ENGINE_CCAMERA_H
// New header (chunk 718, row 0x00487570 CPlayer::DrawFreeCamDebug). Ego_r.pdb CCamera, sizeof 0x38 (struct_layouts_egor.tsv):
// WorldPosition +0x00, RHSet +0x0C (Up, Forward), HeightLocked +0x24, ViewVecZLocked +0x25, FOVFlags +0x28, HorizontalFOV +0x2C,
// VerticalFOV +0x30, Zoom +0x34; no STL member, so the offsets hold in retail (DrawFreeCamDebug reads CPlayer::CurrentFreeCamera
// +0x40 = WorldPosition and +0x58 = RHSet.Forward). Members: the out-of-line Ego_r.pdb / FableWin.pdb ?GetHorizontalFOV@CCamera@@QBEMXZ
// (retail 0x00A0BE90) and the FableWin.pdb-only inline accessors ?PeekWorldPos@CCamera@@QBEABVC3DVector@@XZ /
// ?PeekViewDirection@CCamera@@QBEABVC3DVector@@XZ (no Ego_r.pdb copy: expanded in the release build).
#include "engine/C3DVector.h"
#include "engine/CRightHandedSet.h"
class CCamera {
public:
#ifdef FABLE_RETAIL_CGAMEPLAYERINTERFACE_CTOR
// The saved input object initializes only these two CCamera flags. Both
// members appear in the original PDB layout and the retail constructor stores.
    CCamera() : HeightLocked(false), ViewVecZLocked(false) {}
#endif
#ifdef FABLE_RETAIL_CCAMERA_TARGET_CTOR
    CCamera(const C3DVector& world_position,const C3DVector& target_position,float fov,bool is_2d);
#endif
#ifdef FABLE_RETAIL_CCAMERA_CTORS
    // Retail opt-in (chunk 2033, row 0x0069AE80 CGameCameraManager::CGameCameraManager): Ego_r.pdb / FableWin.pdb
    // ??0CCamera@@QAE@ABVC3DVector@@00MM@Z, out of line in retail at 0x00A0C130 (stores arg 1 at WorldPosition +0x00, arg 2 at
    // RHSet.Forward +0x18, arg 3 at RHSet.Up +0x0C, arg 4 at HorizontalFOV +0x2C, arg 5 at VerticalFOV +0x30; parameter names
    // descriptive), and the copy constructor ??0CCamera@@QAE@ABV0@@Z, out of line at 0x0049D380. Declarations only.
    CCamera(const C3DVector& world_position, const C3DVector& forward, const C3DVector& up, float horizontal_fov,
        float vertical_fov);                                             // 0x00A0C130
#ifndef FABLE_RETAIL_CCAMERA_RENDER_INTERPOLATION
    CCamera(const CCamera&);                                             // 0x0049D380
#endif
#endif
#ifdef FABLE_RETAIL_CCAMERA_RENDER_INTERPOLATION
    // Retail opt-in (Codex pass 17): original copy ctor/MoveTo/PointAt signatures and debug bodies.
    CCamera(const CCamera&);
    void MoveTo(const C3DVector& p){WorldPosition=p;}
    void PointAt(const C3DVector&);
#endif
    float GetHorizontalFOV() const;                                      // 0x00A0BE90
#ifdef FABLE_RETAIL_CCAMERA_FOV
    // Retail opt-in (wf2, row 0x006978D0 CGameCameraManager::GetInterpolatedCamera): Ego_r.pdb / FableWin.pdb ?GetFOV@CCamera@@QBEMXZ
    // (Ego_r 0x00B4C9A0, retail 0x00A0BEB0, landed) and ?SetFOV@CCamera@@QAEXMM@Z (Ego_r 0x00B4C9C0, retail 0x00A0BED0, landed).
    // Declarations only: no layout change.
    float GetFOV() const;                                                // 0x00A0BEB0
    void SetFOV(float horizontal_fov, float vertical_fov);               // 0x00A0BED0
#endif
#ifdef FABLE_RETAIL_CCAMERA_ANGLES
    // Opt-in (chunk 765, rows 0x0069E1B0 / 0x0069E1C0): Ego_r.pdb / FableWin.pdb ?GetAngleXY@CCamera@@QBEMXZ / ?GetAngleYZ@CCamera@@QBEMXZ,
    // out of line in retail at 0x00A0C380 / 0x00A0C3E0 (Ego_r 0x00B4CF00 / 0x00B4CF70). Declarations only.
    float GetAngleXY() const;                                            // 0x00A0C380
    float GetAngleYZ() const;                                            // 0x00A0C3E0
#endif
#ifdef FABLE_RETAIL_CCAMERA_SETVIEW
    // Opt-in (chunk 898, row 0x0084CD10 NCameraModes::SetCameraRoll): Ego_r.pdb ?SetView@CCamera@@QAEXABVC3DVector@@0@Z, out of line in
    // retail at 0x00A0BE30 (the first member of the CCamera TU; called with ecx = the camera, forward then up pushed). Declaration only.
    void SetView(const C3DVector& forward, const C3DVector& up);         // 0x00A0BE30
#endif
#ifdef FABLE_RETAIL_CCAMERA_UP_DIRECTION
    // Retail opt-in (Codex pass18): FableWin PeekUpDirection inline getter and full donor GetProjectileTrailElementFromPoint.
    const C3DVector& PeekUpDirection() const { return RHSet.GetUp(); }
#endif
#ifdef FABLE_RETAIL_CCAMERA_SETANGLEXY
    // Retail opt-in (chunk 1021): Ego_r.pdb ?SetAngleXY@CCamera@@QAEXM@Z (0x00B4D1B0), out of line in retail at 0x00A0C570.
    void SetAngleXY(float angle);                                        // 0x00A0C570
#endif
#ifdef FABLE_RETAIL_CCAMERA_SETANGLEYZ
    // Retail opt-in (b1208 run 19, row 0x00A0C6F0): Ego_r.pdb / FableWin.pdb ?SetAngleYZ@CCamera@@QAEXM@Z (FableWin 0x030F62E0), out of line in
    // retail at 0x00A0C6F0 (the CCamera TU's PDB member order: SetAngleXY 0x00A0C570, SetAngleYZ, SetAngleXZ 0x00A0C830). Declaration only.
    void SetAngleYZ(float angle);                                        // 0x00A0C6F0
#endif
#ifdef FABLE_RETAIL_CCAMERA_MOVESIDEWAYS
    // Retail opt-in (chunk Q14, row 0x00A0C1B0): Ego_r.pdb / FableWin.pdb ?MoveSideways@CCamera@@QAEXM@Z, out of line in retail at
    // 0x00A0C1B0 (the sibling of the landed ?MoveForward@CCamera@@QAEXM@Z 0x00A0C250). Declaration only.
    void MoveSideways(float distance);                                   // 0x00A0C1B0
#endif
#ifdef FABLE_RETAIL_CCAMERA_MOVEFORWARD_MOVE
    // Opt-in (wfA2, row 0x0068CB90 CInputProcessControlFreeCamera::ProcessInput): Ego_r.pdb / FableWin.pdb ?MoveForward@CCamera@@QAEXM@Z,
    // out of line in retail at 0x00A0C250 (landed), and the FableWin.pdb-only inline ?Move@CCamera@@QAEXABVC3DVector@@@Z (0x021E2CD0;
    // no Ego_r.pdb / retail copy: expanded; retail adds the offset into WorldPosition +0x00/+0x04/+0x08 in place, 0x0068CC6A..).
    void MoveForward(float distance);                                    // 0x00A0C250
    void Move(const C3DVector& offset) { WorldPosition += offset; }
#endif
    const C3DVector& PeekWorldPos() const { return WorldPosition; }
    const C3DVector& PeekViewDirection() const { return RHSet.GetForward(); }
private:
    C3DVector WorldPosition;                                             // +0x00
    CRightHandedSet RHSet;                                               // +0x0C
    bool HeightLocked;                                                   // +0x24
    bool ViewVecZLocked;                                                 // +0x25
    unsigned long FOVFlags;                                              // +0x28
    float HorizontalFOV;                                                 // +0x2C
    float VerticalFOV;                                                   // +0x30
    float Zoom;                                                          // +0x34
};
#endif
