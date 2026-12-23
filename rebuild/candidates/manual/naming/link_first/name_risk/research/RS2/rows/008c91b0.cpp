// CCreatureAction_BanditKingStuckGetHit::CCreatureAction_BanditKingStuckGetHit() -- base CCombatActionBase(250), own vtable (0x01281EE4), default-constructed CIntelligentPointer member at +0x114
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008C91B0, length 48 bytes.
// Callees: CCombatActionBase::CCombatActionBase(long) @ 0x00857E40, CBaseIntelligentPointer::CBaseIntelligentPointer @ 0x00A01B10
// (the inline CIntelligentPointer default constructor: base call then its vtable 0x01238C6C, rtti-vtables.tsv)
// Shape: base, this class's vtable, then the init-list member: the member's inline constructor is a call so the
// derived vtable store stays ahead of it (only plain stores sink it). The member's address is kept in edi for its
// vtable store. The PDB build has this pointer at +0x12c (its CCombatActionBase is 0x18 bytes wider).
#define FABLE_RETAIL_CCOMBATACTIONBASE_TARGETCTOR
#define FABLE_RETAIL_CCOMBATACTIONBASE_MELEE_COPYCTOR
#define FABLE_RETAIL_CCOMBATACTIONBASE_MELEE_PRIORITYCTOR
#define FABLE_RETAIL_CCOMBATACTIONBASE_PRIORITYCTOR
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCREATUREACTIONBASE
class CBaseObject;

class CBaseObjectPointer;
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"
class CSoundPair;
#include "engine/CCombatActionBase.h"
class CCreatureActionBase;

class CThing;


class CCreatureAction_BanditKingStuckGetHit : public CCombatActionBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual CCreatureActionBase *Clone() const;
    virtual void Initialise();
    virtual void FinishAction();
 public:             // vtable 0x01281EE4
    CIntelligentPointer<CThing> PTarget;            // +0x114 CIntelligentPointer<CThing>
    CCreatureAction_BanditKingStuckGetHit();
};

CCreatureAction_BanditKingStuckGetHit::CCreatureAction_BanditKingStuckGetHit()
    : CCombatActionBase(250)
    , PTarget()
{
}