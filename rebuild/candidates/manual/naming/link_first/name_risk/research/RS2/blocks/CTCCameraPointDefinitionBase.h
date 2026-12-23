// CTCCameraPointDefinitionBase: class body of headers/CTCCameraPointGeneralCase.h (complete header there)
class CTCCameraPointDefinitionBase:public CTCBase {
// Functions the rows call on this class, as FableWin.pdb declares them.
public:
    CTCCameraPointDefinitionBase(CThing &);
private:
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual ECameraPointType GetCameraPointType() const = 0;
    virtual bool HasFrameUpdate() const;
    virtual void FrameUpdate();
    virtual bool IsLeafCriteriaMet();
    virtual bool IsHeroTheSubject() const;
    virtual bool IsComponentSerialisable() const;
    virtual void OnSerialise(CPersistContext &, bool);
    virtual void SetLeafDataInWindow(CGuiVarTransferStruct &) const;
    virtual void GetLeafDataFromWindow(const CGuiVarTransferStruct &);
    virtual void OnSerialseLeaf(CPersistContext &);
protected:
    virtual void UpdateActiveCameraPosition();
    virtual C3DVector GetActiveCameraPosition() const;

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
protected:
 bool CutInto,CutOutOf,TestAngleBeforeActivation;
 float FOV;
 bool SelfTerminate,HeroIsSubject;
 unsigned char CoordBase[12]; // Original C3DVector at22, retains native unaligned field storage.
 unsigned char CoordAxis[24]; // Original CRightHandedSet at34.
 bool UsingRelativeCoords,UsingRelativeOrientation;
private:
 bool Activated;
#ifdef FABLE_RETAIL_CTCCAMERAPOINTDEFINITIONBASE_VTABLE
// agentFAM05 (2026-11-11): the virtuals CTCCameraPointDefinitionBase declares, in TLC slot order (vtable 0x01269B04 aligned with the Xbox 360 Test PDB
// order on TLC-named slots, agentFAM03; spellings from the Ego_r / FableWin name sets), for bodies that call them through the vtable
// (FrameUpdate 0x0075C5F0 calls slot 29 `[eax+74h]` and slot 34 `[edx+88h]`). Use it instead of _VSLOTS / _VSLOTS3 (those declare the
// same functions out of slot order). Also the private IsAngleValid (Ego_r.pdb ?IsAngleValid@CTCCameraPointDefinitionBase@@ABE_NXZ,
// 0x0075C530). Declarations only (needs FABLE_RETAIL_CTCBASE; no layout change).
public:
protected:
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
