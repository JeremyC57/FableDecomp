// CTCCameraCollision::CTCCameraCollision(CThing& thing) -- CTCBase(thing), then this class's vtable and a null CameraCollisionDef
// Leaf: ??0CTCCameraCollision@@QAE@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x007E3020, 32 bytes, thiscall, `ret 4`, returns this.
// Identity (proven): stores vtable 0x01270394 (RTTI .?AVCTCCameraCollision@@ : CTCBase); FableWin.pdb ??0CTCCameraCollision@@QAE@AAVCThing@@@Z; only caller CTCCameraCollision::Alloc 0x004D6209 (landed); Ego_r.pdb CameraCollisionDef (CDefPointer<const CCameraCollisionDef>) at +0x0C.
// Callees: CTCBase::CTCBase(CThing&) 0x00686800.
// Shape (family K017, representative 0x00702AA0): the base call, the vtable store, then the one zero store at 0x0C
//   (an init-list zero or an embedded CDefPointer's inline default ctor) -- agent952 H073's TC ctor shape in a speed TU.
//   CTCBase is modelled locally as the landed G056/H073 rows do (engine/CTCBase.h has no constructor).
#define FABLE_RETAIL_CTCBASE
#include "engine/CTCBase.h"
class CCharString; enum ETCInterfaceType;
class CThing;
class CCameraCollisionDef;
class CDefPointeeBase;
template <class T> class CDefPointer {                    // Ego_r.pdb: CDefPointeeBase* Object
public:
    CDefPointeeBase* Object;                             // +0x00
    CDefPointer() : Object(0) { }
};
class CTCCameraCollision : public CTCBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual void OnCreate();
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual CCharString GetClassTypeName() const;

public:
    CTCCameraCollision(CThing& thing);
public:
    CDefPointer<const CCameraCollisionDef> CameraCollisionDef;   // +0x0C
    public: virtual ~CTCCameraCollision();   // its own function in retail
};
CTCCameraCollision::CTCCameraCollision(CThing& thing)
    : CTCBase(thing)
{
}