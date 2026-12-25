// CTCOracleMinigame::CTCOracleMinigame(CThing& thing) -- CTCBase(thing), level 1, stage 0, not yet won, an empty pending-input list, then fetch the oracle minigame sub-def
// Leaf: ??0CTCOracleMinigame@@QAE@AAVCThing@@@Z
// Naming (NF455, r454b): the constructor takes `CThing&`, ??0CTCOracleMinigame@@QAE@AAVCThing@@@Z as both PDB name sets spell it (was ??0CTCOracleMinigame@@QAE@PAVCThing@@@Z); a reference passes the same pointer, so the object is unchanged.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007E5F00, length 101 bytes (`ret 4`).
// Label correction: the manifest calls this CTCSummonableCreature::CTCSummonableCreature, but it stores vtable 0x012707B4 = CTCOracleMinigame
// (rtti-vtables.tsv) and touches offsets up to +0xE8 (PDB CTCSummonableCreature is 28 bytes; PDB CTCOracleMinigame 244 bytes fits).
// Callees: CTCBase::CTCBase(CThing*) @ 0x00686800, malloc @ 0x00BFEA0E (the list's 12-byte sentinel node),
// CDefClassBase::GetSubDef<COracleMinigameDef>(CDefPointer<const COracleMinigameDef>*) @ 0x007E6E00 (owner def +0x70; manifest instantiation
// "<CAICreatureWillPowerIndicatorDef>" is a byte twin).
// Layout (Ego_r.pdb CTCOracleMinigame, retail with the one-pointer STLport list): CurrentText +0x0C, Level +0x10, Stage +0x14, PostWaitStage
// +0x18 .. Output[32] +0x28, Success +0xA8, NextOutputFrame +0xAC, Symbols +0xB0, SymbolsFiring +0xC0, FramesFired +0xD0, InputsPending +0xE0
// (list<EOracleMinigameInput>, one sentinel pointer), SpeechMarker +0xE4 (PDB +0xEC), PDef +0xE8 (PDB +0xF0).
// Shape: init list in declaration order; the list ctor nulls the pointer, allocates and self-links the node, then stores it.
class CCharString; class CEnginePrimitivePrepareInfo; class CPersistContext; class CTCBase; class CTCParamsBase; enum ETCInterfaceType;
namespace NTCMessages { class CMessageBase; }
extern "C" void* __cdecl malloc(unsigned int size);   // 0x00BFEA0E
class CThing;
class COracleMinigameDef;
template<class T> class CDefPointer { public:
    T* Object;
    CDefPointer() : Object(0) { }
};
// Naming (NF442 gen, 2026-11-25): callee-only rebind of this row's calls to their PDB spellings (T1 tracker; the target
//   self rows' Leaf / PDB name sets), through a bodiless declaration (no layout; rulings r2/r3):
//   0x007E6E00 ??$GetSubDef@VCOracleMinigameDef@@@CDefClassBase@@QBE_NPAV?$CDefPointer@$$CBVCOracleMinigameDef@@@@@Z (was ?GetSubDef@CDefClassBase@@QBE_NPAV?$CDefPointer@$$CBVCOracleMinigameDef@@@@@Z)
class CDefClassBase { public:
    template <class T1> bool GetSubDef(CDefPointer<T1 const>*) const;   // 0x007E6E00
};
struct CThingDefHolder {
    unsigned char _pad00[0x70];
    CDefClassBase* PDef;                        // +0x70
};
struct CInputList {                             // STLport list<EOracleMinigameInput>: one sentinel pointer
    struct node { node* next; node* prev; long value; };
    node* head;
    CInputList() : head(0)
    {
        node* sentinel = (node*)malloc(sizeof(node));
        sentinel->next = sentinel;
        sentinel->prev = sentinel;
        head = sentinel;
    }
};
class CTCBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ~CTCBase();
protected:
    virtual void OnSerialise(CPersistContext &, bool);
public:
    virtual void OnRemove();
    virtual void ConstructFromParams(const CTCParamsBase &);
    virtual void OnCreate();
    virtual void InitialActivate();
    virtual void OnInitialActivate();
    virtual void RenderUpdate(float);
    virtual bool HasFrameUpdate() const;
    virtual void FrameUpdate();
    virtual void BulletTimeFrameUpdate();
    virtual void DrawPreparePrimitivesForRendering(const CEnginePrimitivePrepareInfo &);
    virtual void Copy(const CTCBase &);
    virtual void OnDie();
    virtual void OnKill();
    virtual void OnLevelUnload();
    virtual void OnSetInLimbo(bool);
    virtual bool Validate(CCharString &) const;
    virtual bool IsFreeForDeletion() const;
    virtual bool IsSerialiseCreatable() const;
    virtual bool IsSerialisableForHeroState() const;
    virtual ETCInterfaceType GetInterfaceType() const = 0;
    virtual CCharString GetClassTypeName() const = 0;
    virtual bool IsComponentSerialisable() const;
    virtual bool IsDriver() const;
    virtual bool IsCopyable() const;
    virtual void GlobalUpdate(bool);
    virtual void HandleMessage(const NTCMessages::CMessageBase &);
public:
    CThingDefHolder* ParentThing;               // +0x04
    bool ToBeRemoved;                           // +0x08
    bool IsInGlobalUpdateTCs;                   // +0x09
    CTCBase(CThing* thing);                     // 0x00686800
};
class CTCOracleMinigame : public CTCBase {   // vtable 0x012707B4
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual CCharString GetClassTypeName() const;
    virtual void FrameUpdate();
    virtual bool HasFrameUpdate() const;
public:
    unsigned long CurrentText;                  // +0x0c
    long  Level;                                // +0x10
    long  Stage;                                // +0x14 EOracleMinigameState
    long  PostWaitStage;                        // +0x18
    long  WaitTime;                             // +0x1c
    float TimeBetweenOutputs;                   // +0x20
    long  NumOutputsFired;                      // +0x24
    long  Output[32];                           // +0x28
    bool  Success;                              // +0xa8
    long  NextOutputFrame;                      // +0xac
    CThing* Symbols[4];                         // +0xb0
    long  SymbolsFiring[4];                     // +0xc0
    long  FramesFired[4];                       // +0xd0
    CInputList InputsPending;                   // +0xe0
    CThing* SpeechMarker;                       // +0xe4
    CDefPointer<const COracleMinigameDef> PDef; // +0xe8
    CTCOracleMinigame(CThing& thing);
    virtual ~CTCOracleMinigame();
};

CTCOracleMinigame::CTCOracleMinigame(CThing& thing)
    : CTCBase(&thing)
    , Level(1)
    , Stage(0)
    , Success(false)
{
    ParentThing->PDef->GetSubDef(&PDef);
}