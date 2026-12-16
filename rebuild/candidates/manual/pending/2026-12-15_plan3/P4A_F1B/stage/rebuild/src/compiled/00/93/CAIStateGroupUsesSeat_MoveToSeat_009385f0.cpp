// CAIStateGroup_UsesSeat::MoveToSeat(EMovementType movement) -- walk to the seat position while the seat stays valid, then turn to face the seat
// Leaf: ?MoveToSeat@CAIStateGroup_UsesSeat@@IAE_NW4EMovementType@@@Z
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Plan phase 4 (2026-11-05), C3DVector wave (rows with a second value class, from their landed source): the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end().
// Retail: Fable.exe (TLC, VC7.1) @ 0x009385F0; SW2 sweep (advisor/009385f0/probe/r1.cpp).
// Name fix (agentNF5 2026-11-10): CAIStateGroupBase::AIAction_LookAtPos 0x0097D580 is protected, EAIActionReturn(EAIActionRepeat, C3DVector, long, float) (?AIAction_LookAtPos@CAIStateGroupBase@@IAE?AW4EAIActionReturn@@W4EAIActionRepeat@@VC3DVector@@JM@Z, Ego_r.pdb / FableWin.pdb).
// Name fix (agentNF5 2026-11-10): CAIStateGroupBase::AIAction_MoveToPos 0x0097EC00 is protected, EAIActionReturn(EAIActionRepeat, C3DVector, bool&, EMovementType, bool, bool, const CThing*, bool, float) (Ego_r.pdb / FableWin.pdb).
class CThing;
enum EMovementType;                           // MS forward enum
enum EAIActionRepeat;                         // MS forward enum
enum EAIActionReturn;                         // MS forward enum
class CTCBase;
#include "engine/C3DVector.h"
class CRightHandedSet { public:
    C3DVector Up;                               // +0x00
    C3DVector Forward;                          // +0x0c
};
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#include "engine/CThing.h"
#include "engine/CVectorMap.h"
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;

class CThingPhysical : public CThing { public:
    const C3DVector& PeekPos() const;    // 0x006A4D00
};
struct CThingCreature : public CThingPhysical {
};
class CBaseObject;
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"
struct CIntelligentPointerThingObject : CBaseIntelligentPointer {  // CIntelligentPointer<CThingObject>
    virtual void v00();
};
struct CTCUserActionPointBase {                 // interface 0x2d
    bool GetFreeActionPoint(CThing& user, C3DVector& position, CRightHandedSet& orientation, long& index);   // 0x007FEDE0 (NF35: Ego_r + FableWin ..QAE_NAAVCThing@@AAVC3DVector@@AAVCRightHandedSet@@AAJ@Z)
};
class CAIBrain { public:
    unsigned char _pad[0x18];
    CThingCreature* PCreature;                  // +0x18
};
class CAIStateGroupBase { public:
    virtual ~CAIStateGroupBase();
    virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04(); virtual void v05();
    virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09(); virtual void v10();
    virtual void v11(); virtual void v12(); virtual void v13();
    virtual bool IsSeatValid();                 // slot 14 (+0x38)
    CAIBrain* PBrain;                           // +0x04
    long ScriptAIPriority;                      // +0x08
    void* Name_PStringData;                     // +0x0c
    unsigned char Terminated;                   // +0x10
    unsigned char Priority;
    unsigned char Enabled;
    unsigned char _pad_0x13;
    protected:
    EAIActionReturn AIAction_MoveToPos(EAIActionRepeat repeat, C3DVector pos, bool& reached, EMovementType movement, bool a, bool b, const CThing* thing, bool c, float speed);    // 0x0097EC00
    public:
    protected:
    EAIActionReturn AIAction_LookAtPos(EAIActionRepeat repeat, C3DVector pos, long flags, float speed);   // 0x0097D580
    public:
};
struct CAIStateGroup_UsesSeat : CAIStateGroupBase {
    CIntelligentPointerThingObject PSeat;       // +0x14
    bool GotSeatPos;                            // +0x1c
    bool Sitting;                               // +0x1d
    long SeatPosIndex;                          // +0x20
    C3DVector SeatPos;                          // +0x24
    bool SittingOnBench;                        // +0x30
    CThingCreature* GetCreature() const { return PBrain->PCreature; }
protected:
    bool MoveToSeat(EMovementType movement);    // Ego_r + FableWin: protected, EMovementType
};

bool CAIStateGroup_UsesSeat::MoveToSeat(EMovementType movement)
{
    if (((CThing*)PSeat.GetPItem()) == 0 || !IsSeatValid())
        return false;
    CRightHandedSet orientation;
    {
        CTCUserActionPointBase* point;
        ((CThing*)PSeat.GetPItem())->GetTC(TCI_SINGLE_USER_ACTION_POINTS, &point);
        if (!point->GetFreeActionPoint(*(CThing*)(GetCreature()), SeatPos, orientation, SeatPosIndex))
            return false;
    }
    GotSeatPos = true;
    long result;
    {
        bool reached;
        do {
            if (((CThing*)PSeat.GetPItem()) == 0 || !IsSeatValid())
                return false;
            result = AIAction_MoveToPos((EAIActionRepeat)(2), SeatPos, reached, movement, true, true, 0, true, 0.0f);
        } while (result == 4);
    }
    if (result != 2)
        return false;
    if (((CThing*)PSeat.GetPItem()) == 0 || !IsSeatValid())
        return false;
    C3DVector forward = orientation.Forward;
    C3DVector lookPos = forward + PBrain->PCreature->PeekPos();
    do {
        if (((CThing*)PSeat.GetPItem()) == 0 || !IsSeatValid())
            return false;
        result = AIAction_LookAtPos((EAIActionRepeat)(2), lookPos, 0x11, 0.0027777f);
    } while (result == 4);
    if (result != 2)
        return false;
    if (((CThing*)PSeat.GetPItem()) == 0 || !IsSeatValid())
        return false;
    return true;
}