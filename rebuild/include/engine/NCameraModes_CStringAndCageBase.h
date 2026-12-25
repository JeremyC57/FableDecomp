#ifdef FABLE_RETAIL_NCAMERAMODES_MODE_VIRTUAL_MODEL
#ifndef FABLE_ENGINE_NCAMERAMODES_CSTRINGANDCAGEBASE_H
#define FABLE_ENGINE_NCAMERAMODES_CSTRINGANDCAGEBASE_H
// Opt-in (kit C_CAMTAB_1, 2026-12-25; rows that hold a camera-mode class table): every virtual function in the order of the Ego_r.pdb /
// FableWin.pdb class record, retail members and size. Needs FABLE_RETAIL_NCAMERAMODES_CBASE_CYLINDER.
#include "engine/NCameraModes_CBase.h"
namespace NCameraModes {
class CStringAndCageBase : public CBase {
public:
    CStringAndCageBase(CGameCameraManager& cam_man, const CDefPointer<const CCameraModeDef>& cam_mode_def, float string_length, float cage_radius, float height_offset)
        : CBase(cam_man, cam_mode_def), DesiredHeightOffset(height_offset), DesiredStringLength(string_length), DesiredCageRadius(cage_radius),
          NextAutoGoBehindWF(-1), TimerForExpansion(-1) {}
    virtual ~CStringAndCageBase() {}
    virtual void Update();                                       // slot 1, 0x008728C0
    virtual void OnInit();                                       // slot 21, 0x00872630
    virtual void OnDie();                                        // slot 22, 0x0069DD00
    virtual void OnReset();                                      // slot 23, 0x00871EC0
    virtual bool IsShortenOnOcclusion() const;                   // slot 6, 0x0069DD10
    virtual bool IsStringAndCage() const;                        // slot 14, 0x0069DD20
    virtual bool IsAvoidLandscape() const;                       // slot 9, 0x0069DD30
protected:
    virtual C3DVector GetStringBaseOffset() const;               // slot 24, 0x0069DD40
    virtual C3DVector GetCageBaseOffset() const;                 // slot 25, 0x0069DD60
    virtual void SetUpPhysics();                                 // slot 26, 0x0069DD80
    virtual bool IsZTargeting() const;                           // slot 27, 0x0069DD90
    virtual bool IsAutoGoBehind() const;                         // slot 28, 0x0069DDA0
    virtual float GetAutoGoBehindTime() const;                   // slot 29, 0x0069DDB0
    virtual void SetSACPosition(const C3DVector& pos);           // slot 30, 0x0069DDC0
    virtual bool IsDriftToMaxStringLength() const;               // slot 31, 0x0069DDE0
private:
    float DesiredHeightOffset, DesiredStringLength, DesiredCageRadius;
    float CurrentHeightOffset, CurrentStringLength, CurrentCageRadius;
    long NextAutoGoBehindWF, TimerForExpansion;
    bool DriftToMaxStringLength;
};
}
FABLE_STATIC_ASSERT(sizeof(NCameraModes::CStringAndCageBase) == 0xc8);
#endif
#else
#ifndef FABLE_ENGINE_NCAMERAMODES_CSTRINGANDCAGEBASE_H
#define FABLE_ENGINE_NCAMERAMODES_CSTRINGANDCAGEBASE_H
#include "engine/NCameraModes_CBase.h"
// Layout: Ego_r class0xec, base0xc8; native base0xa4 and class0xc8.
// Exact private members and access independently present in both original PDBs.
namespace NCameraModes {
class CStringAndCageBase : public CBase {
#ifdef FABLE_RETAIL_NCAMERAMODES_CSTRINGANDCAGE_CONSTRUCT
public:
    virtual void Update();
    CStringAndCageBase(CGameCameraManager&,const CDefPointer<const CCameraModeDef>&,float,float,float);
#endif
#ifdef FABLE_RETAIL_NCAMERAMODES_CSTRINGANDCAGEBASE_ONINITDIE
    // Opt-in (b1208 run 14, row 0x0069A2A0): Ego_r.pdb 0x008602B0 / FableWin.pdb 0x029CFB20 ?OnInit@CStringAndCageBase@NCameraModes@@UAEXXZ
    // and FableWin.pdb 0x021FFE40 ?OnDie@CStringAndCageBase@NCameraModes@@UAEXXZ (slot 22, 0x0069DD00; also declared by the _VSLOTS block),
    // the overrides of CBase's pure slots 21 / 22 (FABLE_RETAIL_NCAMERAMODES_CBASE_CYLINDER), so the modes stay concrete over that CBase.
    // Declarations only: no layout change.
public:
    virtual void OnInit();
#ifndef FABLE_RETAIL_NCAMERAMODES_CSTRINGANDCAGEBASE_VSLOTS
    virtual void OnDie();
#endif
#endif
private:
    float DesiredHeightOffset,DesiredStringLength,DesiredCageRadius;
    float CurrentHeightOffset,CurrentStringLength,CurrentCageRadius;
    long NextAutoGoBehindWF,TimerForExpansion;
    bool DriftToMaxStringLength;
    void UpdateXYVars();
#ifdef FABLE_RETAIL_NCAMERAMODES_UPDATESTRINGLENGTH_PASS32
    bool UpdateStringLength(C3DVector& pos) const;
#endif
#ifdef FABLE_RETAIL_NCAMERAMODES_CSTRINGANDCAGEBASE_GETZCOORD
    // Opt-in (NF202, 2026-11-20, q12240, row 0x00871D30): Ego_r.pdb 0x0085F880 + FableWin.pdb 0x029D03C0
    // ?GetZCoord@CStringAndCageBase@NCameraModes@@ABEMXZ (private const), out of line at 0x00871D30. Declaration only.
    float GetZCoord() const;                                             // 0x00871D30
#endif
#ifdef FABLE_RETAIL_NCAMERAMODES_CSTRINGANDCAGEBASE_AUTOGOBEHIND
    // Opt-in (w24A, row 0x00872110): Ego_r.pdb / FableWin.pdb ?UpdateAutoGoBehind@CStringAndCageBase@NCameraModes@@ABEXAAVC3DVector@@@Z
    // (private const, out of line at 0x00872110). Declaration only.
    void UpdateAutoGoBehind(C3DVector& go_to) const;                     // 0x00872110
#endif
#ifdef FABLE_RETAIL_NCAMERAMODES_CSTRINGANDCAGEBASE_VSLOTS
    // agentFAM03 (2026-11-11): retail virtuals missing from this declaration, declaration only (no layout change).
    // Slots: the TLC vtable aligned with the Xbox 360 Test PDB order on TLC-named slots; spellings: Ego_r / FableWin name sets.
public:
    virtual bool IsShortenOnOcclusion() const;  // slot 6, 0x0069DD10
public:
    virtual bool IsAvoidLandscape() const;  // slot 9, 0x0069DD30
public:
    virtual bool IsStringAndCage() const;  // slot 14, 0x0069DD20
public:
    virtual void OnDie();  // slot 22, 0x0069DD00
protected:
#ifdef FABLE_RETAIL_NCAMERAMODES_CSTRINGANDCAGEBASE_VSLOTS_MORE
// agentFAM04 (2026-11-11): slots 24 / 25 of the CStringAndCageBase vtable 0x0125C37C (Ego_r / FableWin
// ?GetStringBaseOffset@CStringAndCageBase@NCameraModes@@MBE?AVC3DVector@@XZ, ?GetCageBaseOffset@..@MBE?AVC3DVector@@XZ), nested in the
// VSLOTS block so the declaration order stays the slot order. Declarations only.
    virtual C3DVector GetStringBaseOffset() const;  // slot 24, 0x0069DD40
    virtual C3DVector GetCageBaseOffset() const;  // slot 25, 0x0069DD60
protected:
#endif // FABLE_RETAIL_NCAMERAMODES_CSTRINGANDCAGEBASE_VSLOTS_MORE
    virtual void SetUpPhysics();  // slot 26, 0x0069DD80
protected:
    virtual bool IsZTargeting() const;  // slot 27, 0x0069DD90
protected:
    virtual bool IsAutoGoBehind() const;  // slot 28, 0x0069DDA0
protected:
#ifdef FABLE_RETAIL_NCAMERAMODES_CSTRINGANDCAGEBASE_VSLOTS_MORE2
// agentFAM04 (2026-11-11): slot 29 (Ego_r / FableWin ?GetAutoGoBehindTime@CStringAndCageBase@NCameraModes@@MBEMXZ); slot 30 is not
// declared (no row needs it), so a TU with this block has slot 31 one place early: declarations only, no row calls these. 
    virtual float GetAutoGoBehindTime() const;  // slot 29, 0x0069DDB0
#ifdef FABLE_RETAIL_NCAMERAMODES_UPDATESTRINGLENGTH_PASS32
    virtual void SetSACPosition(const C3DVector& pos);  // slot 30, 0069DDC0
#endif
protected:
#endif // FABLE_RETAIL_NCAMERAMODES_CSTRINGANDCAGEBASE_VSLOTS_MORE2
    virtual bool IsDriftToMaxStringLength() const;  // slot 31, 0x0069DDE0
public:
#endif
};
}
#endif
#endif // FABLE_RETAIL_NCAMERAMODES_MODE_VIRTUAL_MODEL
