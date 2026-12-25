// CCreatureAction_ShowToSheatheTrophy::`scalar deleting destructor'(unsigned int flags) -- the compiler-generated deleting destructor: the implicit ~CCreatureAction_ShowToSheatheTrophy inlined (destroying the inherited CCreatureAction_ShowTrophy::PEmitter and PTrophyBeingShown, then ~CCreatureActionBase), and operator delete when bit 0 of flags is set; returns this
// Leaf: ??_GCCreatureAction_ShowToSheatheTrophy@@UAEPAXI@Z
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006DF8C0, 48 bytes, thiscall, `ret 4`; reached only through vtable slot 0.
// Identity: CCreatureAction_ShowToSheatheTrophy -- proven; evidence: vtable 0x0125F9F4 slot 0 (RTTI .?AVCCreatureAction_ShowToSheatheTrophy@@ : CCreatureAction_ShowTrophy : CCreatureActionBase); Ego_r.pdb gives ShowToSheatheTrophy no members of its own, so the two intelligent pointers destroyed are CCreatureAction_ShowTrophy::PEmitter (+0xB5, packed after the PostedDeed bool) and PTrophyBeingShown (+0xA8) through its inlined implicit destructor; 0x00693EF0 stores the CCreatureActionBase vtable 0x01259D24.
// Label: the manifest's "`vector_deleting_destructor'" is propagated across byte-identical bodies.
// Callees: CBaseIntelligentPointer::~CBaseIntelligentPointer 0x00A01C10 (twice: the implicit ~CIntelligentPointer<CThing>), CCreatureActionBase::~CCreatureActionBase 0x00693EF0, operator delete 0x00BFE9BC.
// Shape: no vtable store -- VC7.1 resets the vptr only in user-written destructors, and every destructor between this class
//   and CCreatureActionBase is implicit (CCreatureActionBase's own one stores its vtable); member destructors run in reverse declaration order.
//   The deleting destructor is emitted with the vtable, i.e. in a TU that constructs the class: MakeOne is that
//   construction. KillTrophy / KillOne's qualified explicit destructor calls make VC7.1 define both implicit destructors
//   before it generates the vtable's deleting destructor, which then inlines the two-level chain (without them it calls
//   the implicit ~CCreatureAction_ShowTrophy out of line: 30 bytes against 48). Same fix as G032 (0x009C6F40).
// Model: local -- no engine header for this class; the bases are sized to the retail layout.
#define FABLE_TEST_CREATURE_ACTION_LIFETIME
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_VT_CCREATUREACTIONBASE
#define FABLE_RETAIL_BASE_OBJECT
class CThing;
#include "engine/CBaseClass.h"                         // CBaseClass() 0x0099A2D0, ~CBaseClass 0x0099A2E0
#include "engine/CCreatureActionBase.h"
class CCreatureActionBase;
class CBaseClassNonCopyable : public CBaseClass { };
#pragma pack(push, 1)
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"
#pragma pack(pop)
class CCreatureAction_ShowTrophy : public CCreatureActionBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual void Initialise();
    virtual void PerformAction();
    virtual void FinishAction();
    virtual CCreatureActionBase *Clone() const;

public:
    CIntelligentPointer<CThing> PTrophyBeingShown;  // +0xa8
    unsigned long ShowingTrophyDeedHandle;          // +0xb0
    bool PostedDeed;                                // +0xb4
    CIntelligentPointer<CThing> PEmitter;           // +0xb5
};
class CCreatureAction_ShowToSheatheTrophy : public CCreatureAction_ShowTrophy {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual void FinishAction();
    virtual CCreatureActionBase *Clone() const;
private:
};
// LF5 (link-first, LF5_MAKEONE_1): MakeOne is file-local (anonymous namespace). It was an external ?MakeOne@@YAPAXXZ that 204 landed rows
//   defined strongly (group-1 collision, LNK2005); the object is unchanged but for that helper's name (objeq under the ?A0x rename).
namespace {
void* MakeOne()
{
    return new CCreatureAction_ShowToSheatheTrophy;
}
}
void KillTrophy(CCreatureAction_ShowTrophy* p) { p->CCreatureAction_ShowTrophy::~CCreatureAction_ShowTrophy(); }
void KillOne(CCreatureAction_ShowToSheatheTrophy* p) { p->CCreatureAction_ShowToSheatheTrophy::~CCreatureAction_ShowToSheatheTrophy(); }