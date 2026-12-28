#ifndef FABLE_ENGINE_CPARTICLE_H
#define FABLE_ENGINE_CPARTICLE_H
#include "engine/CBaseClassNonCopyable.h"
#include "engine/CQuaternion.h"
#include "engine/CRandomAcceleration.h"
#include "engine/CArray.h"
#include "engine/CEnginePrimitiveHandle.h"
#include "boost/scoped_ptr.h"
#include <string.h>
#if defined(FABLE_RETAIL_CPARTICLE_SPRITE) || defined(FABLE_RETAIL_CPARTICLE_UPDATE_ADD)
#include "engine/GFFastFloatToLong.h"
#include "engine/GFFloatToLongCeil.h"
#endif
// Layout: both original PDB type records and donor Update02F3F4C0;
// native B0DC20 member accesses use the original retail container sizes.
#ifdef FABLE_RETAIL_CPARTICLE_SPRITE
// Donor02F2A9CA/02F2AA08 use the original one-argument STLport overloads.
// Their standard bodies delegate to resize(n,T()); the handle overload stays called.
namespace std {
template<> inline void vector<long,allocator<long> >::resize(size_type n){resize(n,long());}
template<> inline void vector<CArray<long>,allocator<CArray<long> > >::resize(size_type n){resize(n,CArray<long>());}
}
#endif
namespace NParticleEngine {
class CParticle:public CBaseClassNonCopyable {
public:
 virtual void Delete();
 virtual ~CParticle();
#ifdef FABLE_RETAIL_CPARTICLE_CTOR   // opt-in (account C, 2026-12-27, row 0x00AF7A90): declarations only; the names stand in Ego_r.pdb and FableWin.pdb, which mark the constructor as written
 CParticle();                                      // 0x00AF7A90
 static void* FABLE_FASTCALL operator new(unsigned int);   // 0x00AF86C0, from the particle pool
 static void FABLE_FASTCALL operator delete(void*);        // 0x00AF8650, back to the pool; called by the deleting destructor 0x00AF7B40
#endif
#ifdef FABLE_RETAIL_CPARTICLE_UPDATE_ADD
 // Original both-PDB members and donor02F42CD0..02F42E86.
 void SetClosestAttractorDistance(float distance){ClosestAttractorDistance=distance;}
 void SetMaxLife(short life){MaxLife=life?life:1;}
 void SetLifetimer(short lifetimer){Lifetimer=lifetimer;}
 void SetCreationTime(float t){float f=t*255.0f;long i;long* i_ptr=&i;GF_FAST_FLOAT_TO_LONG(i_ptr,f);CreationTime=(unsigned char)i;}
 void SetAngle(float angle){Angle=angle;}
 void SetAngleChange(float change){float f=change*63.5f;long i;long* i_ptr=&i;GF_FAST_FLOAT_TO_LONG(i_ptr,f);AngleChange=(signed char)i;}
 void SetFlickerIndex(unsigned char index){FlickerIndex=index;}
 void SetFlickerTimeOffset(unsigned char offset){FlickerTimeOffset=offset;}
 void Activate(){Active=true;for(unsigned long c1=1;c1<4;++c1)PositionBuffer[c1]=PositionBuffer[0];}
#endif
 bool IsActive()const{return Active;}
    const C3DVector& GetPosition() const { return PositionBuffer[0]; }
    void SetPosition(const C3DVector& position) { memmove(&PositionBuffer[1], &PositionBuffer[0], sizeof(C3DVector) * 3); PositionBuffer[0] = position; }
    const C3DVector& GetVelocity() const { return Velocity; }
    void SetVelocity(const C3DVector& velocity) { Velocity = velocity; }
    const C3DVector& GetAcceleration() const { return Acceleration; }
    void ClearAcceleration() {
#ifdef FABLE_RETAIL_C3DVECTOR_CLEAR
        Acceleration.Clear();
#else
        Acceleration.X = Acceleration.Y = Acceleration.Z = 0.0f;
#endif
    }
    // Original donor02F41070 returns Orientation at+4.
    const CQuaternion& GetOrientation()const{return Orientation;}
    void SetOrientation(const CQuaternion& orientation) { Orientation = orientation; }
    void SetOrientationChange(const CQuaternion& change) { OrientationChange = change; }
    void UpdateOrientation() { Orientation *= OrientationChange; }
    // Original getter, donor02F41100 and nativeAFD822 quantization.
    float GetAngleChange() const { return (AngleChange * (2.0f / 127.0f)); }
#ifdef FABLE_RETAIL_CPARTICLE_SPRITE
    void UpdateAngle() { Angle += AngleChange * (1.0f / 63.5f); }
#else
    void UpdateAngle() { Angle += GetAngleChange(); }
#endif
    void IncrementLifetimer() { ++Lifetimer; }
    short GetLifetimer() const { return Lifetimer; }
#ifdef FABLE_RETAIL_CPARTICLE_SPRITE
    float GetCreationTime() const { return CreationTime * (1.0f / 255.0f); }
#else
    float GetCreationTime() const { return CreationTime / 255.0f; }
#endif
    bool HaveRandomAccelerationData() const { return RandomAcceleration.get() != 0; }
    void CreateRandomAccelerationData(unsigned long& seed) {RandomAcceleration.reset(new CRandomAcceleration(seed));}
    unsigned char GetRandomAccelerationTimeOffsetX() const { return RandomAcceleration->TimeOffsetX; }
    unsigned char GetRandomAccelerationTimeOffsetY() const { return RandomAcceleration->TimeOffsetY; }
    unsigned char GetRandomAccelerationTimeOffsetZ() const { return RandomAcceleration->TimeOffsetZ; }
    unsigned char GetRandomAccelerationIndexX() const { return RandomAcceleration->IndexX; }
    unsigned char GetRandomAccelerationIndexY() const { return RandomAcceleration->IndexY; }
    unsigned char GetRandomAccelerationIndexZ() const { return RandomAcceleration->IndexZ; }
    C3DVector GetOldRandomOffset() const { return RandomAcceleration->OldOffset; }
    void SetOldRandomOffset(const C3DVector& offset) { RandomAcceleration->OldOffset = offset; }

#ifdef FABLE_RETAIL_CPARTICLE_SPRITE
    float GetAngle() const { return Angle; }
    // NativeAFD822..828: retain quantization product before caller interpolation.
    long GetMaxLife() const { return MaxLife; }
    unsigned char GetFlickerIndex() const { return FlickerIndex; }
    unsigned char GetFlickerTimeOffset() const { return FlickerTimeOffset; }
    float GetInterpolatedLifetimer(float fraction) const { return Lifetimer - GetCreationTime() + fraction; }
#ifdef FABLE_RETAIL_CPARTICLE_LIFETIMERINSECONDS_DECL
    // Opt-in (wfE8, row 0x00B03CA0): FableWin.pdb ?GetInterpolatedLifetimerInSeconds@CParticle@NParticleEngine@@QBEMM@Z, out of line in
    // retail at 0x00AF85E0 (calls GetOneOverTickRate 0x00AEAA00); the row calls it at 0x00B0456B. Declaration only.
    float GetInterpolatedLifetimerInSeconds(float fraction) const;
#endif
    
#ifdef FABLE_RETAIL_CPARTICLE_BOUNDING_ACTIVE_PASS24
    // Inline-budget: native 00AFB170 expands the original member in CPSCRenderSprite::AddToBoundingSphere.
    FABLE_FORCEINLINE
#endif
    bool IsActive(float time) const
    {
#ifdef FABLE_RETAIL_CPARTICLE_BOUNDING_ACTIVE_OWNER_PASS32
        return IsActive() && (Lifetimer > 0 ||
            GFFastFloatToLong(time * 255.0f) * (1.0f / 255.0f) >= GetCreationTime());
#else
        if (Lifetimer > 0) return true;
        long creation = GFFastFloatToLong(time * 255.0f);
        return creation * (1.0f / 255.0f) >= GetCreationTime();
#endif
    }
    // Original donor02F27C00/02F27C40 call the genuine vector interpolation member.
#ifdef FABLE_RETAIL_CPARTICLE_BOUNDING_POS_PASS32
    FABLE_FORCEINLINE
#endif
    C3DVector GetInterpolatedPos(float interp)const{return PositionBuffer[1].Interpolate(PositionBuffer[0],interp);}
#ifdef FABLE_RETAIL_CPARTICLE_INTERPOLATEDORIENTATION
    // Opt-in (wfD6, row 0x00B01900): FableWin ?GetInterpolatedOrientation@CParticle@NParticleEngine@@QBE?AVCQuaternion@@M@Z, the landed
    // out-of-line copy 0x00B05620's text (expanded in 0x00B01900). Needs FABLE_RETAIL_CQUATERNION_SLERPFROMIDENTITY and its body.
    FABLE_FORCEINLINE CQuaternion GetInterpolatedOrientation(float t) const { CQuaternion change; change.SetSlerpFromIdentity(OrientationChange, t); CQuaternion result = Orientation * change; return result; }
#endif
    
#ifdef FABLE_RETAIL_CPARTICLE_BOUNDING_RECORDED_PASS24
    // Inline-budget: native 00AFB2EA and 00AFB467 expands the original member in CPSCRenderSprite::AddToBoundingSphere.
    FABLE_FORCEINLINE
#endif
    C3DVector GetRecordedPos(float delay,float interp)const{
        float t=delay+1.0f-interp;
        long index=GFFloatToLongCeil(t);
        if(index<1)index=1;else if(index>3)index=3;
        return PositionBuffer[index].Interpolate(PositionBuffer[index-1],(float)index-t);
    }
#ifdef FABLE_RETAIL_CPARTICLE_PRIMITIVEINFO_FORCEINLINE
    // Opt-in (row 0x00B03CA0): Inline-budget: retail expands GetPrimID and SetPrimitiveInfo in the PreparePrimitives rows (0x00B04E90..0x00B04F90,
    // 0x00B054B0..0x00B055A0); the default budget calls them. With the budget raised by /d2inlT1537 instead, the vector instances of the object
    // (0x00440F00, 0x00AFE6F0, 0x00AFE7C0, 0x00AFE910) are expanded too far.
    FABLE_FORCEINLINE
#endif
    bool GetPrimID(long list, long index, long& id) const
    {
        if (PrimIDList.size() > (unsigned long)list && PrimIDList[list].size() > (unsigned long)index) {
            id = PrimIDList[list][index];
            return id >= 0;
        }
        return false;
    }
#ifdef FABLE_RETAIL_CPARTICLE_PRIMITIVEINFO_FORCEINLINE
    FABLE_FORCEINLINE
#endif
    void SetPrimitiveInfo(long list, long index, const CEnginePrimitiveHandle& parent, long id)
    {
        if (PrimIDList.size() <= (unsigned long)list)
            PrimIDList.resize(list + 1);
        if (PrimIDList[list].size() <= (unsigned long)index)
            PrimIDList[list].resize(index + 1);
        PrimIDList[list][index] = id;
        if (ParentHandleList.size() <= (unsigned long)list)
            ParentHandleList.resize(list + 1);
        ParentHandleList[list] = parent;
    }
#endif
#ifdef FABLE_RETAIL_CPARTICLE_PASS22_CLEARALL
    // Retail opt-in (Codex pass 22): FableWin ClearAll and the native two-container clear.
    // This row defines the original public method out of line; earlier opt-ins are unchanged.
    void ClearAll();
#endif
#ifdef FABLE_RETAIL_CPARTICLE_CLEARPARTICLE
    // Opt-in (row 0x00AF5090 CParticleSystem::ClearParticle): FableWin.pdb accessors, inline in retail (debug COMDATs 0x02F18DA0..
    // 0x02F18ED0, same instruction counts as the CDecal twins of FABLE_RETAIL_CDECAL_CLEAR): ?GetParentHandle@CParticle@NParticleEngine@@
    // QBE_NJAAVCEnginePrimitiveHandle@@@Z, ?GetPrimID@...@QBE_NJJAAJ@Z (FABLE_RETAIL_CPARTICLE_SPRITE has the same body),
    // ?ClearParentHandle@...@QAEXJ@Z (FABLE_FORCEINLINE: VC7.1's inline budget otherwise calls it), ?ClearAll@...@QAEXXZ.
#ifdef FABLE_RETAIL_CPARTICLE_PARENT_INLINE_PASS33
    // Inline-budget: ClearParticle expands both the first read and the loop read.
    FABLE_FORCEINLINE
#endif
    bool GetParentHandle(long group, CEnginePrimitiveHandle& handle) const {
        if (ParentHandleList.size() > group) { handle = ParentHandleList[group]; return !handle.IsNull(); }
        return false;
    }
#ifndef FABLE_RETAIL_CPARTICLE_SPRITE
    bool GetPrimID(long list, long index, long& id) const
    {
        if (PrimIDList.size() > (unsigned long)list && PrimIDList[list].size() > (unsigned long)index) {
            id = PrimIDList[list][index];
            return id >= 0;
        }
        return false;
    }
#endif
#ifdef FABLE_RETAIL_CPARTICLE_CLEARPARENTHANDLE_ERASE
    // Nested opt-in (kit NE3_BODY_1, row 0x00AF70D0, the out-of-line copy): clear() written as the erase it is, so that the row emits no speed-form copy
    // of vector<long>::clear, whose retail home 0x00485D1A is the size form. Same bytes as the body below.
    FABLE_FORCEINLINE void ClearParentHandle(long group) {
        if (ParentHandleList.size() > group) { ParentHandleList[group].Clear(); CArray<long>& ids = PrimIDList[group]; ids.erase(ids.begin(), ids.end()); }
    }
#else
    FABLE_FORCEINLINE void ClearParentHandle(long group) {
        if (ParentHandleList.size() > group) { ParentHandleList[group].Clear(); PrimIDList[group].clear(); }
    }
#endif
    void ClearAll() { ParentHandleList.clear(); PrimIDList.clear(); }
#endif
private:
 CQuaternion Orientation,OrientationChange;
 float Angle;signed char AngleChange;
 C3DVector PositionBuffer[4],Velocity,Acceleration;
 short Lifetimer;unsigned char CreationTime;short MaxLife;
 unsigned char FlickerIndex,FlickerTimeOffset;bool Active;float ClosestAttractorDistance;
 boost::scoped_ptr<CRandomAcceleration> RandomAcceleration;
 CArray<CArray<long> > PrimIDList;
 CArray<CEnginePrimitiveHandle> ParentHandleList;
};
}
FABLE_STATIC_ASSERT_AT(148, sizeof(NParticleEngine::CParticle)==0x9c);
#endif
