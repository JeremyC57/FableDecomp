// CTCHighlightItem::FrameUpdate() -- while waiting, starts running once the def's delay has elapsed; while running, moves; counts frames either way
// Leaf: FrameUpdate
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Naming wave 31 (family srtf): 0x004C7590 is ?SetAsRenderedThisFrame@CThing@@QAEXK@Z (Ego_r.pdb block order at 0x004C9150 + FableWin.pdb; was the
//   invented ?UpdateGraphicAppearance@CThing@@QAEXJ@Z)
// Naming wave 18: the global stand-in g_GameFramesPerSecond (0x01375550) is the protected static long CMainGameComponent::ConstantFPS, read through the
//   inline static accessor GetConstantFPS() as retail code outside the class does (name-only: the bytes are unchanged).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0077CD50, 117 bytes (+11 int3); default /O2 TU, no frame.
// Catalog label "CTCHighlightItem::vfunc_9" (the CTCBase FrameUpdate slot).
// Callees: CThingDef::GetSubDef<CHighlightItemDef> @ 0x0077D080, DoStartRunning() @ 0x0077CBE0,
//          CThing::UpdateGraphicAppearance(long) @ 0x004C7590 (15), DoMovement() @ 0x0077C960.
// Globals: the frames-per-second long @ 0x01375550.
// Shape: `(float)LifeTimer > def->StartDelaySeconds * fps` (`fild timer ; fild fps ; fmul [def+44h] ; fcompp ;
// test ah,5 ; jp`); the running arm has its own `inc ; ret` tail.
// Layout: CTCHighlightItem (PDB, matches retail): StartRunning +0x0C, Running +0x0D, LifeTimer +0x10, StartPos +0x14,
// PParticleEmitter +0x20 (CIntelligentPointer<CThing>); CTCBase ParentThing +0x04; retail CThing def object +0x70.
// The def pointer is read once into edi after GetSubDef and released by hand (`dec [edi+4] ; jne ; call [vtbl+4]`).

#include "fable_compiler.h"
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
    CDefPointer() {}
};

static FABLE_FORCEINLINE bool DecRefToZero(long& count) { return --count == 0; }
struct CThingDef {
    bool GetSubDefRaw(CDefPointer<const CHighlightItemDef>* out) const;   // 0x0077D080
    FABLE_FORCEINLINE bool GetSubDef(CDefPointer<const CHighlightItemDef>* out) const { out->Object = 0; return GetSubDefRaw(out); }
};
void* FindDef_CThingDef_GetSubDefRaw_0();   // stand-in callee of the stand-in body below
// Stand-in body (the real one is out of line in retail): it writes the out slot only inline, so VC7.1 knows the def
// pointer's address does not escape the call (the landed 0x00848730 idiom).
#pragma auto_inline(off)
__declspec(noinline) bool CThingDef::GetSubDefRaw(CDefPointer<const CHighlightItemDef>* out) const
{
    void* def = FindDef_CThingDef_GetSubDefRaw_0();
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
    void SetAsRenderedThisFrame(unsigned long reasons);    // 0x004C7590
};

#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"

CThing* __fastcall CreateThing(long defIndex, const C3DVector& position, long flags);   // 0x006E0880

struct CGameSubsystem {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08();
    virtual bool IsCameraIdle();                     // slot 9 (+0x24)
};

class CMainGameComponent {
protected:
    static long ConstantFPS;                             // 0x01375550 ?ConstantFPS@CMainGameComponent@@1JA (protected static)
public:
    static long __fastcall GetConstantFPS() { return ConstantFPS; }   // Ego_r / FableWin ?GetConstantFPS@CMainGameComponent@@SIJXZ (inline)
};

// NF484 class port (2026-11-28, route B-nobase / R483-1): the base is the shared CTCBase (its engine header under the landed
// define block below, copied from the landed includer 00/75/CTCCameraPointDefinitionBase_CTCCameraPointDefinitionBase_0075c180.cpp). CTCHighlightItem stays the row's local retail-offset model, now derived
// from it; the fields it modelled for the base's bytes (+0 .. sizeof(base)) are dropped, so its override is virtual (the
// Ego_r / FableWin U spelling of the self).
#define FABLE_RETAIL_CTCBASE
#include "engine/CTCBase.h"

struct CTCHighlightItem : public CTCBase  {
    bool          StartRunning;                      // +0x0C
    bool          Running;                           // +0x0D
    long          LifeTimer;                         // +0x10
    C3DVector     StartPos;                          // +0x14
    CBaseIntelligentPointer PParticleEmitter;        // +0x20 CIntelligentPointer<CThing>

    CGameSubsystem* GetGameSubsystem() const;        // 0x00686D60 (CTCBase: main game component +0x1C)
    protected:
    void DoStartRunning();
    public:
                           // 0x0077CBE0
    protected: void DoMovement(); public:                               // 0x0077C960
    void OnInitialActivate();
    void DoStopRunning();
    void FrameUpdate();
};

void CTCHighlightItem::FrameUpdate()
{
    if (StartRunning) {
        CThingDef* thingDef = ParentThing->PDef.operator->();
        CDefPointer<const CHighlightItemDef> pdef;
        thingDef->GetSubDef(&pdef);
        const CHighlightItemDef* def = pdef.Object;
        if (LifeTimer > def->StartDelaySeconds * CMainGameComponent::GetConstantFPS())
            DoStartRunning();
        ParentThing->SetAsRenderedThisFrame(15);
        ++LifeTimer;
        CHighlightItemDef* release = (CHighlightItemDef*)def;
        if (DecRefToZero(release->RefCount))
            release->Destroy();
    } else if (Running) {
        DoMovement();
        ++LifeTimer;
    }
}