// CAIStateGroup_KidPlayHopscotch::OnActivate() -- count the game start and broadcast a "hopscotch started"
// Leaf: ?OnActivate@CAIStateGroup_KidPlayHopscotch@@MAEXXZ
// Name fix (PLAN3 S2_E2W, RTTI vtable slot + Ego_r.pdb / FableWin.pdb): the member is virtual in retail (its vftable slot, RTTI class CAIStateGroup_KidPlayHopscotch);
//   the local model declares it protected virtual; the local CAIStateGroupBase model declares its virtual destructor in place of the `void* __vftable` word (same layout).
// message (type 0x18) from the hopscotch marker's position, naming the kid and the marker.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00941550, length 83 bytes (+ int3 padding).
// Callees: CBaseIntelligentPointer::GetPItem @ 0x00A01B50 (the marker pointer at +0x15 -- the object really is
// unaligned: a bool at +0x14 precedes it, hence `lea edi,[esi+15h]`; called twice), CAIStateGroupBase::GetPWorld
// @ 0x008FCFC0, CThing::GetPosition @ 0x004C73D0 (C3DVector*), CMessageEventManager::AddMessage(type, ulong
// distance, C3DVector* pos, CThing* source, CThing* extra, float, float, long) @ 0x00687540 on the world's
// message manager at +0x60 (result dropped).
// Shape: the counter at +0x60 is incremented first, then the creature, the marker and the world's message
// manager are NAMED locals (ebx, ebp, esi) read before the argument pushes (a bare `GetWorld().mgr->Add(...)`
// makes the world call after the pushes); the arguments go right to left (0, 0.0f, 0.0f, GetPItem(), creature,
// marker->GetPosition(), 9999999, 0x18). No engine header for this class; the layout is local (pack(1) for the
// unaligned pointer), names descriptive.
// Name fix (agentNF5 2026-11-10): CMessageEventManager::AddMessage 0x00687540 is ?AddMessage@CMessageEventManager@@QAEPAVCMessageEvent@@W4EMessageEventType@@KABVC3DVector@@PAVCThing@@2MMJ@Z (Ego_r.pdb / FableWin.pdb): EMessageEventType, a const C3DVector reference, CMessageEvent* result.
enum EMessageEventType;                            // MS forward enum (CMessageEventManager::AddMessage 0x00687540 takes it)
class C3DVector;

#include "engine/CThing.h"

class CMessageEvent;

class CMessageEventManager { public:
    CMessageEvent* AddMessage(EMessageEventType type, unsigned long distance, const C3DVector& pos, CThing* source, CThing* extra, float a, float b, long c);     // 0x00687540
};

class CWorld { public:
    unsigned char _pad[0x60];
    CMessageEventManager* m_pMessageManager;    // +0x60
};

#pragma pack(push, 1)
// Naming (NF480 gen, 2026-11-28): callee-only rebind of this row's calls to their PDB spellings (T1 tracker; the target
//   self rows' Leaf / both PDB name sets), through a bodiless declaration or the row's own model (no layout; rulings r2/r3, NF438 q1 friend):
//   0x00A01B50 ?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ (was ?GetPItem@CBaseIntelligentPointer@@QAEPAVCThing@@XZ)
class CBaseObject;
struct CBaseIntelligentPointer {
    void* __vftable;
    CThing* m_pItem;
    CBaseObject* GetPItem() const;                     // 0x00A01B50
};

class CAIBrain { public:
    unsigned char _pad[0x18];
    CThing* Creature;                       // +0x18
};

class CAIStateGroupBase { public:
    virtual ~CAIStateGroupBase();
    CAIBrain* PBrain;                       // +0x04
    unsigned char _pad[0xc];                // +0x08..+0x13
protected:
    CWorld& GetWorld() const;                    // 0x008FCFC0 ?GetWorld@CAIStateGroupBase@@IBEAAVCWorld@@XZ (Ego_r/FableWin, protected; agentNF16: was GetPWorld)
public:
};

struct CAIStateGroup_KidPlayHopscotch : CAIStateGroupBase {
    bool m_initiated;                       // +0x14
    CBaseIntelligentPointer m_pMarker;      // +0x15 CIntelligentPointer<CThing> (unaligned)
    unsigned char _pad1d[0x43];             // +0x1d
    long m_gamesStarted;                    // +0x60
protected:
    virtual void OnActivate();
};
#pragma pack(pop)

void CAIStateGroup_KidPlayHopscotch::OnActivate()
{
    ++m_gamesStarted;
    CThing* creature = PBrain->Creature;
    CThing* marker = reinterpret_cast<CThing*>(m_pMarker.GetPItem());
    CMessageEventManager* messages = GetWorld().m_pMessageManager;
    messages->AddMessage((EMessageEventType)(0x18), 9999999, *((C3DVector*)&marker->GetPos()), creature, reinterpret_cast<CThing*>(m_pMarker.GetPItem()), 0.0f, 0.0f, 0);
}