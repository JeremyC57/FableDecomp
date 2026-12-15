// CCreatureAction_OpenChest::OnFollowUpActionFailedToAdd() -- post the "chest opened" message (type 72, radius 30, at the origin) to the world's message manager
// Leaf: ?OnFollowUpActionFailedToAdd@CCreatureAction_OpenChest@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00842BC0, length 61 bytes.
// Callees: CCreatureActionBase::GetWorld @ 0x00692940 (thiscall on the unchanged ecx), CMessageEventManager::AddMessage @ 0x00687540 on the world's manager at +0x60 (result dropped).
// Shape: a 12-byte frame for the zero vector built by its inline constructor; the message's eight arguments pushed right to left; no base call.
// Name fix (agentNF5 2026-11-10): CMessageEventManager::AddMessage 0x00687540 is ?AddMessage@CMessageEventManager@@QAEPAVCMessageEvent@@W4EMessageEventType@@KABVC3DVector@@PAVCThing@@2MMJ@Z (Ego_r.pdb / FableWin.pdb): EMessageEventType, a const C3DVector reference, CMessageEvent* result.
// agentNF164 (q5102): CCreatureActionBase::GetWorld 0x00692940 takes its PDB spelling ?GetWorld@CCreatureActionBase@@IAEAAVCWorld@@XZ (Ego_r.pdb +
//   FableWin.pdb protected, CWorld& return; engine/CCreatureActionBase.h FABLE_RETAIL_CCREATUREACTIONBASE_ACCESSORS), respelled in place on this
//   row's local CCreatureActionBase (was ?GetWorld@CCreatureActionBase@@QAEPAVCWorld@@XZ).
enum EMessageEventType;                            // MS forward enum (CMessageEventManager::AddMessage 0x00687540 takes it)
class CMessageEvent;
class CThing;
class C3DVector { public:
    float x, y, z;
    C3DVector() : x(0), y(0), z(0) { }
};
class CMessageEventManager { public:
    CMessageEvent* AddMessage(EMessageEventType type, unsigned long distance, const C3DVector& pos, CThing* source, CThing* extra, float a, float b, long c);   // 0x00687540 (landed naming, 0x00941550)
};
class CWorld { public:
    unsigned char _pad[0x60];
    CMessageEventManager* m_pMessages;      // +0x60
};

class CCreatureActionBase { public:
    virtual void v00();
protected:
    CWorld& GetWorld();                      // 0x00692940 (Ego_r / FableWin protected IAE; NF164 q5102)
public:
};
class CCreatureAction_OpenChest : public CCreatureActionBase { public:
    virtual void OnFollowUpActionFailedToAdd();   // virtual: RTTI slot of this class's vftable, Ego_r ?OnFollowUpActionFailedToAdd@CCreatureAction_OpenChest@@UAEXXZ (plan 3 kit S2_01)
};

void CCreatureAction_OpenChest::OnFollowUpActionFailedToAdd()
{
    C3DVector origin;
    CWorld* world = &GetWorld();              // named: retail fetches the world before pushing the arguments
    world->m_pMessages->AddMessage((EMessageEventType)(72), 30, origin, 0, 0, 0.0f, 0.0f, 0);
}