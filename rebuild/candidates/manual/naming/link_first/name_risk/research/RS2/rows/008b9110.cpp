// CCreatureAction_ScreamerDie::CCreatureAction_ScreamerDie() -- base CCombatActionBase(250), own vtable (0x0127B374), the CIntelligentPointer at +0x114 default-constructed (base CBaseIntelligentPointer, its vtable 0x01238C6C, SetPItem(0))
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008B9110, length 53 bytes.
// Callees: CCombatActionBase::CCombatActionBase(long) @ 0x00857E40, CBaseIntelligentPointer::CBaseIntelligentPointer @ 0x00A01B10, CBaseIntelligentPointer::SetPItem @ 0x00A01B90.
// Shape: no arguments (`ret`); the family-44 intelligent-pointer default constructor is inlined after this class's vtable store.
#define FABLE_RETAIL_CCOMBATACTIONBASE_TARGETCTOR
#define FABLE_RETAIL_CCOMBATACTIONBASE_MELEE_COPYCTOR
#define FABLE_RETAIL_CCOMBATACTIONBASE_MELEE_PRIORITYCTOR
#define FABLE_RETAIL_CCOMBATACTIONBASE_PRIORITYCTOR
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCREATUREACTIONBASE
class CSoundPair;
#include "engine/CCombatActionBase.h"
class CCreatureActionBase;
class CThingCreatureBase; class CThing; class CCharString; class CBaseObject;
class CSoundPair { public:                         // two sound ids, zeroed by the inline constructor (register-zeroed stack stores)
    long FirstSound;
    long LastSound;
    CSoundPair() : FirstSound(0), LastSound(0) { }
};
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
template <class T> class CIntelligentPointer : public CBaseIntelligentPointer {   // vtable 0x01238C6C
public:
    CIntelligentPointer() : CBaseIntelligentPointer() { SetPItem(0); }
    CIntelligentPointer(const CIntelligentPointer& other) : CBaseIntelligentPointer() { SetPItem(other.GetPItem()); }

    T* GetPItem() const { return (T*)CBaseIntelligentPointer::GetPItem(); }
    void SetPItem(T* item) { CBaseIntelligentPointer::SetPItem((CBaseObject*)item); }
};

class CCreatureAction_ScreamerDie : public CCombatActionBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual CCreatureActionBase *Clone() const;
    virtual void Initialise();
    virtual void FrameUpdate();
    virtual void FinishAction();
 public:   // vtable 0x0127B374
    CIntelligentPointer<CThing> m_target;           // +0x114
    CCreatureAction_ScreamerDie();
};

CCreatureAction_ScreamerDie::CCreatureAction_ScreamerDie()
    : CCombatActionBase(250)
    , m_target()
{
}