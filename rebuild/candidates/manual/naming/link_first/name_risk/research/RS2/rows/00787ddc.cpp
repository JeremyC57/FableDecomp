// CTCProjectileTrap::CTCProjectileTrap(CThing* thing) -- CTCTrapBase(thing), shot / idle timers -1, no shots this round, own vtable, an empty target intelligent pointer
// Leaf: ??0CTCProjectileTrap@@QAE@AAVCThing@@@Z
// Respelled 2026-11-16: CTCTrapBase(CThing&) (0x0078918D, as Ego_r.pdb and FableWin.pdb spell it); this constructor too (Ego_r.pdb and FableWin.pdb).
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00787DDC, length 54 bytes; size TU (unaligned entry, pass-through
// `push dword ptr [esp+0Ch]`, `or dword ptr [..],-1` / `and dword ptr [..],0` immediates): `#pragma optimize("s", on)`.
// Callees: CTCTrapBase::CTCTrapBase(CThing&) @ 0x0078918D, CBaseIntelligentPointer::CBaseIntelligentPointer() @ 0x00A01B10.
// Vtables 0x0126B90C = CTCProjectileTrap, 0x01238C6C = CIntelligentPointer (rtti-vtables.tsv).
// Layout = Ego_r.pdb CTCProjectileTrap (0x80) less 0xc bytes: CTCTrapBase holds three std::vectors (HitThings, ImmuneThings,
// TriggerThings) that are 12 bytes in retail, so CTCTrapBase is 0x60 and ShotTimer +0x60, IdleTimer +0x64,
// NumShotsThisRound +0x68, PTarget (CIntelligentPointer<CThing>) +0x6c. engine/CTCTrapBase.h follows the PDB offsets, so the
// base is modelled locally as an opaque 0x60-byte polymorphic base.
// Shape: the three scalar initialisers are scheduled BEFORE the derived vtable store (plain init-list members in this
// module), the intelligent pointer after it (out-of-line base constructor + inline vtable store through `edi`).
#define FABLE_RETAIL_CTCBASE
#include "engine/CTCBase.h"
class CCharString; enum ETCInterfaceType;
#pragma optimize("s", on)
class CThing;

struct CTCTrapBase : public CTCBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual void OnInitialActivate();
    virtual void FrameUpdate();
    virtual void OnKill();
    virtual bool HasFrameUpdate() const;
    virtual void BulletTimeFrameUpdate();
protected:
    virtual void InitTrap();
    virtual void UpdateTrap() = 0;
    virtual void TriggerTrap() = 0;
    virtual void ResetTrap() = 0;
public:                                  // retail 0x60 bytes
    unsigned char _body[0x54];                              // +0x04 CTCBase, HitThings .. TrapType
    CTCTrapBase(CThing& thing);                       // 0x0078918D
};

#pragma pack(push, 1)
class CBaseObject;
class CBaseObjectPointer;
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"
#pragma pack(pop)

struct CTCProjectileTrap : CTCTrapBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual CCharString GetClassTypeName() const;
protected:
    virtual void UpdateTrap();
    virtual void TriggerTrap();
    virtual void ResetTrap();
public:              // vtable 0x0126B90C
    long                ShotTimer;                          // +0x60
    long                IdleTimer;                          // +0x64
    long                NumShotsThisRound;                  // +0x68
    CIntelligentPointer<CThing> PTarget;                            // +0x6c
    CTCProjectileTrap(CThing& thing);
};

CTCProjectileTrap::CTCProjectileTrap(CThing& thing)
    : CTCTrapBase(thing)
    , ShotTimer(-1)
    , IdleTimer(-1)
    , NumShotsThisRound(0)
    , PTarget()
{
}