// CTCTavernGameSpotTheAddition::CTCTavernGameSpotTheAddition(CThing& owner) -- constructor: tavern-game ctor, own vtable, empty knick-knack vector, target time from the def's last prize score, pointer and its scale cleared
// Retail: Fable.exe @ 0x007D8DA0, 113 bytes (`ret 4`; vtable 0x0126F814 = CTCTavernGameSpotTheAddition per rtti-vtables.tsv).
// Callees: CTCTavernGame::CTCTavernGame(CThing*) 0x005EC8A0; CTCTavernGame::GetDef(CDefPointer*) 0x005EA000; the
//          def's virtual slot 1 when its count reaches 0.
// Layout: retail = Ego_r.pdb minus 0x18: Pointer +0x104, PointerScale +0x108, KnickKnacks (12-byte vector) +0x110;
//         CTCTavernGame::TargetTime +0x98 (PDB +0xb4). Def: PrizeScores (8-byte {Score, Mult}) end pointer +0x178.
// Shape: the vector is a member object (_Vector_base + _STLP_alloc_proxy model) zeroed after the vtable store; the two
//        scalars are body assignments after the def read, in retail store order; the release is the CDefPointer dtor's
//        inline ReleaseTemporary() without a null test (the shared edi zero replaces `test`).
// Naming (NF456, r454b): the constructor takes `CThing&`, ??0CTCTavernGameSpotTheAddition@@QAE@AAVCThing@@@Z as both PDB name sets spell it (was ??0CTCTavernGameSpotTheAddition@@QAE@PAVCThing@@@Z); a reference passes the same pointer, so the object is unchanged.
#define FABLE_RETAIL_CTCBASE
#include "engine/CTCBase.h"
class CCharString; class CEnginePrimitivePrepareInfo; class CInputEvent; class CInputProcessTavernGame; class CPersistContext; class CProcessedInput; class CWideString; enum ETCInterfaceType;
class CThing;
class CThingObject;

class CPrizeScoreDef { public: float Score; long Mult; };

struct CRefCounted {
    long m_count;
    void DecRef() { --m_count; }
    long GetRefCount() const { return m_count; }
};
struct CDefVirtual {
    virtual void v00();
    virtual void Destroy();                     // slot 1
};
class CTavernGameDef : public CDefVirtual, public CRefCounted { public:
    unsigned char _pad_0x08[0x16c];
    CPrizeScoreDef* PrizeScoresBegin;           // +0x174
    CPrizeScoreDef* PrizeScoresEnd;             // +0x178
    void ReleaseTemporary()
    {
        DecRef();
        if (GetRefCount() == 0)
            Destroy();
    }
};
template <class T> class CDefPointer;
template <> class CDefPointer<const CTavernGameDef> { public:   // agentNF19: the retail class template (Ego_r ?GetDef@CTCTavernGame@@QAEXPAV?$CDefPointer@$$CBVCTavernGameDef@@@@@Z)
    CTavernGameDef* Object;
    CDefPointer() : Object(0) {}
    ~CDefPointer() { Object->ReleaseTemporary(); }
    CTavernGameDef* operator->() const { return Object; }
};

template <class T> struct SRetailAllocProxy {   // STLport _STLP_alloc_proxy: the end-of-storage pointer
    T* _M_data;
    SRetailAllocProxy(T* data) : _M_data(data) {}
};
template <class T> struct CRetailVector {       // STLport vector (12 bytes)
    T* _M_start;
    T* _M_finish;
    SRetailAllocProxy<T> _M_end_of_storage;
    CRetailVector() : _M_start(0), _M_finish(0), _M_end_of_storage(0) {}
};

struct KnickKnack { unsigned char _data[0x10]; };

class CTCTavernGame : public CTCBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual void OnInitialActivate();
    virtual bool HasFrameUpdate() const;
    virtual void FrameUpdate();
    virtual void DrawPreparePrimitivesForRendering(const CEnginePrimitivePrepareInfo &);
    virtual void OnSerialise(CPersistContext &, bool);
    virtual void ProcessInput(const CInputEvent &, CProcessedInput &, CInputProcessTavernGame *);
    virtual void EnterGame();
    virtual void LeaveGame();
    virtual void NewGame();
    virtual void NewRound();
    virtual void EndRound();
    virtual void QuitMidGame();
    virtual void Greeting();
    virtual void Options();
    virtual void Instructions();
    virtual void Betting();
    virtual void ReactionAndPayout();
    virtual bool UpdateValues();
    virtual void Farewell();
    virtual CWideString GetWinPhrase();
    virtual CWideString GetBestScore() = 0;
    virtual CWideString GetCurrentScore() = 0;
    virtual CWideString GetRequiredScore() = 0;
    virtual CWideString GetAdditionalInfo();
    virtual CWideString GetBet();
    virtual CWideString GetPlayersMoney();
    virtual CWideString GetTotalWinnings();
    virtual void DrawBetAndMoney(const CEnginePrimitivePrepareInfo &, float, float, float, float, float, float);
 public:
    CTCTavernGame(CThing* owner);              // 0x005EC8A0
    void GetDef(CDefPointer<const CTavernGameDef>* out);   // 0x005EA000
    unsigned char _pad_0x04[0x8c];
    float         TargetTime;                  // +0x98
    unsigned char _pad_0x9c[0x54];
};

struct CTCTavernGameSpotTheAddition : CTCTavernGame {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual CCharString GetClassTypeName() const;
    virtual void ProcessInput(const CInputEvent &, CProcessedInput &, CInputProcessTavernGame *);
    virtual void FrameUpdate();
    virtual void OnInitialActivate();
    virtual void EnterGame();
    virtual void LeaveGame();
    virtual void DrawPreparePrimitivesForRendering(const CEnginePrimitivePrepareInfo &);
    virtual void NewGame();
    virtual void NewRound();
    virtual void EndRound();
    virtual bool UpdateValues();
    virtual void QuitMidGame();
    virtual CWideString GetBestScore();
    virtual CWideString GetCurrentScore();
    virtual CWideString GetRequiredScore();
    virtual CWideString GetAdditionalInfo();
    virtual CWideString GetWinPhrase();
    virtual void DrawBetAndMoney(const CEnginePrimitivePrepareInfo &, float, float, float, float, float, float);

    long          CurrentRound;                // +0xf0
    float         CurrentTime;                 // +0xf4
    CThing*       Cover;                       // +0xf8
    float         CoverTimer;                  // +0xfc
    bool          UpdatedKnickKnacks;          // +0x100
    CThingObject* Pointer;                     // +0x104
    float         PointerScale;                // +0x108
    float         DistFromObject;              // +0x10c
    CRetailVector<KnickKnack> KnickKnacks;     // +0x110
    CTCTavernGameSpotTheAddition(CThing& owner);
};

CTCTavernGameSpotTheAddition::CTCTavernGameSpotTheAddition(CThing& owner)
    : CTCTavernGame(&owner)
{
    CDefPointer<const CTavernGameDef> def;
    GetDef(&def);
    TargetTime = (def->PrizeScoresEnd - 1)->Score;
    PointerScale = 0.0f;
    Pointer = 0;
}