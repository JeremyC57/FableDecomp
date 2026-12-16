// CTCHighlightItem::OnInitialActivate() -- remembers the start position and, for defs that wait for the camera, holds the start until it is idle
// Leaf: ?OnInitialActivate@CTCHighlightItem@@UAEXXZ
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0077CB60, 116 bytes (+12 int3); default /O2 TU, no frame.
// Catalog label "CTCHighlightItem::vfunc_6" = CTCBase::OnInitialActivate slot.
// Callees: CThingDef::GetSubDef<CHighlightItemDef> @ 0x0077D080 (manifest name is a byte-twin instantiation),
//          CThing::GetPos() @ 0x004C73D0, CTCBase::&PeekComponent() @ 0x00686D60 and its slot 9 (+0x24).
// Shape: the zeroed CDefPointer local is the `push ecx` frame word (zero stored after the push); the position copy
// goes through the member address (`lea edx,[esi+14h]`); a busy camera sets StartRunning and clears LifeTimer.
// Layout: CTCHighlightItem (PDB, matches retail): StartRunning +0x0C, Running +0x0D, LifeTimer +0x10, StartPos +0x14,
// PParticleEmitter +0x20 (CIntelligentPointer<CThing>); CTCBase ParentThing +0x04; retail CThing def object +0x70.
// The def pointer is read once into edi after GetSubDef and released by hand (`dec [edi+4] ; jne ; call [vtbl+4]`).

#include "engine/C3DVector.h"

class CHighlightItemDef { public:
    virtual void v00();
    virtual void Destroy();                          // slot 1 (+0x04): called when the last reference goes
    long          RefCount;                          // +0x04
    unsigned char _pad_0x08[0x24];
    long          EndEffectDef;                      // +0x2C (0 = none)
    unsigned char _pad_0x30[0x10];
    bool          WaitForCameraIdle;                 // +0x40
    unsigned char _pad_0x41[0x3];
    float         StartDelaySeconds;                 // +0x44
};

template <class T> class CDefPointer { public:
    T* Object;
    CDefPointer() : Object(0) {}
};

struct CThingDef {
    bool GetSubDef(CDefPointer<const CHighlightItemDef>* out) const;   // 0x0077D080
};
void* FindDef_CThingDef_GetSubDef_0();   // stand-in callee of the stand-in body below
// Stand-in body (the real one is out of line in retail): it writes the out slot only inline, so VC7.1 knows the def
// pointer's address does not escape the call (the landed 0x00848730 idiom).
#pragma auto_inline(off)
__declspec(noinline) bool CThingDef::GetSubDef(CDefPointer<const CHighlightItemDef>* out) const
{
    void* def = FindDef_CThingDef_GetSubDef_0();
    if (!def)
        return false;
    *(void**)out = def;
    return true;
}
#pragma auto_inline(on)

template <class T> struct CDefPointerMember {
    T* Object;
    T* operator->() const { return Object; }
};

class CThing { public:
    unsigned char _pad_0x00[0x70];
    CDefPointerMember<CThingDef> PDef;               // +0x70 CDefPointer<const CThingDef>
    const C3DVector& GetPos() const;            // 0x004C73D0
    void Kill(bool immediately);                     // 0x004C9B80
    void UpdateGraphicAppearance(long reason);       // 0x004C7590
};

#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"

CThing* __fastcall CreateThing(long defIndex, const C3DVector& position, long flags);   // 0x006E0880

class CMainGameComponent { public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08();
    virtual bool IsEditorActive() const;                     // slot 9 (+0x24) 0x004197B0 FableWin.pdb ?IsEditorActive@CMainGameComponent@@UBE_NXZ (was IsCameraIdle)
};

extern long g_GameFramesPerSecond;                   // 0x01375550

class CTCBase { public:                                 // row-local view of the component base (Ego_r.pdb CTCBase: vptr, ParentThing)
    virtual void v00();                               // +0x00
    CThing*       ParentThing;                       // +0x04 CTCBase
protected:
    const CMainGameComponent& PeekComponent() const;   // 0x00686D60 Ego_r.pdb ?PeekComponent@CTCBase@@IBEABVCMainGameComponent@@XZ
};
struct CTCHighlightItem : public CTCBase {
    bool          ToBeRemoved;                       // +0x08
    bool          IsInGlobalUpdateTCs;               // +0x09
    unsigned char _pad_0x0a[0x2];
    bool          StartRunning;                      // +0x0C
    bool          Running;                           // +0x0D
    long          LifeTimer;                         // +0x10
    C3DVector     StartPos;                          // +0x14
    CBaseIntelligentPointer PParticleEmitter;        // +0x20 CIntelligentPointer<CThing>

    void DoStartRunning();                           // 0x0077CBE0
    void DoMovement();                               // 0x0077C960
    virtual void OnInitialActivate();
    void DoStopRunning();
    void FrameUpdate();
};

void CTCHighlightItem::OnInitialActivate()
{
    CThingDef* thingDef = ParentThing->PDef.operator->();
    CDefPointer<const CHighlightItemDef> pdef;
    thingDef->GetSubDef(&pdef);
    const CHighlightItemDef* def = pdef.Object;
    if (def) {
        StartPos = ParentThing->GetPos();
        if (def->WaitForCameraIdle && !PeekComponent().IsEditorActive()) {
            StartRunning = true;
            LifeTimer = 0;
        }
        if (--((CHighlightItemDef*)def)->RefCount == 0)
            ((CHighlightItemDef*)def)->Destroy();
    }
}