// Leaf: ?GoToSpawnPoint@CAIStateGroup_HoverHornetQueen@@IAEXXZ
// CAIStateGroup_HoverHornetQueen::GoToSpawnPoint() -- switch the queen's navigator to hover, pick deposit position 1 (first time) or a random 1..4, find the "QueenDepositPos<n>" marker within 60 units (else use the creature's start position), look at the target, then fly to the marker facing the target until arrived; restore the navigator, or terminate when the state stops being runnable
// NF127 (2026-11-20, q5141): the stand-in GetPWorldSeed declaration moved onto the row-local CAIStateGroupBase model as the PDB protected const member ?GetPWorldSeed@CAIStateGroupBase@@IBEPAKXZ (0x008FCFD0).
// Plan phase 4 (2026-11-05), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12). Also: the local C2DCoordI removed too (engine/C3DVector.h includes engine/C2DCoordI.h, Ego_r TPI 0xa59e: public long X/Y, size 8).
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). Also: re-padded by-value maps +8.
// Flags: /GS
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0095B020, length 599 bytes (+ int3 padding), plain `ret`, /GS cookie (sprintf buffer).
// Callees: GetPWorld @ 0x008FCFC0, CWorld random-seed getter @ 0x0049D810 (labelled CVertexBufferWin32::DoSizeof; result unused),
// LowerBound @ 0x0040F020, SetNavigatorToType @ 0x006CBA80, GetPWorldSeed @ 0x008FCFD0, GFROR13 @ 0x00497890, sprintf @ 0x00BFEB10,
// CCharString @ 0x0099EBF0 / 0x0099EC30 / ~ @ 0x0099EAE0, CThing::GetPos @ 0x004C73D0, _ftol @ 0x00BFEA70,
// PeekThingSearchTools @ 0x008FD000, GetPFirstThingInRoughArea<CThingFilter_HasScriptName,CThing> @ 0x007FD110,
// 0x007FD110 is the <CThingFilter_HasScriptName, CThing> instance (filter operator 0x006A7E30 compares the ScriptName; naming wave 19)
// IsStillRunnable @ 0x0095A420, GetPItem @ 0x00A01B50, AIAction_LookAtPos @ 0x0097D580,
// AIAction_MoveToPosProximityAndFacePos @ 0x0091D510, Terminate @ 0x008FCF40. String "QueenDepositPos%d" @ 0x01294EE4.
// Shape: the search rectangle is a function-scope local written member by member (Left/Top/Right/Bottom); a ctor or a
// block-scoped rectangle shares the look-at vector's frame words (frame 0x54) and schedules x+60 first.
// Name fix (agentNF24): 0x0095A420 respelled the protected CAIStateGroup_HoverHornetQueen::IsStillRunnable (Ego_r 0x0097ECE0 / FableWin 0x02C0FEC0 ?IsStillRunnable@CAIStateGroup_HoverHornetQueen@@IAE_NXZ; was public)
#include <stdio.h>
#include "engine/C3DVector.h"
#include "engine/EMovementType.h"
class CCharString { public:
    void* PData;
    CCharString(const char* text, long length);  // 0x0099EBF0
    CCharString(const CCharString& other);       // 0x0099EC30
    ~CCharString();                              // 0x0099EAE0
};
class CThingFilter_HasScriptName { public:
    CCharString Name;
    CThingFilter_HasScriptName(const CCharString& name) : Name(name) { }
};
// NF55 (round 7): the CRectI stand-in is the shared engine/C2DBoxI.h (Ego_r C2DBoxI: TLX/TLY/BRX/BRY, user default ctor).
#include "engine/C2DBoxI.h"
long __fastcall GFROR13(unsigned long);  // 0x00497890
class CTCBase;
enum ETCInterfaceType { };                                   // CTCBase interface type (values unused here)
#include "engine/CVectorMap.h"
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;
class CThing { public:
    unsigned char _pad0[0x20];
    unsigned long m_presentBits[9];             // +0x20
    CInterfaceMap m_interfaces;                 // +0x44
    unsigned char _pad54[0x94];
    C3DVector StartPos;                         // +0xe8
    const C3DVector& GetPos() const;       // 0x004C73D0
};
class CThingCreatureBase : public CThing { public: };
class CTCCreatureNavigation { public:
    void SetNavigatorToType(unsigned long);         // 0x006CBA80
};
extern const unsigned long NAVIGATOR_TYPE_FLYER;   // 0x0129CB44
extern const unsigned long NAVIGATOR_TYPE_A_STAR;   // 0x0129CBA4 (NF95 q11442: FableWin public ?NAVIGATOR_TYPE_A_STAR@@3KB, value 3; was g_NavigatorTypeDefault)
class CWorld {
public:
    unsigned long* GetWorldSeed() const;   // 0x0049D810 (Ego_r.pdb ?GetWorldSeed@CWorld@@QBEPAKXZ)
private:              // 0x0049D810
};
class CThingSearchTools { public:
    // NF55 (round 7): Ego_r.pdb ??$GetPFirstThingInRoughArea@VCThingFilter_HasScriptName@@VCThing@@@CThingSearchTools@@QBE_NABVC2DBoxI@@
    // ABVCThingFilter_HasScriptName@@PAPAVCThing@@@Z, a member-template instance returning bool (the result is ignored here).
    template <class TFilter, class T> bool GetPFirstThingInRoughArea(const C2DBoxI& area, const TFilter& filter, T** found) const;   // 0x007FD110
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
class CAIBrain { public:
    unsigned char _pad[0x18];
    CThingCreatureBase* PCreature;              // +0x18
};
enum EAIActionRepeat { AI_ACTION_REPEAT_ONCE = 0, AI_ACTION_REPEAT_UNTIL_DONE = 1, AI_ACTION_REPEAT_POLL = 2 };
enum EAIActionReturn { AI_ACTION_STOPPING = 1, AI_ACTION_DONE = 2, AI_ACTION_ABORTED = 3, AI_ACTION_RUNNING = 4 };
class CAIStateGroupBase { public:
protected:
    unsigned long* GetPWorldSeed() const;   // 0x008FCFD0 Ego_r.pdb 0x00847E20 / FableWin.pdb 0x0288DA10 ?GetPWorldSeed@CAIStateGroupBase@@IBEPAKXZ (protected const; NF127 q5141)
public:
    virtual ~CAIStateGroupBase();
    CAIBrain* PBrain;                           // +0x04
    unsigned char _pad08[0x0c];
    CThingCreatureBase* GetCreature() const { return PBrain->PCreature; }
protected:
    CWorld& GetWorld() const;                        // 0x008FCFC0 ?GetWorld@CAIStateGroupBase@@IBEAAVCWorld@@XZ (Ego_r/FableWin, protected; agentNF16: was GetPWorld)
public:
protected:
    const CThingSearchTools& PeekThingSearchTools() const;   // 0x008FD000 (Ego_r.pdb ?PeekThingSearchTools@CAIStateGroupBase@@IBEABVCThingSearchTools@@XZ, protected)  // 0x008FD000
public:
    void Terminate();                           // 0x008FCF40
protected:
    EAIActionReturn AIAction_LookAtPos(EAIActionRepeat repeat, C3DVector pos, long flags, float tolerance);   // 0x0097D580
public:
};
struct CAIStateGroup_HoverMovementBase : CAIStateGroupBase {
protected:
    // Both PDB name sets: protected, EMovementType (agentNF36 name fix; was public / long).
    EAIActionReturn AIAction_MoveToPosProximityAndFacePos(EAIActionRepeat repeat, const C3DVector& pos, float proximity,
        const C3DVector& facePos, bool& arrived, EMovementType movementType);   // 0x0091D510
public:
};
struct CAIStateGroup_HoverHornetQueen : CAIStateGroup_HoverMovementBase {
    CIntelligentPointer<CThing> PTarget;            // +0x14
    C3DVector StartPos;                         // +0x1c
    C3DVector ArenaCentrePos;                   // +0x28
    bool FirstSpawn;                            // +0x34
protected:
    bool IsStillRunnable();                     // 0x0095A420 (protected: Ego_r/FableWin IAE)
public:
    protected:
    void GoToSpawnPoint();
    public:
};

void CAIStateGroup_HoverHornetQueen::GoToSpawnPoint()
{
    ((CWorld*)((&GetWorld())))->GetWorldSeed();
    CThingCreatureBase* creature = GetCreature();
    CTCCreatureNavigation* nav;
    bool has = (creature->m_presentBits[0] >> 7) & 1;
    if (has) {
        ETCInterfaceType type = (ETCInterfaceType)(7);
        CInterfaceMap* map = &creature->m_interfaces;
        CInterfaceMap::value_type* it = map->LowerBound(type);
        nav = (CTCCreatureNavigation*)((it == map->end() || 7 < it->first) ? map->end() : it)->second;
    }
    nav->SetNavigatorToType(NAVIGATOR_TYPE_FLYER);
    CThing* found = 0;
    long index;
    if (FirstSpawn) {
        index = 1;
        FirstSpawn = false;
    } else {
        unsigned long& seed = *GetPWorldSeed();
        seed = seed * 0x24A1 + 0x24DF;
        seed = GFROR13(seed);
        index = seed % 4 + 1;
    }
    char text[32];
    sprintf(text, "QueenDepositPos%d", index);
    C2DBoxI area;
    C3DVector target;
    {
        CCharString name(text, -1);
        CThingFilter_HasScriptName filter(name);
        const C3DVector& pos = GetCreature()->GetPos();
        C2DCoordI centre((long)pos.X, (long)pos.Y);
        area.TLX = centre.X - 60;
        area.TLY = centre.Y - 60;
        area.BRX = centre.X + 60;
        area.BRY = centre.Y + 60;
        PeekThingSearchTools().GetPFirstThingInRoughArea(area, filter, &found);
    }
    if (found)
        target = found->GetPos();
    else
        target = GetCreature()->StartPos;
    if (IsStillRunnable()) {
        C3DVector look = PTarget.GetPItem()->GetPos();
        if (AIAction_LookAtPos(AI_ACTION_REPEAT_UNTIL_DONE, look, 0x11, 0.05f) != AI_ACTION_DONE) {
            Terminate();
            return;
        }
        if (IsStillRunnable()) {
            EAIActionReturn result;
            do {
                bool arrived;
                result = AIAction_MoveToPosProximityAndFacePos(AI_ACTION_REPEAT_POLL, target, 0.3f, look, arrived, AI_MOVEMENT_HOVER_FAST);
                if (!IsStillRunnable()) {
                    Terminate();
                    return;
                }
            } while (result == AI_ACTION_RUNNING);
            nav->SetNavigatorToType(NAVIGATOR_TYPE_A_STAR);
            return;
        }
    }
    Terminate();
}