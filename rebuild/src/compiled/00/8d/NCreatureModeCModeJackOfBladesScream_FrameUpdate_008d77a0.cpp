// NCreatureMode::CModeJackOfBladesScream::FrameUpdate() -- while the sword is alive and falling, for the first 30 frames interpolate its orientation from InitialSwordRHS towards (forward 0,1,0 / up 0,0,-1) and its position from InitialSwordPos towards SwordFallPos by timer/30, then advance the timer
// Leaf: ?FrameUpdate@CModeJackOfBladesScream@NCreatureMode@@UAEXXZ
// Plan phase 4 (2026-11-05), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) @ 0x008D77A0, 316 bytes (+ int3 padding).
// Callees: CBaseIntelligentPointer::GetPItem 0x00A01B50, CRightHandedSet::Interpolate 0x00A23190 (result by hidden pointer),
//   the sword thing's placement component (+0x60) slots 30 SetPosition (+0x78) and 75 SetRHSet (+0x12c).
// Layout = Ego_r.pdb CModeJackOfBladesScream (retail offsets equal the PDB's): PSword +0x74, InitialSwordRHS +0x7c,
//   SwordFalling +0x94, SwordFallTimer +0x98, PEmitter +0x9c, SwordFallPos +0xa4, InitialSwordPos +0xb0.
// Shape: the target set is built from six immediates (a float ctor; two C3DVector temporaries copy through the frame); the
//   interpolated set and the position are NAMED locals (GetPItem runs after them); the placement pointer comes through an
//   inline getter, which loads it straight into ecx (a direct member access loads eax and copies); the position is
//   `(SwordFallPos - InitialSwordPos) * t + InitialSwordPos` through inline C3DVector operators.
// Name (account C, 2026-12-24): Ego_r.pdb + FableWin.pdb ?FrameUpdate@CModeJackOfBladesScream@NCreatureMode@@UAEXXZ, slot 3 of the class table 0x01267D5C. Was ?FrameUpdate@CModeJackOfBladesScream@@QAEXXZ.
#define V4(n) virtual void n##0(); virtual void n##1(); virtual void n##2(); virtual void n##3();
#define V16(n) V4(n##a) V4(n##b) V4(n##c) V4(n##d)
#include "engine/C3DVector.h"
class CRightHandedSet { public:
    C3DVector Forward;
    C3DVector Up;
    CRightHandedSet() { }
    CRightHandedSet(float fx, float fy, float fz, float ux, float uy, float uz) : Forward(fx, fy, fz), Up(ux, uy, uz) { }
    CRightHandedSet Interpolate(const CRightHandedSet& to, float t) const;   // 0x00A23190
};
struct CThingPlacement {                           // the thing's placement component (+0x60)
    V16(a) virtual void b0(); virtual void b1(); virtual void b2(); virtual void b3(); virtual void b4(); virtual void b5(); virtual void b6(); virtual void b7();
    virtual void b8(); virtual void b9(); virtual void b10(); virtual void b11(); virtual void b12(); virtual void b13();
    virtual void SetPosition(const C3DVector& pos);       // slot 30 (+0x78)
    V16(c) V16(d) virtual void e0(); virtual void e1(); virtual void e2(); virtual void e3(); virtual void e4(); virtual void e5(); virtual void e6(); virtual void e7(); virtual void e8(); virtual void e9(); virtual void e10(); virtual void e11();
    virtual void SetRHSet(const CRightHandedSet& rhs);    // slot 75 (+0x12c)
};
class CThing { public:
    unsigned char    _pad00[0x60];
    CThingPlacement* m_pPlacement;                 // +0x60
    CThingPlacement* GetPlacement() const { return m_pPlacement; }
    unsigned char    _pad64[0x91 - 0x64];
    unsigned char    m_flags91;                    // +0x91 bit 0: dead
};
class CBaseObject;
class CBaseObjectPointer;
class CBaseIntelligentPointer {                       // vtable 0x0129C95C (Ego_r: vptr + PData, 8 bytes)
public:
    CBaseIntelligentPointer();                           // 0x00A01B10
    virtual ~CBaseIntelligentPointer();                  // 0x00A01C10
    CBaseObject* GetPItem() const;                       // 0x00A01B50
    void SetPItem(CBaseObject* item);                    // 0x00A01B90
private:
    CBaseObjectPointer* PData;                           // +0x04
};
template <class T> class CIntelligentPointer : public CBaseIntelligentPointer {
public:
    T* GetPItem() const { return (T*)CBaseIntelligentPointer::GetPItem(); }
    void SetPItem(T* item) { CBaseIntelligentPointer::SetPItem((CBaseObject*)item); }
};
inline bool IS_THING_ALIVE(const CIntelligentPointer<CThing>& p)
{
    if (p.GetPItem() != 0) {
        if (!(p.GetPItem()->m_flags91 & 1))
            return true;
    }
    return false;
}
namespace NCreatureMode {
class CModeJackOfBladesScream {
public:
    virtual void            FrameUpdate();         // slot 3
    unsigned char           _pad04[0x70];
    CIntelligentPointer<CThing> PSword;                // +0x74
    CRightHandedSet         InitialSwordRHS;       // +0x7c
    bool                    SwordFalling;          // +0x94
    long                    SwordFallTimer;        // +0x98
    CIntelligentPointer<CThing> PEmitter;              // +0x9c
    C3DVector               SwordFallPos;          // +0xa4
    C3DVector               InitialSwordPos;       // +0xb0
};
}

void NCreatureMode::CModeJackOfBladesScream::FrameUpdate()
{
    if (IS_THING_ALIVE(PSword) && SwordFalling) {
        CRightHandedSet target(0.0f, 1.0f, 0.0f, 0.0f, 0.0f, -1.0f);
        if (SwordFallTimer <= 30) {
            float t = SwordFallTimer * (1.0f / 30.0f);
            CRightHandedSet rhs = InitialSwordRHS.Interpolate(target, t);
            PSword.GetPItem()->GetPlacement()->SetRHSet(rhs);
            C3DVector pos = (SwordFallPos - InitialSwordPos) * t + InitialSwordPos;
            PSword.GetPItem()->GetPlacement()->SetPosition(pos);
            ++SwordFallTimer;
        }
    }
}