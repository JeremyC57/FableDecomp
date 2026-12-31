// CTCHeroPodium::FrameUpdate() -- when the hero steps onto the podium post the podium message event (and reset the crowd), when he leaves remove it
// Leaf: ?FrameUpdate@CTCHeroPodium@@UAEXXZ
// NF64 (round 7, q10639): CrowdOccupation (Ego_r.pdb vector<long>) moved from the local CLongVector to stlport/fable_containers.h
//   std::vector<long>; resize and clear kept out of line (FABLE_RETAIL_STLP_VECTOR_RESIZE_OUTOFLINE / _CLEAR_OUTOFLINE) bind
//   ?resize@?$vector@JV?$allocator@J@std@@@std@@QAEXIABJ@Z (0x004428F0) and ?clear@?$vector@JV?$allocator@J@std@@@std@@QAEXXZ (0x00485D1A).
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00771DE0, 225 bytes (+ int3 padding).
// Callees: CThing::GetPos() const @ 0x004C73D0 (x2), CTCBase::GetWorld() @ 0x00686A70 (x2), CWorld::
//          GetCurrentPlayer() @ 0x0049D9D0, CPlayer::PeekPControlledCreature() @ 0x00487DD0, CMessageEventManager::
//          FindMostRecentMessage<CMessageEventFilter_IsOfType>(const filter&) @ 0x004AB8B0, std::vector<long>::resize(n,
//          const long&) @ 0x004428F0, CMessageEventManager::AddMessage(...) @ 0x00687540, ::RemoveMessage(const
//          CMessageEvent*) @ 0x00493B5B, std::vector<long>::clear() @ 0x00485D1A (out of line;
//          manifest "SetStaticCast" is propagated); the podium radius constant 1.0f @ 0x0126A88C (its own .rdata
//          word, not the shared 1.0f pool entry).
// Shape: the podium thing is a named local spilled to the frame (it is pushed as AddMessage's source at the end);
// `dx*dx + dy*dy < radius` in one expression (the FPU top, dy, squared first) feeds a bool in bl; the message
// manager (world +0x60) is a named local in edi; the type-0x23 filter and the resize value share the frame word.
// Layout: retail CTCHeroPodium NumberOfCrowdOccupants +0x0C, CrowdOccupation +0x10 (as the landed
// OnInitialActivate 0x00771BD0); CWorld PMessageEventManager +0x60.
// Name fix (agentNF5 2026-11-10): CMessageEventManager::AddMessage 0x00687540 is ?AddMessage@CMessageEventManager@@QAEPAVCMessageEvent@@W4EMessageEventType@@KABVC3DVector@@PAVCThing@@2MMJ@Z (Ego_r.pdb / FableWin.pdb): EMessageEventType, a const C3DVector reference, CMessageEvent* result.
enum EMessageEventType;                            // MS forward enum (CMessageEventManager::AddMessage 0x00687540 takes it)
#include "engine/C3DVector.h"

extern const float g_podiumRadiusSquared_0126a88c;   // 0x0126A88C (1.0f)

#include "engine/CThing.h"
class CMessageEvent;
class CMessageEventFilter_IsOfType;
class CThingPlayerCreature : public CThing { };
class CPlayer { public:
    const CThingPlayerCreature* PeekPControlledCreature() const;                 // 0x00487DD0
};
class CMessageEvent;
class CMessageEventFilter_IsOfType { public:
    long Type;
    CMessageEventFilter_IsOfType(long type) : Type(type) {}
};
class CMessageEventManager { public:
       // 0x004AB8B0
    CMessageEvent* AddMessage(EMessageEventType type, unsigned long delay, const C3DVector& position, CThing* from, CThing* to, float value1, float value2, long data);   // 0x00687540
    void RemoveMessage(const CMessageEvent* message);   // 0x00493B5B
 public: template <class T0> CMessageEvent const* FindMostRecentMessage(CMessageEventFilter_IsOfType const&) const; public: };
class CWorld {
public:
    CPlayer const* PeekMyPlayer() const;   // 0x0049D9D0 (Ego_r.pdb ?PeekMyPlayer@CWorld@@QBEPBVCPlayer@@XZ)
private: public:
    unsigned char         _pad00[0x60];
    CMessageEventManager* PMessageEventManager;      // +0x60
};

#define FABLE_RETAIL_STLP_VECTOR_RESIZE_OUTOFLINE
#define FABLE_RETAIL_STLP_VECTOR_CLEAR_OUTOFLINE
#include "stlport/fable_containers.h"

class CTCBase { public:
    virtual ~CTCBase();
    CThing* ParentThing;                             // +0x04
    bool    ToBeRemoved;                             // +0x08
    bool    IsInGlobalUpdateTCs;                     // +0x09
protected:
    CWorld& GetWorld() const;   // 0x00686A70
};

class CTCHeroPodium : public CTCBase { public:
    long        NumberOfCrowdOccupants;              // +0x0C
    std::vector<long> CrowdOccupation;               // +0x10 (Ego_r.pdb std::vector<long>)
    virtual void FrameUpdate();
};

void CTCHeroPodium::FrameUpdate()
{
    CThing* podium = ParentThing;
    const C3DVector& podiumPos = podium->GetPos();
    const CThing* hero = ((CPlayer*)((CWorld*)&(GetWorld()))->PeekMyPlayer())->PeekPControlledCreature();
    if (hero) {
        const C3DVector& heroPos = hero->GetPos();
        float dx = podiumPos.X - heroPos.X;
        float dy = podiumPos.Y - heroPos.Y;
        bool onPodium = dx * dx + dy * dy < g_podiumRadiusSquared_0126a88c ? true : false;
        CMessageEventManager* messages = GetWorld().PMessageEventManager;
        CMessageEvent* message = ((CMessageEvent*)((CMessageEventManager*)messages)->FindMostRecentMessage<CMessageEventFilter_IsOfType>(CMessageEventFilter_IsOfType(0x23)));
        if (onPodium) {
            if (message == 0) {
                CrowdOccupation.resize(8, 0);
                NumberOfCrowdOccupants = 0;
                messages->AddMessage((EMessageEventType)(0x23), 0x249F0, podiumPos, podium, 0, 0.0f, 0.0f, 0);
            }
        } else if (message) {
            messages->RemoveMessage(message);
            CrowdOccupation.clear();
        }
    }
}