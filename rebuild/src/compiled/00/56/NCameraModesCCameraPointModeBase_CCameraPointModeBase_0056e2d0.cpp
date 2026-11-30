// NCameraModes::CCameraPointModeBase::~CCameraPointModeBase() -- stores the class vtable, destroys the camera-point
// pointer at +0xa4, then chains to the NCameraModes::CBase destructor (tail jump)
// Leaf: ??1CCameraPointModeBase@NCameraModes@@MAE@XZ
// Item 0 (NF534, 2026-11-30; RHP5-9 / RHP18-1; the F529-2 pattern): retail compiled the deleting destructor 0x0056E2F0 (49 bytes,
//   directly after this body) in this destructor's translation unit, the user destructor inlined into it. This TU emits the vftable
//   0x0124DDDC, so it emits that ??_GCCameraPointModeBase@NCameraModes@@MAEPAXI@Z too: under the former `#pragma optimize("s",on)` the
//   copy was 28 bytes (a call to this destructor, NEQ at 0x0056E2F0); at the lane's /O2 it is the inlined 49-byte body, pk EQ at
//   0x0056E2F0. This leaf is raw-equal either way (28 bytes + padding, vland RELOCATION_MATCH), so the pragma is dropped.
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Retail: Fable.exe @ 0x0056E2D0, 32 bytes: push esi ; mov esi,ecx ; lea ecx,[esi+0A4h] ; mov [esi],0x0124DDDC ;
//   call 0x00A01C10 ; mov ecx,esi ; pop esi ; jmp 0x0056E0E0.
// Identity: vtable 0x0124DDDC has RTTI .?AVCCameraPointModeBase@NCameraModes@@ (base .?AVCBase@NCameraModes@@), and
// Ego_r/FableWin name the destructor ??1CCameraPointModeBase@NCameraModes@@MAE@XZ (protected virtual). Family pass 3 had
// modelled it as CInputProcessManager (whose vtable is 0x0129CA38). Base destructor ??1CBase@NCameraModes@@UAE@XZ
// (PDB + catalog 0x0056E0E0). The member is Ego_r's PCameraPoint (CIntelligentPointer<const CThing>, Ego_r +200,
// retail +0xa4); its destructor is the base ~CBaseIntelligentPointer (0x00A01C10), modelled as that base type.
class CBaseObject;
class CBaseObjectPointer;
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"

namespace NCameraModes {

class CBase {
public:
    virtual ~CBase();                                    // 0x0056E0E0
private:
    unsigned char _pad_0x04[0xa0];
};

class CCameraPointModeBase : public CBase {
protected:
    virtual ~CCameraPointModeBase();
    CBaseIntelligentPointer PCameraPoint;                // +0xa4
};

CCameraPointModeBase::~CCameraPointModeBase()
{
}

}
