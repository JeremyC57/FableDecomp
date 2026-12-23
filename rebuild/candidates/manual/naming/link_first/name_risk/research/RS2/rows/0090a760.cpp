// CCreatureAction_ForcePushInto::CCreatureAction_ForcePushInto(CThingCreatureBase*, bool) -- base CCombatActionBase(owner, 150, zeroed CSoundPair), one bool member at +0x114
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0090A760, length 63 bytes (+ int3 padding).
// Callees: CCombatActionBase::CCombatActionBase(CThingCreatureBase&, long, const CSoundPair&) @ 0x00858030.
// Vtable 0x012783D4 = CCreatureAction_ForcePushInto (rtti-vtables.tsv), so the manifest module
// CCombatAction_GenericStrikeResponseKnockdownRecoverBase is a propagated label and wrong.
// Shape: the zeroed pair is stored before the pushes (`xor eax,eax ; mov [esp+4],eax ; mov [esp+8],eax`),
// the bool argument is read after the base call (`mov dl,[esp+14h]`) and stored at +0x114.
#define FABLE_RETAIL_CCOMBATACTIONBASE_SOUNDCTOR
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCREATUREACTIONBASE
#include "engine/CCombatActionBase.h"
class CCreatureActionBase;
class CThingCreatureBase;

class CSoundPair { public:
    long m_first;
    long m_second;
    CSoundPair() : m_first(0), m_second(0) { }
};


class CCreatureAction_ForcePushInto : public CCombatActionBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual CCreatureActionBase *Clone() const;
    virtual void Initialise();
 public:
    bool m_pushLeft;                            // +0x114
    CCreatureAction_ForcePushInto(CThingCreatureBase* owner, bool pushLeft);
};

CCreatureAction_ForcePushInto::CCreatureAction_ForcePushInto(CThingCreatureBase* owner, bool pushLeft)
    : CCombatActionBase(*owner, 150, CSoundPair()), m_pushLeft(pushLeft)
{
}