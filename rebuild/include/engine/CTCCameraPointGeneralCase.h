#ifndef FABLE_ENGINE_CTCCAMERAPOINTGENERALCASE_H
#define FABLE_ENGINE_CTCCAMERAPOINTGENERALCASE_H
#include "engine/CTCBase.h"
#ifdef FABLE_RETAIL_CTCCAMERAPOINTDEFINITIONBASE_VSLOTS3
// agentFAM05 (2026-11-11): the camera-point type every leaf's GetCameraPointType returns (Ego_r.pdb CIsCameraPointOfType::Type, mangled
// W4ECameraPointType@@; the enumerators are not in the name sets, so the leaves write the retail values as casts).
enum ECameraPointType { };
#endif // FABLE_RETAIL_CTCCAMERAPOINTDEFINITIONBASE_VSLOTS3
#ifdef FABLE_RETAIL_CTCCAMERAPOINTDEFINITIONBASE_VTABLE
// agentFAM05 (2026-11-11): the camera-point type enum (as in the _VSLOTS3 block) for the ordered vtable block below, when that macro is not defined.
#ifndef FABLE_RETAIL_CTCCAMERAPOINTDEFINITIONBASE_VSLOTS3
#ifdef FABLE_RETAIL_CTCCAMERAPOINTDEFINITIONBASE_POINTTYPES
// Opt-in (b1208 run 14, row 0x0069A2A0): the enumerators of ECameraPointType from FableWin.pdb's LF_ENUM `ECameraPointType`
// (W4ECameraPointType@@, int; field list 0x2C17A), values matching the leaves' GetCameraPointType returns (CTCCameraPointFixedDolly
// 0x004D3ADD = 1) and the retail compares in 0x0069A2A0 (0, 1, 3, 5, 4).
enum ECameraPointType {
 CAMERA_POINT_TYPE_FIXED_POINT = 0,
 CAMERA_POINT_TYPE_FIXED_DOLLY = 1,
 CAMERA_POINT_TYPE_BUILDING = 2,
 CAMERA_POINT_TYPE_TRACK = 3,
 CAMERA_POINT_TYPE_GENERAL_CASE = 4,
 CAMERA_POINT_TYPE_DEAD = 5,
 CAMERA_POINT_TYPE_SCRIPTED = 6,
 CAMERA_POINT_TYPE_SCRIPTED_SPLINE = 7
};
#else
enum ECameraPointType { };
#endif
#endif
#endif // FABLE_RETAIL_CTCCAMERAPOINTDEFINITIONBASE_VTABLE
#ifdef FABLE_RETAIL_VT_CTCCAMERAPOINT
#include "engine/C3DVector.h"
enum ECameraPointType;
class CPersistContext; class CGuiVarTransferStruct;
#endif
class CTCCameraPointDefinitionBase:public CTCBase {
#ifdef FABLE_RETAIL_VT_CTCCAMERAPOINT
// Off by default. Every virtual function of the class, slots 28 to 35 in their order (FableWin.pdb class record, table 0x01269B04), and its constructor. Declarations
// only. Not together with _VSLOTS, _VSLOTS3 or _VTABLE.
public:
 CTCCameraPointDefinitionBase(CThing&);                               // 0x0075C180
 virtual ETCInterfaceType GetInterfaceType()const;
 virtual ECameraPointType GetCameraPointType()const=0;                 // 28
 virtual bool HasFrameUpdate()const;
 virtual void FrameUpdate();
 virtual bool IsLeafCriteriaMet();                                    // 29
 virtual bool IsHeroTheSubject()const;                                // 30
 virtual bool IsComponentSerialisable()const;
 virtual void OnSerialise(CPersistContext&,bool);
 virtual void SetLeafDataInWindow(CGuiVarTransferStruct&)const;       // 31
 virtual void GetLeafDataFromWindow(const CGuiVarTransferStruct&);    // 32
 virtual void OnSerialseLeaf(CPersistContext&);                       // 33
protected:
 virtual void UpdateActiveCameraPosition();                           // 34
 virtual C3DVector GetActiveCameraPosition()const;                    // 35
#endif
#ifdef FABLE_RETAIL_SCRIPT_MODULE_SPLINE_UPDATE
public:
 static ETCInterfaceType __fastcall StatGetInterfaceType() { return TCI_CAMERA_POINT; }
#endif
public:
#ifdef FABLE_RETAIL_CTCCAMERAPOINTDEFINITIONBASE_CUT_ACCESSORS
 // Opt-in (MC1, row 0x0084FEA0 NCameraModes::CCameraPointModeBase::OnInit): FableWin.pdb / Ego_r.pdb public const accessors
 // ?IsCutInto@ / ?IsCutOutOf@ @CTCCameraPointDefinitionBase@@QBE_NXZ and ?GetFOV@CTCCameraPointDefinitionBase@@QBEMXZ, inline in
 // retail (the row reads CutInto +0x0c, CutOutOf +0x0d and FOV +0x10 of the component in place); the interface type 63 for PeekTC.
 // Default path unchanged.
#ifndef FABLE_RETAIL_SCRIPT_MODULE_SPLINE_UPDATE
 static ETCInterfaceType __fastcall StatGetInterfaceType() { return TCI_CAMERA_POINT; }
#endif
 bool IsCutInto()const { return CutInto; }
 bool IsCutOutOf()const { return CutOutOf; }
 float GetFOV()const { return FOV; }
#else
 float GetFOV()const;
#endif
#ifdef FABLE_RETAIL_SCRIPT_MODULE_SPLINE_UPDATE
 bool IsSelfTerminate() const { return SelfTerminate; }
#endif
#ifdef FABLE_RETAIL_CTCCAMERAPOINTDEFINITIONBASE_STATREGISTERCLASS_ONE
 // Opt-in (row 0x0075C0E0): FableWin.pdb and Ego_r.pdb ?StatRegisterClass@CTCCameraPointDefinitionBase@@SIXXZ. Declaration only.
 static void __fastcall StatRegisterClass();
#endif
protected:
 bool CutInto,CutOutOf,TestAngleBeforeActivation;
 float FOV;
 bool SelfTerminate,HeroIsSubject;
 unsigned char CoordBase[12]; // Original C3DVector at22, retains native unaligned field storage.
 unsigned char CoordAxis[24]; // Original CRightHandedSet at34.
 bool UsingRelativeCoords,UsingRelativeOrientation;
private:
 bool Activated;
#ifdef FABLE_RETAIL_CTCCAMERAPOINTDEFINITIONBASE_VSLOTS
 // agentFAM03 fix14 (2026-11-11): retail virtuals of CTCCameraPointDefinitionBase, declaration only (needs the polymorphic
 // FABLE_RETAIL_CTCBASE; no layout change). Slots from the TLC vtable aligned with the Xbox 360 Test PDB order
 // on TLC-named slots; spellings from the Ego_r / FableWin name sets.
public:
 virtual bool HasFrameUpdate()const;                                  //  8 0x004D3A1F
 virtual bool IsComponentSerialisable()const;                         // 23 0x004D3A26
 virtual bool IsHeroTheSubject()const;                                // 30 0x004D3A22
 virtual void SetLeafDataInWindow(class CGuiVarTransferStruct&)const; // 31 0x004D3A29
 virtual void GetLeafDataFromWindow(const class CGuiVarTransferStruct&);   // 32 0x004D3A2C
 virtual void OnSerialseLeaf(CPersistContext&);                       // 33 0x004D3A2F
protected:
 virtual void UpdateActiveCameraPosition();                           // 34 0x004D3A32
private:
#endif
#ifdef FABLE_RETAIL_CTCCAMERAPOINTDEFINITIONBASE_VSLOTS3
// agentFAM05 (2026-11-11): retail virtuals of CTCCameraPointDefinitionBase that FAM03's block lacks, declaration only (needs the polymorphic
// FABLE_RETAIL_CTCBASE; no layout change). Slots from the TLC vtable 0x01269B04 (agentFAM03 proof, re-verified by agentFAM05):
// slot 21 0x004D3A1B is shared by every camera-point vtable, slot 28 is _purecall here and holds each leaf's GetCameraPointType.
public:
 virtual ETCInterfaceType GetInterfaceType()const;                     // 21 0x004D3A1B
 virtual void FrameUpdate();                                           //  9 0x0075C5F0
 virtual ECameraPointType GetCameraPointType()const=0;                 // 28 _purecall
private:
#endif // FABLE_RETAIL_CTCCAMERAPOINTDEFINITIONBASE_VSLOTS3
#ifdef FABLE_RETAIL_CTCCAMERAPOINTDEFINITIONBASE_VTABLE
// agentFAM05 (2026-11-11): the virtuals CTCCameraPointDefinitionBase declares, in TLC slot order (vtable 0x01269B04 aligned with the Xbox 360 Test PDB
// order on TLC-named slots, agentFAM03; spellings from the Ego_r / FableWin name sets), for bodies that call them through the vtable
// (FrameUpdate 0x0075C5F0 calls slot 29 `[eax+74h]` and slot 34 `[edx+88h]`). Use it instead of _VSLOTS / _VSLOTS3 (those declare the
// same functions out of slot order). Also the private IsAngleValid (Ego_r.pdb ?IsAngleValid@CTCCameraPointDefinitionBase@@ABE_NXZ,
// 0x0075C530). Declarations only (needs FABLE_RETAIL_CTCBASE; no layout change).
public:
 virtual bool HasFrameUpdate()const;                                  //  8 0x004D3A1F
 virtual void FrameUpdate();                                          //  9 0x0075C5F0
 virtual ETCInterfaceType GetInterfaceType()const;                     // 21 0x004D3A1B
 virtual bool IsComponentSerialisable()const;                         // 23 0x004D3A26
 virtual ECameraPointType GetCameraPointType()const=0;                 // 28 _purecall
 virtual bool IsLeafCriteriaMet();                                    // 29
 virtual bool IsHeroTheSubject()const;                                // 30 0x004D3A22
 virtual void SetLeafDataInWindow(class CGuiVarTransferStruct&)const; // 31 0x004D3A29
 virtual void GetLeafDataFromWindow(const class CGuiVarTransferStruct&);   // 32 0x004D3A2C
 virtual void OnSerialseLeaf(CPersistContext&);                       // 33 0x004D3A2F
protected:
 virtual void UpdateActiveCameraPosition();                           // 34 0x004D3A32
private:
 bool IsAngleValid()const;                                            // 0x0075C530
#ifdef FABLE_RETAIL_CTCCAMERAPOINTDEFINITIONBASE_POINTTYPES
// Opt-in (b1208 run 14, row 0x0069A2A0): FableWin.pdb's public const type tests ?IsFixedPoint / ?IsFixedDolly / ?IsTrack / ?IsDead /
// ?IsGeneralCase @CTCCameraPointDefinitionBase@@QBE_NXZ (0x02201890 / 0x02201030 / 0x02200820 / 0x021FEA20 / 0x021FF500: the slot-28
// GetCameraPointType virtual compared with one enumerator); no out-of-line copy in Ego_r.pdb or Fable.exe (expanded at 0x0069A3FA ..).
public:
 bool IsFixedPoint()const { return GetCameraPointType()==CAMERA_POINT_TYPE_FIXED_POINT; }
 bool IsFixedDolly()const { return GetCameraPointType()==CAMERA_POINT_TYPE_FIXED_DOLLY; }
 bool IsTrack()const { return GetCameraPointType()==CAMERA_POINT_TYPE_TRACK; }
 bool IsDead()const { return GetCameraPointType()==CAMERA_POINT_TYPE_DEAD; }
 bool IsGeneralCase()const { return GetCameraPointType()==CAMERA_POINT_TYPE_GENERAL_CASE; }
private:
#endif // FABLE_RETAIL_CTCCAMERAPOINTDEFINITIONBASE_POINTTYPES
#endif // FABLE_RETAIL_CTCCAMERAPOINTDEFINITIONBASE_VTABLE
#ifdef FABLE_RETAIL_CTCCAMERAPOINTDEFINITIONBASE_TRANSFORM
// agentC37 (row 0x0075D580): Ego_r 0x0076AE70 / FableWin 0x024F44E0 ?TransformPosition@CTCCameraPointDefinitionBase@@IBE?AVC3DVector@@ABV2@PBV2@PBVCRightHandedSet@@@Z
// (retail 0x0075C420) and Ego_r 0x0076ACC0 / FableWin 0x024F4300 ?TransformVector@CTCCameraPointDefinitionBase@@IBE?AVC3DVector@@ABV2@PBVCRightHandedSet@@@Z
// (retail 0x0075C280); both protected. Declarations only.
protected:
 class C3DVector TransformPosition(const class C3DVector&,const class C3DVector*,const class CRightHandedSet*)const;   // 0x0075C420
 class C3DVector TransformVector(const class C3DVector&,const class CRightHandedSet*)const;                            // 0x0075C280
#endif // FABLE_RETAIL_CTCCAMERAPOINTDEFINITIONBASE_TRANSFORM
#ifdef FABLE_RETAIL_CTCCAMERAPOINTDEFINITIONBASE_ISCOMBATSPLINE
// Add-only opt-in (NFB15, row 0x0075C4F0): Ego_r 0x0076AF40 / FableWin 0x024F4870 ?IsCombatSpline@CTCCameraPointDefinitionBase@@QBE_NXZ
// (public const: the slot-28 GetCameraPointType compared with the scripted-spline type, then the parent thing's def name). Declaration only.
public:
 bool IsCombatSpline()const;                                          // 0x0075C4F0
#endif // FABLE_RETAIL_CTCCAMERAPOINTDEFINITIONBASE_ISCOMBATSPLINE
#ifdef FABLE_RETAIL_CTCCAMERAPOINTDEFINITIONBASE_GETPOINTTYPE
// Opt-in (row 0x0085A680; needs the ordered _VTABLE block and _POINTTYPES): FableWin.pdb ??$GetPointType@V<leaf>@@@CTCCameraPointDefinitionBase@@QBE_NPAPBV<leaf>@@@Z,
// the checked cast to a leaf: the slot-28 GetCameraPointType against the leaf's StatGetCameraPointType.
public:
 template<class T> bool GetPointType(const T** point)const {
  if(GetCameraPointType()==T::StatGetCameraPointType()) { *point=static_cast<const T*>(this); return true; }
  return false;
 }
#endif // FABLE_RETAIL_CTCCAMERAPOINTDEFINITIONBASE_GETPOINTTYPE
};
#ifdef FABLE_RETAIL_VT_CTCCAMERAPOINT
class CTCCameraPointShapeActivationBase:public CTCCameraPointDefinitionBase {      // table 0x0123AEDC
public:
 CTCCameraPointShapeActivationBase(CThing&);                          // 0x004D3A03
protected:
 virtual ~CTCCameraPointShapeActivationBase() { }                      // in place in the deleting destructors of the class and of its five derived classes
public:
 virtual bool IsLeafCriteriaMet();                                    // 0x0075D8F0
};
#else
class CTCCameraPointShapeActivationBase:public CTCCameraPointDefinitionBase{};
#endif
class CTCCameraPointGeneralCase:public CTCCameraPointShapeActivationBase {
public:
 static ETCInterfaceType FABLE_FASTCALL StatGetInterfaceType(){return (ETCInterfaceType)63;}
#ifdef FABLE_RETAIL_VT_CTCCAMERAPOINT
 CTCCameraPointGeneralCase(CThing&);                                  // 0x004D3B41
 virtual CCharString GetClassTypeName()const;
 virtual ECameraPointType GetCameraPointType()const;
 virtual void OnSerialseLeaf(CPersistContext&);
#endif
 float GetStringLength()const;
 float GetCageRadius()const;
 float GetHeightOffset()const;
 bool IsAutoGoBehind()const;
 float GetAutoGoBehindTime()const;
#ifdef FABLE_RETAIL_CTCCAMERAPOINTDEFINITIONBASE_VSLOTS3
// agentFAM05 (2026-11-11): the leaf override of slot 28 (TLC vtable of CTCCameraPointGeneralCase; agentFAM03 proof, re-verified by agentFAM05). Declaration only.
 virtual ECameraPointType GetCameraPointType()const;                   // 28 0x004D3B88
#endif // FABLE_RETAIL_CTCCAMERAPOINTDEFINITIONBASE_VSLOTS3
private:
 float CameraStringLength,CameraCageRadius,CameraHeightOffset;
 bool AllowRightStickZoom,AllowRightStickRotation,AllowZTarget,AutoGoBehind;
 float AutoGoBehindTime;
};
FABLE_STATIC_ASSERT_AT(93, sizeof(CTCCameraPointDefinitionBase)==64);
FABLE_STATIC_ASSERT_AT(94, sizeof(CTCCameraPointGeneralCase)==84);
#ifdef FABLE_RETAIL_CTCCAMERAPOINTGENERALCASE_GETTERS_INLINE
// Opt-in (b1208 run 18, coordinator R-NFB12-2; rows 0x0069A2A0 / 0x0069E2E0): inline bodies of the getters declared above, in place of
// the rows' strong definitions. FableWin.pdb marks ?GetFOV@CTCCameraPointDefinitionBase@@QBEMXZ (0x022001F0) and
// ?GetStringLength / ?GetCageRadius / ?GetHeightOffset / ?GetAutoGoBehindTime @CTCCameraPointGeneralCase@@QBEMXZ and
// ?IsAutoGoBehind@CTCCameraPointGeneralCase@@QBE_NXZ (0x02200220 .. 0x022002A0) `marked inline` (S_FRAMEPROC) and emits them only in
// game_camera_manager.obj, the TU that calls them; Ego_r.pdb names none of them (retail expands them, e.g. in 0x0069E2E0).
// Unary+ preserves each original float return while folding its scalar result into the constructor argument (the landed rows' text;
// plain `return X;` bodies give 0x0069A2A0 a 0x10-byte larger frame, DIFFER 1484v1452).
inline float CTCCameraPointDefinitionBase::GetFOV()const{return FOV/360.0f;}
inline float CTCCameraPointGeneralCase::GetStringLength()const{return +(CameraStringLength);}
inline float CTCCameraPointGeneralCase::GetCageRadius()const{return +(CameraCageRadius);}
inline float CTCCameraPointGeneralCase::GetHeightOffset()const{return +(CameraHeightOffset);}
inline bool CTCCameraPointGeneralCase::IsAutoGoBehind()const{return AutoGoBehind;}
inline float CTCCameraPointGeneralCase::GetAutoGoBehindTime()const{return +(AutoGoBehindTime);}
#endif // FABLE_RETAIL_CTCCAMERAPOINTGENERALCASE_GETTERS_INLINE
#endif
