#ifndef FABLE_ENGINE_CTCCAMERAPOINTSCRIPTEDSPLINE_H
#define FABLE_ENGINE_CTCCAMERAPOINTSCRIPTEDSPLINE_H
// CTCCameraPointScriptedSpline (agentC37, row 0x0075D580): the scripted camera spline component (RTTI base CTCCameraPointDefinitionBase).
// Members and order: Ego_r.pdb (struct_layouts_egor.tsv, 220 bytes there). Retail offsets differ because the retail STLport vector is 12
// bytes (PDB 16), its iterator a plain pointer and the STLport list 4 bytes (PDB 12): KeyCameras +0x68, PPositionSpline +0x78,
// MyMessages +0x98, MessageToBeSent +0x9C, NextCrossInvalid +0xA0, PauseFor +0xA8, NodeToStartOn +0xB4, NodeToEndOn +0xB8,
// AnimationSpeed +0xBC (rows 0x0075D050, 0x0075CFE0, 0x0075D580), ValidAnimList +0xC0 (row 0x0075D8B0; its retail size is not proven,
// so it is not modelled and the class has no sizeof assert).
// Needs FABLE_RETAIL_CTCBASE, FABLE_RETAIL_CCHARSTRING; the transform helpers need FABLE_RETAIL_CTCCAMERAPOINTDEFINITIONBASE_TRANSFORM.
#include <stddef.h>
#include "rebuild_abi.h"
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/C3DVector.h"
#include "engine/CCountedPointer.h"
#include "engine/CCardinalSpline.h"
#include "engine/CTCCameraPointGeneralCase.h"
#ifdef FABLE_RETAIL_CTCCAMERAPOINTSCRIPTEDSPLINE_VALIDANIMLIST
#include "stlport/fable_map.h"
#endif
class CRightHandedSet;
#ifdef FABLE_RETAIL_CTCCAMERAPOINTSCRIPTEDSPLINE_EDITUPDATEINSERT
class CCamera;
#endif
class CTCCameraPointScriptedSpline : public CTCCameraPointDefinitionBase {
public:
#ifdef FABLE_RETAIL_VT_CTCCAMERAPOINTSCRIPTEDSPLINE
    // Opt-in of the row that stores the class table 0x0126A0BC: every virtual function as FableWin.pdb lists it for the class, and the constructor.
    // Needs FABLE_RETAIL_VT_CTCCAMERAPOINT and FABLE_RETAIL_CTCCAMERAPOINTSCRIPTEDSPLINE_VALIDANIMLIST.
    virtual CCharString GetClassTypeName() const;
    virtual ECameraPointType GetCameraPointType() const;
    virtual bool HasFrameUpdate() const;
    virtual void OnSerialseLeaf(CPersistContext&);
    virtual bool IsLeafCriteriaMet();
    virtual void OnInitialActivate();
    CTCCameraPointScriptedSpline(CThing& thing);             // 0x0075DD10
#endif
#ifdef FABLE_RETAIL_CTCCAMERAPOINTDEFINITIONBASE_GETPOINTTYPE
    // FableWin.pdb ?StatGetCameraPointType@CTCCameraPointScriptedSpline@@SI?AW4ECameraPointType@@XZ; no retail copy (the leaf's slot 28 0x0075FBF0 returns 7).
    static ECameraPointType FABLE_FASTCALL StatGetCameraPointType() { return CAMERA_POINT_TYPE_SCRIPTED_SPLINE; }
#endif
#ifdef FABLE_RETAIL_CTCCAMERAPOINTSCRIPTEDSPLINE_GETCAMERAPOINTTYPE
    // Opt-in (row 0x0075FBF0): ?GetCameraPointType@CTCCameraPointScriptedSpline@@UBE?AW4ECameraPointType@@XZ, the slot-28 override (vftable
    // 0x0126A0BC). Both PDBs list it; declaration only, no layout change.
    virtual ECameraPointType GetCameraPointType() const;                 // 28 0x0075FBF0
#endif
    #ifdef FABLE_RETAIL_SCRIPTED_SPLINE_UPDATE_PASS29
private:
    void UpdateSplines();
public:
    void EstimateKeyIndex();
    #endif
#ifdef FABLE_RETAIL_CAMERA_MESSAGE_SEARCH_PASS32
    bool HasMessage(const CCharString& message);
#endif
#ifdef FABLE_RETAIL_CTCCAMERAPOINTSCRIPTEDSPLINE_EDITUPDATEINSERT
    // Opt-in (row 0x0075E460): Ego_r.pdb / FableWin.pdb ?EditUpdateInsert@CTCCameraPointScriptedSpline@@QAEXABVCCamera@@@Z. Declarations only.
    void EditUpdateInsert(const CCamera& camera);            // 0x0075E460
#ifndef FABLE_RETAIL_SCRIPTED_SPLINE_UPDATE_PASS29
private:
    void UpdateSplines();                                    // 0x0075DDF0
public:
#endif
#endif
#ifdef FABLE_RETAIL_CTCCAMERAPOINTSCRIPTEDSPLINE_ONSERIALSELEAF
    // Opt-in (row 0x0075E4C0): ?OnSerialseLeaf@CTCCameraPointScriptedSpline@@UAEXAAVCPersistContext@@@Z (all three PDBs), slot 33 of the class table
    // 0x0126A0BC, and the inline members of CKeyCamera that it expands. No layout change.
    virtual void OnSerialseLeaf(CPersistContext& context);   // 0x0075E4C0
#endif
    class CKeyCamera {                                       // 56 bytes (Ego_r.pdb)
    public:
#if defined(FABLE_RETAIL_SCRIPTED_SPLINE_UPDATE_PASS29) || defined(FABLE_RETAIL_CTCCAMERAPOINTSCRIPTEDSPLINE_ONSERIALSELEAF)
        const C3DVector& GetPosition()const{return Pos;}
        const C3DVector& GetLookDirection()const{return LookDirection;}
        float GetFOV()const{return FOV;}
        float GetRoll()const{return Roll;}
        float GetShuttleSpeed()const{return ShuttleSpeed;}
        float GetAnimationSpeed()const{return SpeedFraction;}
        float GetDuration()const{return Duration;}
#endif
        float GetPauseTime() const { return PauseTime; }     // FableWin ?GetPauseTime@CKeyCamera@CTCCameraPointScriptedSpline@@QBEMXZ
#ifdef FABLE_RETAIL_CTCCAMERAPOINTSCRIPTEDSPLINE_KEYCAMERA_CTORS
        // Opt-in (rows 0x0075EF00 0x0075F0E0 0x0075F130 0x0075F180 0x0075F1F0 0x0075F3E0 0x0075F860 0x0075FAA0 0x0075FAE0): FableWin.pdb
        // ??0CKeyCamera@CTCCameraPointScriptedSpline@@QAE@ABVC3DVector@@0MMMMM@Z, the copy constructor (Ego_r.pdb too) and
        // ??4CKeyCamera@CTCCameraPointScriptedSpline@@QAEAAV01@ABV01@@Z, all out of line in retail. Declarations only, no layout change.
        CKeyCamera(const C3DVector& pos, const C3DVector& look_direction, float fov, float roll, float shuttle_speed, float duration, float pause_time);   // 0x0075F180
        CKeyCamera(const CKeyCamera& other);                 // 0x0075F1F0
        CKeyCamera& operator=(const CKeyCamera& other);      // 0x0075EF00
#endif
#ifdef FABLE_RETAIL_CTCCAMERAPOINTSCRIPTEDSPLINE_ONSERIALSELEAF
        CCharString GetEvent() const { return EventName; }
        void SetEvent(const CCharString& event) { EventName = event; }
        void SetAnimationSpeed(float speed) { SpeedFraction = speed; }
#else
        CCharString GetEvent() const;                        // 0x0075C9B0 FableWin ?GetEvent@CKeyCamera@CTCCameraPointScriptedSpline@@QBE?AVCCharString@@XZ
#endif
        float DeltaIndex;                                    // +0x00
        C3DVector Pos;                                       // +0x04
        C3DVector LookDirection;                             // +0x10
        float FOV;                                           // +0x1c
        float Roll;                                          // +0x20
        float ShuttleSpeed;                                  // +0x24
        float Duration;                                      // +0x28
        float PauseTime;                                     // +0x2c
        CCharString EventName;                               // +0x30
        float SpeedFraction;                                 // +0x34
    };
    // Ego_r 0x0076D6E0 / FableWin 0x025C98E0 ?UpdateCameraParams@CTCCameraPointScriptedSpline@@QAEMMAAVC3DVector@@0AAM1AA_NPBV2@PBVCRightHandedSet@@@Z
    float UpdateCameraParams(float index, C3DVector& pos, C3DVector& view_dir, float& fov, float& roll, bool& finished,
                             const C3DVector* origin, const CRightHandedSet* axes);                       // 0x0075D580
    long GetKeyCamera(float index) const;                    // 0x0075CFE0 ?GetKeyCamera@CTCCameraPointScriptedSpline@@QBEJM@Z
#ifdef FABLE_RETAIL_SCRIPTED_SPLINE_UPDATE_PASS29
    void InitialiseSpline(long start_node,long end_node) {
    AnimationSpeed=0.0f; PauseFor=0.0f; NodeToStartOn=start_node; NodeToEndOn=end_node;
    if(NodeToEndOn==-1)NodeToEndOn=KeyCameras.size()-1;
 }
#else
    void InitialiseSpline(long start_node, long end_node);
#endif   // 0x0075D050 ?InitialiseSpline@CTCCameraPointScriptedSpline@@QAEXJJ@Z

