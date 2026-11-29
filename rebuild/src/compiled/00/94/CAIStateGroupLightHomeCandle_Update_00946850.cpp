// Leaf: ?Update@CAIStateGroup_LightHomeCandle@@MAEXXZ
// CAIStateGroup_LightHomeCandle::Update() -- reserve a free action point on the candle, walk to it and look at the candle while it still needs changing, then use the candle, release the point, clear the candle and terminate
// Plan phase 4 (2026-11-05), C3DVector wave (rows with a second value class, from their landed source): the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end().
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00946850, length 653 bytes (+ int3 padding).
// Callees: CBaseIntelligentPointer::GetPItem @ 0x00A01B50 / dtor @ 0x00A01C10, CVectorMap::LowerBound @ 0x0040F020,
// CTCUserActionPointBase::GetNumberOfActionPointsInUse @ 0x007FEC10 / GetFreeActionPoint @ 0x007FEDE0 / FreeActionPoint
// @ 0x007FEF40, IsCandleInNeedOfChanging @ 0x00946730, AIAction_MoveToPos @ 0x0097EC00, CThing::GetPos @ 0x004C73D0,
// AIAction_LookAtPos @ 0x0097D580, CCreatureAction_UseObject ctor @ 0x0069F230 / dtor @ 0x006290E0,
// AIAction_PerformActionAndWait @ 0x0097DB70, CIntelligentPointer<CThing> ctor @ 0x004A96F0 / operator= @ 0x004A9760,
// Terminate @ 0x008FCF40.
// Shape: the HasTC result is stored in the bool that later receives the arrival flag (frame byte shared); the action-point
// component is the uninitialised out-parameter GetTC (the absent branch reads the key slot); the candle position is a
// frame C3DVector (user copy ctor); the pointer clear goes through a named null CIntelligentPointer.
// Layout: Ego_r.pdb CAIStateGroup_LightHomeCandle (0x1c): PCandle +0x14; retail CCreatureAction_UseObject is 0xe0 bytes.
// Name fix (agentNF5 2026-11-10): CAIStateGroupBase::AIAction_LookAtPos 0x0097D580 is protected, EAIActionReturn(EAIActionRepeat, C3DVector, long, float) (?AIAction_LookAtPos@CAIStateGroupBase@@IAE?AW4EAIActionReturn@@W4EAIActionRepeat@@VC3DVector@@JM@Z, Ego_r.pdb / FableWin.pdb).
// Name fix (agentNF5 2026-11-10): CAIStateGroupBase::AIAction_MoveToPos 0x0097EC00 is protected, EAIActionReturn(EAIActionRepeat, C3DVector, bool&, EMovementType, bool, bool, const CThing*, bool, float) (Ego_r.pdb / FableWin.pdb).
enum EMovementType;                           // MS forward enum
enum EAIActionRepeat;                         // MS forward enum
#include "fable_compiler.h"
#include "engine/C3DVector.h"
class CRightHandedSet { public: C3DVector Up, Forward; };
class CTCBase;
enum ETCInterfaceType { };                                   // CTCBase interface type (values unused here)
#include "engine/CVectorMap.h"
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;
class CThing { public:
    unsigned char _pad0[0x20];
    unsigned long m_presentBits[9];             // +0x20
    CInterfaceMap m_interfaces;                 // +0x44
    const C3DVector& GetPos() const;       // 0x004C73D0
    bool HasTC(long t) const { return (m_presentBits[t >> 5] >> (t & 31)) & 1; }
    template<class T> FABLE_FORCEINLINE void GetTC(T** ppOut, long interfaceType)
    {
        ETCInterfaceType type = (ETCInterfaceType)(interfaceType);
        CInterfaceMap* map = &m_interfaces;
        CInterfaceMap::value_type* it = map->LowerBound(type);
        *ppOut = (T*)((it == map->end() || interfaceType < it->first) ? map->end() : it)->second;
    }
};
class CThingCreatureBase : public CThing { public: };
struct CTCUserActionPointBase {
public:
    void SetActionPointAsFree(long a0);   // 0x007FEF40 (Ego_r.pdb ?SetActionPointAsFree@CTCUserActionPointBase@@QAEXJ@Z)
public:                 // interface 0x2d
    long GetNumberOfActionPointsInUse() const;        // 0x007FEC10
    bool GetFreeActionPoint(CThing& user, C3DVector& position, CRightHandedSet& orientation, long& index);   // 0x007FEDE0 (NF35: Ego_r + FableWin ..QAE_NAAVCThing@@AAVC3DVector@@AAVCRightHandedSet@@AAJ@Z)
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
template <class T> class CIntelligentPointer : public CBaseIntelligentPointer { public:
    CIntelligentPointer(T* item);               // 0x004A96F0
    CIntelligentPointer& operator=(const CIntelligentPointer& other);   // 0x004A9760

    T* GetPItem() const { return (T*)CBaseIntelligentPointer::GetPItem(); }
    void SetPItem(T* item) { CBaseIntelligentPointer::SetPItem((CBaseObject*)item); }
};
class CCreatureActionBase { public:
    virtual void v00();
    unsigned char _pad04[0xa4];
};
class CCreatureAction_UseObject : public CCreatureActionBase { public:
    unsigned char _padA8[0x38];
    CCreatureAction_UseObject(CThingCreatureBase& creature, CThing& usedThing, bool allowTurn);   // 0x0069F230
    virtual ~CCreatureAction_UseObject();               // 0x006290E0
};
class CAIBrain { public:
    unsigned char _pad[0x18];
    CThingCreatureBase* PCreature;              // +0x18
};
enum EAIActionReturn { };
class CAIStateGroupBase { public:
    virtual ~CAIStateGroupBase();
    CAIBrain* PBrain;                           // +0x04
    unsigned char _pad08[0x0c];
    CThingCreatureBase* GetCreature() const { return PBrain->PCreature; }
    protected:
    EAIActionReturn AIAction_MoveToPos(EAIActionRepeat repeat, C3DVector pos, bool& arrived, EMovementType movement, bool a, bool b, const CThing* avoid, bool c, float speed);   // 0x0097EC00
    public:
    protected:
    EAIActionReturn AIAction_LookAtPos(EAIActionRepeat repeat, C3DVector pos, long lookFlags, float tolerance);   protected: // 0x0097D580
    EAIActionReturn AIAction_PerformActionAndWait(const CCreatureActionBase& action, bool wait); public:   // 0x0097DB70
    void Terminate();                           // 0x008FCF40
};
class CAIStateGroup_LightHomeCandle : public CAIStateGroupBase { public:
    CIntelligentPointer<CThing> PCandle;        // +0x14
    bool IsCandleInNeedOfChanging(CThing* candle);   // 0x00946730
    protected:
    virtual void Update();
    public:
};

void CAIStateGroup_LightHomeCandle::Update()
{
    if (PCandle.GetPItem() == 0) {
        Terminate();
        return;
    }
    CTCUserActionPointBase* points;
    CThing* candle = PCandle.GetPItem();
    bool arrived = candle->HasTC(0x2d);
    if (arrived)
        candle->GetTC(&points, 0x2d);
    if (points->GetNumberOfActionPointsInUse() != 0 || !IsCandleInNeedOfChanging(PCandle.GetPItem())) {
        Terminate();
        return;
    }
    long index;
    C3DVector pos;
    CRightHandedSet orientation;
    if (!points->GetFreeActionPoint(*(CThing*)(GetCreature()), pos, orientation, index)) {
        Terminate();
        return;
    }
    long result;
    do {
        if (PCandle.GetPItem() == 0 || !IsCandleInNeedOfChanging(PCandle.GetPItem())) {
            ((CTCUserActionPointBase*)points)->SetActionPointAsFree(index);
            Terminate();
            return;
        }
        result = AIAction_MoveToPos((EAIActionRepeat)(2), pos, arrived, (EMovementType)(3), true, true, 0, true, 0.0f);
    } while (result == 4);
    if (result != 2 || PCandle.GetPItem() == 0 || !IsCandleInNeedOfChanging(PCandle.GetPItem())) {
        ((CTCUserActionPointBase*)points)->SetActionPointAsFree(index);
        Terminate();
        return;
    }
    C3DVector candlePos = PCandle.GetPItem()->GetPos();
    do {
        if (PCandle.GetPItem() == 0 || !IsCandleInNeedOfChanging(PCandle.GetPItem())) {
            ((CTCUserActionPointBase*)points)->SetActionPointAsFree(index);
            Terminate();
            return;
        }
        result = AIAction_LookAtPos((EAIActionRepeat)(2), candlePos, 0x11, 0.0027777f);
    } while (result == 4);
    if (result != 2 || PCandle.GetPItem() == 0 || !IsCandleInNeedOfChanging(PCandle.GetPItem())) {
        ((CTCUserActionPointBase*)points)->SetActionPointAsFree(index);
        return;
    }
    AIAction_PerformActionAndWait(CCreatureAction_UseObject(*GetCreature(), *PCandle.GetPItem(), false), false);
    ((CTCUserActionPointBase*)points)->SetActionPointAsFree(index);
    {
        CIntelligentPointer<CThing> none(0);
        PCandle = none;
    }
    Terminate();
}