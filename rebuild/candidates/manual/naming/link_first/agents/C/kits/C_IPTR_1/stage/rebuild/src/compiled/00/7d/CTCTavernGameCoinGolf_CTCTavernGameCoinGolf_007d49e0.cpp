// CTCTavernGameCoinGolf::CTCTavernGameCoinGolf(CThing& owner) -- constructor: tavern-game ctor, the inlined coin-base members (coin vector, held coin, arrow) zeroed, own vtable, target round = the def's last prize score
// Leaf: ??0CTCTavernGameCoinGolf@@QAE@AAVCThing@@@Z
// Naming (NF455, r454b): the constructor takes `CThing&`, ??0CTCTavernGameCoinGolf@@QAE@AAVCThing@@@Z as both PDB name sets spell it (was ??0CTCTavernGameCoinGolf@@QAE@PAVCThing@@@Z); a reference passes the same pointer, so the object is unchanged.
// Retail: Fable.exe @ 0x007D49E0, 122 bytes (`ret 4`). Vtable store 0x0126F49C = CTCTavernGameCoinGolf (rtti-vtables.tsv);
//         byte-identical to the CTCTavernGameShoveHaPenny ctor 0x007D09C0 apart from the vtable.
// Callees: CTCTavernGame::CTCTavernGame(CThing&) 0x005EC8A0; CTCTavernGame::GetDef(CDefPointer*) 0x005EA000;
//          _ftol 0x00BFEA70; the def's virtual slot 1 when its count reaches 0.
// Layout: retail CTCTavernGameCoinBase = Ego_r.pdb minus 0x18: Arrow +0xf0, Coins (12-byte vector) +0xfc, Held +0x108;
//         CTCTavernGame::TargetRound +0x9c (PDB +0xb8). Def: PrizeScores (8-byte {Score, Mult}) end pointer +0x178.
// Shape: the coin-base constructor is inline and stores no vtable of its own (`__declspec(novtable)` would be the
//        source-level reason; VC7.1 keeps a base vtable store otherwise) -- its zero words precede the derived vtable
//        store, Held in the init list and Arrow as a body assignment (retail stores Arrow after Held); the def pointer is released by the CDefPointer dtor's inline ReleaseTemporary() without a null test.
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

class Coin { public: unsigned char _data[0x3c]; };

class CTCTavernGame : public CTCBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual ~CTCTavernGame();                  // 0x005EDA50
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
    CTCTavernGame(CThing& owner);              // 0x005EC8A0
    void GetDef(CDefPointer<const CTavernGameDef>* out);   // 0x005EA000
    unsigned char _pad_0x04[0x90];
    long          TargetRound;                 // +0x9c
    unsigned char _pad_0xa0[0x50];
};

struct __declspec(novtable) CTCTavernGameCoinBase : CTCTavernGame {
public:
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual void OnInitialActivate();
    virtual void EnterGame();
    virtual void LeaveGame();
    virtual void NewGame();
    virtual void NewRound();
    virtual void EndRound();

    CThingObject*       Arrow;                 // +0xf0
    CThingObject*       Arrow1;                // +0xf4
    CThingObject*       Arrow2;                // +0xf8
    CRetailVector<Coin> Coins;                 // +0xfc
    Coin*               Held;                  // +0x108
    virtual ~CTCTavernGameCoinBase();          // 0x007D1AA0, compiler-generated in retail; declared only
    CTCTavernGameCoinBase(CThing& owner) : CTCTavernGame(owner), Held(0) { Arrow = 0; }
};

class CTCTavernGameCoinGolf : public CTCTavernGameCoinBase {
public:
    virtual CCharString GetClassTypeName() const;
    virtual void OnInitialActivate();
    virtual void FrameUpdate();
    virtual void DrawPreparePrimitivesForRendering(const CEnginePrimitivePrepareInfo &);
    virtual void ProcessInput(const CInputEvent &, CProcessedInput &, CInputProcessTavernGame *);
    virtual void EnterGame();
    virtual void LeaveGame();
    virtual void NewGame();
    virtual void NewRound();
    virtual void EndRound();
    virtual bool UpdateValues();
    virtual void QuitMidGame();
    virtual CWideString GetBestScore();
    virtual CWideString GetCurrentScore();
    virtual CWideString GetRequiredScore();
    virtual CWideString GetAdditionalInfo();
 public:
    CTCTavernGameCoinGolf(CThing& owner);
};

CTCTavernGameCoinGolf::CTCTavernGameCoinGolf(CThing& owner)
    : CTCTavernGameCoinBase(owner)
{
    CDefPointer<const CTavernGameDef> def;
    GetDef(&def);
    TargetRound = (long)(def->PrizeScoresEnd - 1)->Score;
}