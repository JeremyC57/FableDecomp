// CTCTavernGame::CTCTavernGame(CThing& thing) -- the tavern-game component: CTCBase(thing), empty UI-component and primitive-handle vectors, null fonts and game master, cleared target and bet timers, five-slot bet / money / winnings handle vectors
// Leaf: ??0CTCTavernGame@@QAE@AAVCThing@@@Z
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005EC8A0, 217 bytes (`ret 4`); stores vtable 0x012560BC (CTCTavernGame,
// rtti-vtables.tsv). Ego_r.pdb (and FableWin.pdb) `??0CTCTavernGame@@QAE@AAVCThing@@@Z` takes a CThing&;
// since 2026-12-23 this row and its four callers carry that spelling (they wrote CThing* before; the code is the same).
// Callees: CTCBase::CTCBase(CThing&) 0x00686800 (Ego_r.pdb spelling; 92 landed callers write CThing*); CBaseIntelligentPointer::CBaseIntelligentPointer() 0x00A01B10 (then the
//          CIntelligentPointer<CThingAICreature> vtable 0x0123E7E0); vector<CEnginePrimitiveHandle>::Resize(long)
//          0x00443F90 (x3, five handles each). Data: the 0.0 double pool constant 0x0122ED70.
// Layout (retail; engine/CTCTavernGame.h carries Ego_r.pdb offsets -- every STLport vector is 12 bytes here and the
//         double realigns -- so a local model): UIComponents +0x0c, LastRenderTime +0x18, Handles +0x44, BoxHandles
//         +0x50, BetHandles +0x5c, MoneyHandles +0x68, WinningsHandles +0x74, PScoreFont/PTargetFont/PStatsFont
//         +0x80/+0x88/+0x90, TargetTime +0x98, TargetRound +0x9c, PGameMaster +0xd0, FrameBetWasLastChanged +0xdc,
//         FrameBetChangeStarted +0xe0, HasPrizeBeenGiven +0xe9; the class is 0xf0 bytes (8-aligned by the double).
// Shape: the vectors (STLport _Vector_base + _STLP_alloc_proxy model), the double, the counted pointers and the
//        intelligent pointer are the initialiser list (one shared zero register; the 0.0 load hoisted above the vtable
//        store); the five scalar clears and the three Resize calls are the constructor body, in source order (the
//        vector addresses of the first two Resize calls are formed early in edi/ebp).
// Naming (NF160, 2026-11-20, q6213): the local CHandleVector stand-in replaced by the shared STLport 4.6 std::vector<CEnginePrimitiveHandle>
//   (stlport/fable_containers.h, FABLE_RETAIL_STLP_VECTOR_RESIZE_ONE_DECL; the landed 0x0064E1E4 / 0x0064ED06 recipe), so its Resize call binds
//   0x00443F90 as ?resize@?$vector@VCEnginePrimitiveHandle@@V?$allocator@VCEnginePrimitiveHandle@@@std@@@std@@QAEXI@Z (STLport one-argument
//   resize; the self row and 29 landed callers bind it).
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_ONE_DECL
#include "stlport/fable_containers.h"
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#include "engine/CEnginePrimitiveHandle.h"
class CThing;
class CThingAICreature;
class CFontBank;
#include "engine/CCountedPointer.h"
#include "engine/CTCBase.h"
class CEnginePrimitivePrepareInfo; class CInputEvent; class CInputProcessTavernGame; class CPersistContext; class CProcessedInput; class CWideString; enum ETCInterfaceType;
class CEnginePrimitiveHandle;
namespace NUISystem { class CComponent; }

template <class T> struct CAllocator {              // STLport allocator<T>: empty
    CAllocator() { }
};
template <class T> struct CAllocProxy : CAllocator<T> {    // STLport _STLP_alloc_proxy<T*, T, allocator<T> >
    T* m_data;
    CAllocProxy(const CAllocator<T>& alloc, T* p) : CAllocator<T>(alloc), m_data(p) { }
};
template <class T> struct CVectorBase {             // STLport _Vector_base<T, allocator<T> >
    T*             _M_start;
    T*             _M_finish;
    CAllocProxy<T> _M_end_of_storage;
    CVectorBase(const CAllocator<T>& alloc) : _M_start(0), _M_finish(0), _M_end_of_storage(alloc, 0) { }
};
template <class T> struct CVector : CVectorBase<T> {   // STLport vector<T> (12 bytes)
    CVector() : CVectorBase<T>(CAllocator<T>()) { }
};


class CBaseObject;
class CBaseObjectPointer;
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_TRESPASSER_CREATURE_POINTER_OWNER_PASS32   // ??_GCIntelligentPointer<CThingAICreature> 0x004D6931 is the size body
#include "engine/CIntelligentPointer.h"


typedef void (__cdecl* TTavernGameFunc)();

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
 public:                    // vtable 0x012560BC
    CVector<NUISystem::CComponent*> UIComponents;   // +0x0c
    double        LastRenderTime;                   // +0x18
    bool          IsBeingPlayed;                    // +0x20
    bool          GameWon;                          // +0x21
    long          NumRounds;                        // +0x24
    bool          GameFinished;                     // +0x28
    bool          GameInSession;                    // +0x29
    float         Score;                            // +0x2c
    float         Target;                           // +0x30
    long          BaseBet;                          // +0x34
    long          LastBet;                          // +0x38
    long          TotalWinnings;                    // +0x3c
    long          CurrentMoney;                     // +0x40
    std::vector<CEnginePrimitiveHandle> Handles;                          // +0x44
    std::vector<CEnginePrimitiveHandle> BoxHandles;                       // +0x50
    std::vector<CEnginePrimitiveHandle> BetHandles;                       // +0x5c
    std::vector<CEnginePrimitiveHandle> MoneyHandles;                     // +0x68
    std::vector<CEnginePrimitiveHandle> WinningsHandles;                  // +0x74
    CCountedPointer<CFontBank> PScoreFont;          // +0x80
    CCountedPointer<CFontBank> PTargetFont;         // +0x88
    CCountedPointer<CFontBank> PStatsFont;          // +0x90
    float         TargetTime;                       // +0x98
    long          TargetRound;                      // +0x9c
    bool          NewBestScore;                     // +0xa0
    bool          Draw;                             // +0xa1
    bool          GameStarted;                      // +0xa2
    long          NumConsecutiveRoundsWon;          // +0xa4
    long          YesState;                         // +0xa8 ETavernGameStates
    long          NoState;                          // +0xac
    long          AltState;                         // +0xb0
    TTavernGameFunc YesFunc;                        // +0xb4
    TTavernGameFunc NoFunc;                         // +0xb8
    TTavernGameFunc AltFunc;                        // +0xbc
    long          TavernGameState;                  // +0xc0
    long          PreviousTavernGameState;          // +0xc4
    long          NextTavernGameState;              // +0xc8
    float         StateTimer;                       // +0xcc
    CIntelligentPointer<CThingAICreature> PGameMaster;      // +0xd0
    bool          GamePlayed;                       // +0xd8
    long          FrameBetWasLastChanged;           // +0xdc
    long          FrameBetChangeStarted;            // +0xe0
    long          Mult;                             // +0xe4
    bool          BetIncreasing;                    // +0xe8
    bool          HasPrizeBeenGiven;                // +0xe9
    CTCTavernGame(CThing& thing);
};

CTCTavernGame::CTCTavernGame(CThing& thing)
    : CTCBase(thing)
    , LastRenderTime(0.0)
{
    TargetTime = 0;
    TargetRound = 0;
    HasPrizeBeenGiven = false;
    FrameBetWasLastChanged = 0;
    FrameBetChangeStarted = 0;
    BetHandles.resize(5);
    MoneyHandles.resize(5);
    WinningsHandles.resize(5);
}
