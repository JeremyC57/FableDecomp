// Leaf: ?Transfer@CMessageEventDef@@UAEXAAVCPersistContext@@@Z
// PLAN5 agent A (2026-12-17, P4A_TR1; coordinator ruling on the Transfer<>() unit): the CPersistContext calls bind the one-argument template
//   spelling ??$Transfer@T@CPersistContext@@QAEXAAT@Z of their targets (was: ?TransferB_00455712@CPersistContext@@QAEXPAX@Z, ?TransferC@CPersistContext@@QAEXPAX@Z).
#pragma optimize("s",on)
enum EMessageEventType { };   // PLAN5 P4A_TR1: the Transfer<T> argument type
enum EReactionSpeechType { };   // PLAN5 P4A_TR1: the Transfer<T> argument type
class CPersistContext { public:
    template <class T> void Transfer(T& value);
    
    
};
class CMessageEventDef { public:
    char pad[0x38];
    int f3c;
    int MaxSeenRadius;
    int MaxHeardRadius;
    int Lifespan;
    int ReactionSpeechType;
    virtual void Transfer(class CPersistContext&);
};

void CMessageEventDef::Transfer(class CPersistContext& ctx)
{
    CMessageEventDef* message = this;
    ctx.Transfer(*(long*)(&message->f3c));
    ctx.Transfer(*(long*)(&message->MaxSeenRadius));
    ctx.Transfer(*(long*)(&message->MaxHeardRadius));
    ctx.Transfer(*(EMessageEventType*)(&message->ReactionSpeechType));
    ctx.Transfer(*(EReactionSpeechType*)(&message->Lifespan));
}
// Flatten route (flatten_pilot v4, NF324): CMessageEventDef_Transfer -> CMessageEventDef::Transfer, the RTTI-placed PDB member; class model: the row's local class model.
