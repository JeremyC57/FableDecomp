#ifndef FABLE_ENGINE_CPSCSPLINEBASE_H
#define FABLE_ENGINE_CPSCSPLINEBASE_H
#if defined(FABLE_RETAIL_CPSCSPLINEBASE_PASS23) && !defined(FABLE_RETAIL_CPSCSPLINEBASE_NO_CONTAINERS)
#ifdef FABLE_RETAIL_NPARTICLEENGINE_CPSCSPLINEBASE_CSPLINERANDOMOFFSETDATA_GETPOINTATINDEX_ONE
class C3DVector;
#endif
#ifdef FABLE_RETAIL_NPARTICLEENGINE_CPSCSPLINEBASE_CSPLINERANDOMOFFSETDATA_GETPOINTATPOS_ONE
class C3DVector;
#endif
#include "engine/CPSCBase.h"
#include "engine/CCardinalSpline.h"
#include "engine/CCountedPointer.h"
// Layout: both original PDBs prove these named fields and nested types.
// Retail uses12-byte arrays, so the outer fields are+12,+16,+36,+44;
// CSplinePosParamData fields are+0,+4,+8,+12, sizeof24.
namespace NParticleEngine {
class CPSCSplineBase:public CPSCBase {
public:
#ifdef FABLE_RETAIL_CPSCSPLINEBASE_SERIAL_PASS29
 class CSplineRandomOffsetData {
 public:
  CSplineRandomOffsetData(const CCardinalSpline&);
  void DatabaseSerialise(CPersistContext&,const CEmitterDatabaseSerialiseInfo&);
  void ReadBinary(CDataInputStream&);   // 0x00B22100
#ifdef FABLE_RETAIL_CPSCSPLINEBASE_WRITEBINARY_ONE
  // Opt-in (rows 0x00B20630, 0x00B20B10, 0x00B21630): name and const of Ego_r.pdb and FableWin.pdb. Declaration only, no layout change.
  void WriteBinary(CDataOutputStream&) const;   // 0x00B20630
#endif
#ifdef FABLE_RETAIL_CPSCSPLINEBASE_INITIALISE_PARTS
  // Opt-in (account C, 2026-12-26; row 0x00B215A0): names of Ego_r.pdb and FableWin.pdb; Initialise (FableWin.pdb 0x02F5CEF0) is inline in Fable.exe,
  // OffsetSplinePositions stands at 0x00B206B0. No layout change.
  void OffsetSplinePositions();
  bool Initialise() { OffsetSplinePositions(); return true; }
#endif
#ifdef FABLE_RETAIL_CPSCSPLINEBASE_NESTED_COPY
  // Opt-in (rows 0x00B22310, 0x00B22530): names of Ego_r.pdb and FableWin.pdb. Declarations here; the same switch gives CSplinePosParamData::Copy
  // below its body: both rows expand it, and Fable.exe also has it out of line at 0x00B217B0 (25 bytes, no row yet). No layout change.
  void Copy(const CSplineRandomOffsetData& other);                    // 0x00B20B60
  void InterpolateTo(const CSplineRandomOffsetData& other,float t);   // 0x00B211B0
#endif
 private:
  const CCardinalSpline& InitialSpline;
  CCardinalSpline ThisSpline, PreviousSpline;
  bool OffsetOnlyAtStartup, ResetEachFrame;
  CArray<C3DVector> SplinePosOffsetLimits, SplinePosOffsetSpeed;
#ifdef FABLE_RETAIL_NPARTICLEENGINE_CPSCSPLINEBASE_CSPLINERANDOMOFFSETDATA_GETPOINTATINDEX_ONE
public:
    void GetPointAtIndex(C3DVector&, long, float);
#endif
#ifdef FABLE_RETAIL_NPARTICLEENGINE_CPSCSPLINEBASE_CSPLINERANDOMOFFSETDATA_GETPOINTATPOS_ONE
public:
    void GetPointAtPos(C3DVector&, float, float);
#endif
#ifdef FABLE_RETAIL_NPARTICLEENGINE_CPSCSPLINEBASE_CSPLINERANDOMOFFSETDATA_UPDATE_ONE
public:
    void Update();
#endif
 };
#else
 class CSplineRandomOffsetData;
#endif
 class CSplinePosParamData {
 public:
#ifdef FABLE_RETAIL_CPSCSPLINEBASE_SERIAL_PASS29
#ifdef FABLE_RETAIL_CPSCSPLINEBASE_POSPARAM_CTOR_DECL
  // Opt-in (rows 0x00B22310, 0x00B22530, 0x00B22670): declaration only; the unit 0x00B22670 defines the constructor as an ordinary member (0x00B21A00). No layout change.
  CSplinePosParamData(const CCardinalSpline&);
#else
  CSplinePosParamData(const CCardinalSpline& spline):Spline(spline) { SplinePosParam.resize(Spline.GetControlPointCount()); }
#endif
  void DatabaseSerialise(CPersistContext&,const CEmitterDatabaseSerialiseInfo&);
  bool IsParamListValid() { return SplinePosParam.size()>0; }
#else
  CSplinePosParamData(const CCardinalSpline&);
#endif
#ifdef FABLE_RETAIL_CPSCSPLINEBASE_NESTED_COPY
  void Copy(const CSplinePosParamData& other) { MaintainSplineShape=other.MaintainSplineShape; SplinePosParam=other.SplinePosParam; }
#endif
#ifdef FABLE_RETAIL_CPSCSPLINEBASE_POSPARAM_READBINARY
  // Opt-in (row 0x00B22B40): name of Ego_r.pdb and FableWin.pdb. Declaration only, no layout change.
  void ReadBinary(CDataInputStream&);   // 0x00B21C90
#endif
#ifdef FABLE_RETAIL_CPSCSPLINEBASE_WRITEBINARY_ONE
  // Opt-in (rows 0x00B20630, 0x00B20B10, 0x00B21630): name and const of Ego_r.pdb and FableWin.pdb. Declaration only, no layout change.
  void WriteBinary(CDataOutputStream&) const;   // 0x00B20B10
#endif
#ifdef FABLE_RETAIL_CPSCSPLINEBASE_UPDATE_PASS26
  // Both original PDBs, donor02f5e230, native00b20ba0.
  void Update(const CParticleUpdateParameters<unsigned long,unsigned long>& params,CCardinalSpline& spline);
#endif
#ifdef FABLE_RETAIL_CPSCSPLINEBASE_INITIALISE_PARTS
  // Opt-in (account C, 2026-12-26; row 0x00B215A0): name of Ego_r.pdb and FableWin.pdb (0x02F5E0E0), inline in Fable.exe. No layout change.
  bool Initialise(const CParticleUpdateParameters<unsigned long,unsigned long>& params,const CParticleSystem* parent_particle_system,CCardinalSpline& spline)
  {
   PParentParticleSystem=parent_particle_system;
   Update(params,spline);
   return true;
  }
#endif
#ifdef FABLE_RETAIL_CPSCSPLINEBASE_POSPARAM_INTERPOLATETO
  // Opt-in (NF393, row 0x00B217D0): Ego_r.pdb / FableWin.pdb (0x02F5E500)
  // ?InterpolateTo@CSplinePosParamData@CPSCSplineBase@NParticleEngine@@QAEXABV123@M@Z, called once, by CPSCSplineBase::InterpolateTo
  // (0x00B22483 inside 0x00B22310). Declaration only, no layout change.
  void InterpolateTo(const CSplinePosParamData& other,float t);
#endif
 private:
#ifdef FABLE_RETAIL_CPSCSPLINEBASE_CLOSEST_PASS29
  bool GetClosestParameterisedControlPoints(const CParticleUpdateParameters<unsigned long,unsigned long>& params, long start_pos_id, long end_pos_id, C3DVector& start_control_point, C3DVector& start_param_point, C3DVector& end_control_point, C3DVector& end_param_point);
#endif
#ifdef FABLE_RETAIL_CPSCSPLINEBASE_CLOSEST_BY_INDEX_OR_POS_ONE
  // Opt-in (rows 0x00B21450 / 0x00B214C0): the two private overloads of Ego_r.pdb and FableWin.pdb that find the first and last index and
  // call the one above. Declarations only.
  bool GetClosestParameterisedControlPoints(const CParticleUpdateParameters<unsigned long,unsigned long>& params, long index, C3DVector& start_control_point, C3DVector& start_param_point, C3DVector& end_control_point, C3DVector& end_param_point);
  bool GetClosestParameterisedControlPoints(const CParticleUpdateParameters<unsigned long,unsigned long>& params, float pos, C3DVector& start_control_point, C3DVector& start_param_point, C3DVector& end_control_point, C3DVector& end_param_point);
#endif
  void TransformPosToMaintainShape(C3DVector&,const C3DVector&,const C3DVector&,const C3DVector&,const C3DVector&);
  const CParticleSystem* PParentParticleSystem;
  const CCardinalSpline& Spline;
  bool MaintainSplineShape;
  CArray<unsigned long> SplinePosParam;
 };
 float SplineAnimSpeed;
 CCardinalSpline Spline;
 CCountedPointer<CSplineRandomOffsetData> SplineRandomOffsetData;
 CCountedPointer<CSplinePosParamData> SplinePosParamData;
#ifdef FABLE_RETAIL_CPSCSPLINEBASE_GETCOMPONENTCOST
 // Opt-in (hand3c, row 0x00B05C60 CPSCSingleSprite::GetComponentCost): Ego_r.pdb / FableWin.pdb 0x02F5EFB0
 // ?GetComponentCost@CPSCSplineBase@NParticleEngine@@UAEXAAVCParticleSystemCost@2@ABVCParticleSystem@2@MM@Z, out of line at
 // 0x00B202C0 (the sprite calls it qualified when UseSplinePoints). Declaration only, no layout change.
 virtual void GetComponentCost(CParticleSystemCost&,const CParticleSystem&,const float,const float);
#endif
#ifdef FABLE_RETAIL_CPSCSPLINEBASE_MEMBERS
 // Opt-in (Account B re-port, 2026-11-20, the CPSCSingleSprite rows): CPSCSplineBase's own member functions, Ego_r.pdb names and
 // signatures (?..@CPSCSplineBase@NParticleEngine@@; the derived sprite calls the base forms qualified, e.g. DatabaseCopy 0x00B22530 from
 // 0x00B05EA0). Declarations only: the virtuals override CPSCBase slots, no layout change.
 CPSCSplineBase();
 virtual ~CPSCSplineBase();
 virtual void StartUpdate(const CParticleUpdateParameters<unsigned long,unsigned long>&);
 virtual void InterpolateTo(const CPSCBase&,const float);
 virtual void ReadBinary(CDataInputStream&);
 virtual void WriteBinary(CDataOutputStream&) const;
 virtual void DatabaseSerialise(CPersistContext&,const CEmitterDatabaseSerialiseInfo&);
 virtual void DatabaseCopy(const CPSCBase&);                                                      // 0x00B22530
 virtual bool Initialise(CIEngine*,CParticleSystem&,const CParticleUpdateParameters<unsigned long,unsigned long>&,CEnginePrimitiveHandle&);
 virtual float GetApproximateSplineLength();
#ifndef FABLE_RETAIL_CPSCSPLINEBASE_GETCOMPONENTCOST
 virtual void GetComponentCost(CParticleSystemCost&,const CParticleSystem&,const float,const float);   // 0x00B202C0
#endif
 void GetPointAtPos(const CParticleUpdateParameters<unsigned long,unsigned long>&,C3DVector&,float,float);
 void GetPointAtIndex(const CParticleUpdateParameters<unsigned long,unsigned long>&,C3DVector&,long,float);
#endif
};
}
FABLE_STATIC_ASSERT_AT(30,sizeof(NParticleEngine::CPSCSplineBase)==52);
FABLE_STATIC_ASSERT_AT(31,sizeof(NParticleEngine::CPSCSplineBase::CSplinePosParamData)==24);
#endif
#ifdef FABLE_RETAIL_CPSCSPLINEBASE_NO_CONTAINERS
// Add-only per-TU opt-in (NF462, 2026-11-26, ruling r460d on r451a / r459d): the class above without STLport. The typed view's
// CCardinalSpline Spline (engine/CCardinalSpline.h -> engine/CArray.h -> stlport/fable_containers.h -> <new>, which adds
// /DEFAULTLIB:"libcp" to the object's .drectve; retail's objects never had it, r450a) keeps its name and offset here as 20 opaque bytes;
// the nested CSplineRandomOffsetData / CSplinePosParamData (whose SplinePosParam is a CArray) are only declared; every other member is
// the typed view's. For TUs that only name the class or derive from it to allocate a subclass (no member construction, destruction or
// spline access). Define it TOGETHER with FABLE_RETAIL_CPSCSPLINEBASE_PASS23; the typed view's opt-ins are not carried.
#ifndef FABLE_RETAIL_CPSCSPLINEBASE_PASS23
#error "FABLE_RETAIL_CPSCSPLINEBASE_NO_CONTAINERS needs FABLE_RETAIL_CPSCSPLINEBASE_PASS23"
#endif
#if defined(FABLE_RETAIL_CPSCSPLINEBASE_MEMBERS) || defined(FABLE_RETAIL_CPSCSPLINEBASE_GETCOMPONENTCOST) || defined(FABLE_RETAIL_CPSCSPLINEBASE_UPDATE_PASS26) || defined(FABLE_RETAIL_CPSCSPLINEBASE_POSPARAM_INTERPOLATETO)
#error "FABLE_RETAIL_CPSCSPLINEBASE_NO_CONTAINERS cannot be combined with the typed view's opt-ins (use the typed view)"
#endif
#include <stddef.h>
#include "engine/CPSCBase.h"
#include "engine/CCountedPointer.h"
namespace NParticleEngine {
class CPSCSplineBase:public CPSCBase {
public:
 class CSplineRandomOffsetData;
 class CSplinePosParamData;
 float SplineAnimSpeed;                                         // +0x0c
 unsigned char Spline[0x14];                                    // +0x10 CCardinalSpline
 CCountedPointer<CSplineRandomOffsetData> SplineRandomOffsetData; // +0x24
 CCountedPointer<CSplinePosParamData> SplinePosParamData;       // +0x2c
};
}
FABLE_STATIC_ASSERT_AT(96,sizeof(NParticleEngine::CPSCSplineBase)==52);
FABLE_STATIC_ASSERT_AT(97,offsetof(NParticleEngine::CPSCSplineBase,SplineRandomOffsetData)==36);
#endif // FABLE_RETAIL_CPSCSPLINEBASE_NO_CONTAINERS
#endif
