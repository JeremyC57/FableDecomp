// CAIStateGroup_GoToBed::CAIStateGroup_GoToBed() -- default constructor.
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008FEB6B, length 44 bytes.
// Callees: CAIStateGroupBase::CAIStateGroupBase @ 0x008FD255 (out of line), CBaseIntelligentPointer::
// CBaseIntelligentPointer @ 0x00A01B10 (the CIntelligentPointer<CThing> member's inlined constructor:
// base ctor + its vtable 0x01238C6C), CCharString::CCharString() @ 0x0099E4B0 for the name member at +0x30.
// Vtable 0x0128B104 = CAIStateGroup_GoToBed (rtti-vtables.tsv).
//
// Shape: base ctor, own vtable store, then the members in declaration order: the intelligent pointer
// PBed at +0x14 (constructed inline, 8 bytes: vptr + item), and a CCharString at +0x30 (constructed out
// of line). Members +0x1c..+0x2f (bed times, sleep offsets used by InitStateGroup / IsInSleepTime) are
// left uninitialised by the constructor. No engine header: CAIStateGroup_GoToBed.h does not exist, so
// the layout is modelled locally on CAIStateGroupBase (0x14 bytes).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CAISTATEGROUPBASE
class CThing;


#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"
#include "engine/CAIStateGroupBase.h"
class CThingAICreature; class CWorld;



struct CAIStateGroup_GoToBed : CAIStateGroupBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual void Update();
    virtual bool IsRunnable();
    virtual bool IsStillValid() const;
    virtual void OnReplace();
    virtual void InitStateGroup(const CWorld &, CThingAICreature &);
    virtual bool InitCreaturePosition();

                      // +0x04 CAIStateGroupBase members (PBrain, priority, name, flags)
    CIntelligentPointer<CThing> PBed;           // +0x14
    long m_sleepTimeOffset;                     // +0x1c (uninitialised here)
    long m_bedTime;                             // +0x20 random 0..9 minutes (InitStateGroup)
    long m_wakeTime;                            // +0x24
    long m_pad28;                               // +0x28
    long m_state;                               // +0x2c (-1 in InitStateGroup)
    CCharString m_bedMarkerName;                // +0x30
    CAIStateGroup_GoToBed();
};

CAIStateGroup_GoToBed::CAIStateGroup_GoToBed()
    : CAIStateGroupBase()
    , PBed()
    , m_bedMarkerName()
{
}