#ifdef FABLE_RETAIL_NCAMERAMODES_MODE_VIRTUAL_MODEL
#ifndef FABLE_ENGINE_NCAMERAMODES_CSIMPLEPOINTBASE_H
#define FABLE_ENGINE_NCAMERAMODES_CSIMPLEPOINTBASE_H
// Opt-in (kit C_CAMTAB_1, 2026-12-25; rows that hold a camera-mode class table): every virtual function in the order of the Ego_r.pdb /
// FableWin.pdb class record, retail members and size. Needs FABLE_RETAIL_NCAMERAMODES_CBASE_CYLINDER.
#include "engine/NCameraModes_CBase.h"
namespace NCameraModes {
class CSimplePointBase : public CBase {
public:
#ifdef FABLE_RETAIL_NCAMERAMODES_CSIMPLEPOINTBASE_CTOR_INLINE
    CSimplePointBase(CGameCameraManager& cam_man, const CDefPointer<const CCameraModeDef>& cam_mode_def, const C3DVector& start_pos, const C3DVector& look_at,
                     bool allow_look_around)
        : CBase(cam_man, cam_mode_def), Position(start_pos), LookAtPos(look_at), AllowLookAround(allow_look_around) {}   // 0x00873A10
#else
    CSimplePointBase(CGameCameraManager& cam_man, const CDefPointer<const CCameraModeDef>& cam_mode_def, const C3DVector& start_pos, const C3DVector& look_at,
                     bool allow_look_around);                    // 0x00873A10
#endif
    virtual void OnInit();                                       // slot 21, 0x008734F0
    virtual void Update();                                       // slot 1, 0x00873530
    virtual void OnDie();                                        // slot 22, 0x00873570
    virtual bool IsUseRightStickLookAround() const;              // slot 4, 0x00873A80
private:
    C3DVector StartPos, Position, LookAtPos;                     // +0xa4
    bool AllowLookAround;                                        // +0xc8
};
}
FABLE_STATIC_ASSERT(sizeof(NCameraModes::CSimplePointBase) == 0xcc);
#endif
#else
#ifndef FABLE_ENGINE_NCAMERAMODES_CSIMPLEPOINTBASE_H
#define FABLE_ENGINE_NCAMERAMODES_CSIMPLEPOINTBASE_H
#ifdef FABLE_RETAIL_NCAMERAMODES_LOOKATFRONT_PASS27
// Ego_r CSimplePointBase data and FableWin virtuals and constructor in cm_first_person.obj.
// The retail constructor at 0x00873A10 copies Position and LookAtPos, then stores AllowLookAround. StartPos has its default constructor.
#include "engine/NCameraModes_CBase.h"
namespace NCameraModes
{
class CSimplePointBase : public CBase
{
public:
    CSimplePointBase(CGameCameraManager& cam_man, const CDefPointer<const CCameraModeDef>& cam_mode_def,
                     const C3DVector& start_pos, const C3DVector& look_at, bool allow_look_around);
    virtual void OnInit();
    virtual void Update();
    virtual void OnDie();
    virtual bool IsUseRightStickLookAround() const;

private:
    C3DVector StartPos;
    C3DVector Position;
    C3DVector LookAtPos;
    bool AllowLookAround;
};
FABLE_STATIC_ASSERT_AT(25, sizeof(CSimplePointBase)==0xcc);
}
#endif
#endif
#endif // FABLE_RETAIL_NCAMERAMODES_MODE_VIRTUAL_MODEL
