// CTCQuestCard::CTCQuestCard(CThing* thing) -- CTCBase(thing), null quest-card def, flags cleared, FeatIndex -1, five empty strings, then the def is fetched from the thing's def and the gold/renown rewards copied
// Leaf: ??0CTCQuestCard@@QAE@PAVCThing@@@Z
// Retail: Fable.exe 0x007026A0, 114 bytes (`ret 4`). Vtable 0x01264C44 = CTCQuestCard (rtti-vtables slot 1 0x00702720).
// Callees: CTCBase::CTCBase(CThing*) @ 0x00686800, CCharString::CCharString() @ 0x0099E4B0 (x5),
// CDefClassBase::GetSubDef<CQuestCardDef>(CDefPointer<const CQuestCardDef>*) @ 0x00702930 (manifest label
// "GetSubDef<CAICreatureWillPowerIndicatorDef>" is a byte-twin propagation).
// Layout (engine/CTCQuestCard.h, PDB = retail): PDef +0x0C, Finished +0x10, Replayable +0x11, FeatIndex +0x14,
// QuestName/ObjectiveName/RegionName/TeleporterRegionName/ScriptQuestName +0x18..+0x28, GoldReward +0x2C,
// RenownReward +0x30; the parent thing's def pointer +0x70. CQuestCardDef: GoldReward +0x48, RenownReward +0x44.
// Shape: GetSubDef writes straight into the PDef member; the rewards are read back through PDef.Object.
class CThing;
class CCharString { public:
    void* PStringData;
    CCharString();                                  // 0x0099E4B0
};
class CDefPointeeBase { public:
    virtual void Destroy();
    long m_refCount;                                // +0x04
};
template <class T> class CDefPointer { public:
    const T* Object;
    CDefPointer() : Object(0) { }
    const T* operator->() const { return Object; }
};
class CQuestCardDef : public CDefPointeeBase { public:
    unsigned char _pad08[0x44 - 0x08];
    long RenownReward;                              // +0x44
    long GoldReward;                                // +0x48
};
// Naming (NF442 gen, 2026-11-25): callee-only rebind of this row's calls to their PDB spellings (T1 tracker; the target
//   self rows' Leaf / PDB name sets), through a bodiless declaration (no layout; rulings r2/r3):
//   0x00702930 ??$GetSubDef@VCQuestCardDef@@@CDefClassBase@@QBE_NPAV?$CDefPointer@$$CBVCQuestCardDef@@@@@Z (was ?GetSubDef@CDefClassBase@@QAE_NPAV?$CDefPointer@VCQuestCardDef@@@@@Z)
class CDefClassBase : public CDefPointeeBase { public:
    template <class T1> bool GetSubDef(CDefPointer<T1 const>*) const;   // 0x00702930
};
struct CThingR {
    unsigned char _pad00[0x70];
    CDefClassBase* PDef;                            // +0x70
};
class CTCBase { public:
    virtual void v00();
    CThingR* ParentThing;                           // +0x04
    bool ToBeRemoved;                               // +0x08
    bool IsInGlobalUpdateTCs;                       // +0x09
    CTCBase(CThing&);                         // 0x00686800
};
class CTCQuestCard : public CTCBase { public:                     // vtable 0x01264C44
    CDefPointer<CQuestCardDef> PDef;                // +0x0c
    bool Finished;                                  // +0x10
    bool Replayable;                                // +0x11
    long FeatIndex;                                 // +0x14
    CCharString QuestName;                          // +0x18
    CCharString ObjectiveName;                      // +0x1c
    CCharString RegionName;                         // +0x20
    CCharString TeleporterRegionName;               // +0x24
    CCharString ScriptQuestName;                    // +0x28
    long GoldReward;                                // +0x2c
    long RenownReward;                              // +0x30
    virtual void v00();
    CTCQuestCard(CThing* thing);
};

CTCQuestCard::CTCQuestCard(CThing* thing)
    : CTCBase(*(CThing*)thing)
    , Finished(false)
    , Replayable(false)
    , FeatIndex(-1)
{
    ParentThing->PDef->GetSubDef(reinterpret_cast<CDefPointer<CQuestCardDef const>*>(&PDef));
    GoldReward = PDef->GoldReward;
    RenownReward = PDef->RenownReward;
}