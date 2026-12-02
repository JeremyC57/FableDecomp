// CTCTurncoat::CTCTurncoat(CThing& parent) -- constructor: CTCBase, cleared turncoat state and effect pointers, empty stage-effect vector, the turncoat def, then the resistance-recovery delay (frames) and rate (per frame) from the def
// Leaf: ??0CTCTurncoat@@QAE@AAVCThing@@@Z
// Naming (NF456, r454b): the constructor takes `CThing&`, ??0CTCTurncoat@@QAE@AAVCThing@@@Z as both PDB name sets spell it (was ??0CTCTurncoat@@QAE@PAVCThing@@@Z); a reference passes the same pointer, so the object is unchanged.
// Naming (NF449 gen, 2026-11-25): callee-only respell of this row's base / member construct calls to the PDB constructor spelling
//   (T1 tracker; target self rows' Leaf): the row's own bodiless model ctor takes the PDB parameter types, call sites pass *x:
//   0x00686800 ??0CTCBase@@QAE@AAVCThing@@@Z (was ??0CTCBase@@QAE@PAVCThing@@@Z)
// Naming wave 18: the global stand-in g_framesPerSecond (0x01375550) is the protected static long CMainGameComponent::ConstantFPS, read through the
//   inline static accessor GetConstantFPS() as retail code outside the class does (name-only: the bytes are unchanged).
// Retail: Fable.exe @ 0x007C78C0, 153 bytes (`ret 4`; vtable 0x0126E6F4 = CTCTurncoat per rtti-vtables.tsv).
// Callees: CTCBase::CTCBase(CThing*) 0x00686800; CBaseIntelligentPointer::CBaseIntelligentPointer 0x00A01B10 (x2, then the
//          CIntelligentPointer<CThing> vtable 0x01238C6C), ::SetPItem 0x00A01B90 (TurncoatedEffect built from a null
//          pointer); CDefClassBase::GetSubDef<CTurncoatDef>(CDefPointer*) 0x007C8000 on the parent's def class (+0x70;
//          template label propagated); _ftol 0x00BFEA70. Global: CMainGameComponent::GetConstantFPS() (long) 0x01375550.
// Layout: engine/CTCTurncoat.h (Ego_r.pdb, packed) up to +0x3c; the retail stage-effect vector is 12 bytes, so
//         CreatureTurncoatResistance sits at +0x48 (PDB +0x4c). CTurncoatDef: TimeDelayBeforeResistanceRecoverySecs +0x38,
//         ResistanceRecoveryPerSec +0x3c.
// Shape: init-list members in declaration order (one ebp zero, ebx = 1 shared by TurncoatOverride and the body's
//        WillTurncoatTimer = 1 after GetSubDef); `secs * fps` truncates through _ftol, `perSec / fps` is `fdivr`.
class CThing;

// Naming (wfr3 C06): the sub-def call is the member template declared in engine/CDefClassBase.h (declaration only;
//   CDefClassBase_GetSubDef.h is not included, so the call stays out of line) on the shared engine/CDefPointer.h handle:
//   ??$GetSubDef@VCTurncoatDef@@@CDefClassBase@@QBE_NPAV?$CDefPointer@$$CBVCTurncoatDef@@@@@Z, the target's own self (was the stand-in ?GetSubDef_007c8000@CDefClassBase@@QAE_NPAUCDefPointer@@@Z
//   over row-local CDefClassBase / CDefPointer models). CTurncoatDef comes from engine/CTurncoatDef.h (TimeDelayBeforeResistanceRecoverySecs +0x38, ResistanceRecoveryPerSec +0x3c, as the row-local model had them).
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CDefClassBase.h"
#include "engine/CDefPointer.h"
#include "engine/CTurncoatDef.h"
struct CThingDefs {
    unsigned char _pad[0x70];
    CDefClassBase* m_pDefinition;                       // +0x70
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
template <class T> class CIntelligentPointer : public CBaseIntelligentPointer {  // vtable 0x01238C6C
public:
    CIntelligentPointer() : CBaseIntelligentPointer() {}
    CIntelligentPointer(T* item) : CBaseIntelligentPointer() { SetPItem(item); }

public:
    T* GetPItem() const { return reinterpret_cast<T*>(CBaseIntelligentPointer::GetPItem()); }
public:
    void SetPItem(T* item) { CBaseIntelligentPointer::SetPItem(reinterpret_cast<CBaseObject*>(item)); }
};

template <class T> struct SRetailAllocProxy {
    T* _M_data;
    SRetailAllocProxy(T* data) : _M_data(data) {}
};
template <class T> struct CRetailVector {               // STLport vector (12 bytes)
    T* _M_start;
    T* _M_finish;
    SRetailAllocProxy<T> _M_end_of_storage;
    CRetailVector() : _M_start(0), _M_finish(0), _M_end_of_storage(0) {}
};

class CMainGameComponent {
protected:
    static long ConstantFPS;                             // 0x01375550 ?ConstantFPS@CMainGameComponent@@1JA (protected static)
public:
    static long __fastcall GetConstantFPS() { return ConstantFPS; }   // Ego_r / FableWin ?GetConstantFPS@CMainGameComponent@@SIJXZ (inline)
};

class CTCBase { public:
    CTCBase(CThing& parent);                            // 0x00686800
    virtual void v00();
    CThingDefs* ParentThing;                            // +0x04
    unsigned char _pad_0x08[0x4];
};

class CTCTurncoat : public CTCBase { public:
    long                WillTurncoatTimer;              // +0x0c
    float               CurrentTurncoatedness;          // +0x10
    CDefPointer<const CTurncoatDef> PDef;               // +0x14
    CIntelligentPointer<CThing> TurncoatedEffect;               // +0x18
    long                TurncoatTimeLast;               // +0x20
    CIntelligentPointer<CThing> TurncoatOriginator;             // +0x24
    bool                TurncoatOverride;               // +0x2c
    long                TimeDelayBeforeResistanceRecoveryFrames;   // +0x30
    long                CurrentRecoveryTimer;           // +0x34
    float               ResistanceRecoveryPerFrame;     // +0x38
    CRetailVector<CIntelligentPointer<CThing> > TurncoatStageEffects;   // +0x3c
    float               CreatureTurncoatResistance;     // +0x48
    CTCTurncoat(CThing& parent);
    virtual void v00();
};

CTCTurncoat::CTCTurncoat(CThing& parent)
    : CTCBase(parent), CurrentTurncoatedness(0), TurncoatedEffect(0), TurncoatTimeLast(0), TurncoatOverride(true),
      CurrentRecoveryTimer(0), CreatureTurncoatResistance(0)
{
    ParentThing->m_pDefinition->GetSubDef(&PDef);
    WillTurncoatTimer = 1;
    TimeDelayBeforeResistanceRecoveryFrames = (long)(CMainGameComponent::GetConstantFPS() * PDef->TimeDelayBeforeResistanceRecoverySecs);
    ResistanceRecoveryPerFrame = PDef->ResistanceRecoveryPerSec / CMainGameComponent::GetConstantFPS();
}