    C3DVector EditPreviewPos;                                // +0x40
    C3DVector EditPreviewViewDirection;                      // +0x4c
    float EditPreviewFOV;                                    // +0x58
    float EditPreviewRoll;                                   // +0x5c
    CCountedPointer<CCardinalSpline> PTimingSpline;          // +0x60
    std::vector<CKeyCamera> KeyCameras;                      // +0x68
    CKeyCamera* SelectedKeyCamera;                           // +0x74 (vector iterator)
    CCountedPointer<CCardinalSpline> PPositionSpline;        // +0x78
    CCountedPointer<CCardinalSpline> PViewDirectionSpline;   // +0x80
    CCountedPointer<CCardinalSpline> PScalarSpline;          // +0x88
    CCountedPointer<CCardinalSpline> PAnimationSpeedSpline;  // +0x90
    std::list<CCharString> MyMessages;                       // +0x98
    CCharString MessageToBeSent;                             // +0x9c
    bool NextCrossInvalid;                                   // +0xa0
    float Tension;                                           // +0xa4
    float PauseFor;                                          // +0xa8
    float TimeToPlay;                                        // +0xac
    float EditPreviewIndex;                                  // +0xb0
    long NodeToStartOn;                                      // +0xb4
    long NodeToEndOn;                                        // +0xb8
    float AnimationSpeed;                                    // +0xbc
#ifdef FABLE_RETAIL_CTCCAMERAPOINTSCRIPTEDSPLINE_VALIDANIMLIST
    // Add-only opt-in (NFB15, row 0x0075D8B0): Ego_r.pdb `set<long,std::less<long>,std::allocator<long> > ValidAnimList` (Ego_r +0xCC;
    // retail +0xC0, the 12-byte layout growth before it) on the shared STLport set (stlport/fable_map.h, included above under this macro),
    // and Ego_r 0x0076CB80 / FableWin 0x025CB000 ?IsCombatSplineValidForAnimAndThing@CTCCameraPointScriptedSpline@@QBE_NJABVCThing@@@Z
    // (public const; the thing by const reference). The retail size after +0xC0 is not proven: no sizeof assert.
    bool IsCombatSplineValidForAnimAndThing(long anim, const CThing& thing) const;   // 0x0075D8B0
#ifdef FABLE_RETAIL_CTCCAMERAPOINTSCRIPTEDSPLINE_ADDANIMINDEX
    // Add-only opt-in (DEF69, row 0x0075DCF0): Ego_r.pdb 0x0076D630 / FableWin.pdb 0x025CAEB0
    // ?AddAnimIndexToAvailableAnimList@CTCCameraPointScriptedSpline@@QAEXJ@Z (public; `ValidAnimList.insert(anim_index)`). Declaration only.
    void AddAnimIndexToAvailableAnimList(long anim_index);                           // 0x0075DCF0
#endif
    std::set<long> ValidAnimList;                            // +0xc0
#endif
};
FABLE_STATIC_ASSERT_AT(64, offsetof(CTCCameraPointScriptedSpline, PTimingSpline) == 0x60);
FABLE_STATIC_ASSERT_AT(65, offsetof(CTCCameraPointScriptedSpline, PPositionSpline) == 0x78);
FABLE_STATIC_ASSERT_AT(66, offsetof(CTCCameraPointScriptedSpline, MessageToBeSent) == 0x9c);
FABLE_STATIC_ASSERT_AT(67, offsetof(CTCCameraPointScriptedSpline, AnimationSpeed) == 0xbc);
FABLE_STATIC_ASSERT_AT(68, sizeof(CTCCameraPointScriptedSpline::CKeyCamera) == 0x38);
#ifdef FABLE_RETAIL_CTCCAMERAPOINTSCRIPTEDSPLINE_VALIDANIMLIST
FABLE_STATIC_ASSERT_AT(103, offsetof(CTCCameraPointScriptedSpline, ValidAnimList) == 0xc0);
#endif
#endif // FABLE_ENGINE_CTCCAMERAPOINTSCRIPTEDSPLINE_H
