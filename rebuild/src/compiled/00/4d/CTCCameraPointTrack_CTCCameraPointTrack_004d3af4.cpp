// CTCCameraPointTrack::CTCCameraPointTrack(CThing&) -- the CTCCameraPointShapeActivationBase base, this class's vtable, then CameraStringLength = 7.0f, CameraCageRadius = 2.0f
// Leaf: ??0CTCCameraPointTrack@@QAE@AAVCThing@@@Z
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) @ 0x004D3AF4, 38 bytes, thiscall, `ret 4`, returns this.
// Identity (proven): stores vtable 0x0123B0E4 (RTTI .?AVCTCCameraPointTrack@@ : CTCCameraPointShapeActivationBase ...); FableWin.pdb ??0CTCCameraPointTrack@@QAE@AAVCThing@@@Z; only caller
//   CTCCameraPointTrack::Alloc 0x004D8264 (landed); the stores are Ego_r.pdb's CTCCameraPointTrack members (retail = Ego_r.pdb).
// Callees: CTCCameraPointShapeActivationBase::CTCCameraPointShapeActivationBase(CThing&) 0x004D3A03.
// Shape (family K091, representative 0x0044C4D5): the argument forwarded to the base, the vtable store, the two member
//   initialisers in declaration order; size TU (the pass-through `push dword ptr [esp+8]`).
#pragma optimize("s", on)
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_VT_CTCCAMERAPOINT
#include "engine/CTCCameraPointGeneralCase.h"   // the base class with every virtual function
class CCharString;
class CTCCameraPointTrack : public CTCCameraPointShapeActivationBase {   // virtual functions: FableWin.pdb class record; members: Ego_r.pdb
public:
    CTCCameraPointTrack(CThing& thing);
    virtual CCharString GetClassTypeName() const;
    virtual ECameraPointType GetCameraPointType() const;
    virtual void OnSerialseLeaf(CPersistContext &);
    virtual bool Validate(CCharString &) const;
protected:
    virtual void UpdateActiveCameraPosition();
    virtual C3DVector GetActiveCameraPosition() const;
public:
    float     CameraStringLength;                  // +0x40
    float     CameraCageRadius;                    // +0x44
    C3DVector DragCamPos;                          // +0x48
};

CTCCameraPointTrack::CTCCameraPointTrack(CThing& arg)
    : CTCCameraPointShapeActivationBase(arg), CameraStringLength(7.0f), CameraCageRadius(2.0f)
{
}