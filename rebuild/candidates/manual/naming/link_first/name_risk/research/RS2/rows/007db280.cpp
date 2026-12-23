// CTCTavernGameCardBlackjack::CTCTavernGameCardBlackjack(CThing& owner) -- constructor: card-base constructor, own vtable, then three empty card vectors (+0x318, +0x324, +0x330)
// Leaf: ??0CTCTavernGameCardBlackjack@@QAE@AAVCThing@@@Z
// Retail: Fable.exe @ 0x007DB280, 81 bytes (`ret 4`; vtable 0x0126F8F4).
// Callees: CTCTavernGameCardBase::CTCTavernGameCardBase(owner) 0x008F1CD0.
// Shape: the vtable store comes BEFORE the nine register-zero stores, so the zeroed words are member
//        objects with inline constructors (GOTCHAS wave 24i): three 12-byte vectors {first, last,
//        end-of-storage}. Init-list scalars would be scheduled before the vtable store. +0x33C (the
//        hand being scored, see HasGoneBust 0x007DA8B0) is left uninitialised.
// Naming (NF198, 2026-11-20, q11993): the CTCTavernGameCard* constructors take the PDB CThing& (Ego_r.pdb + FableWin.pdb
//   ??0CTCTavernGameCardBase@@QAE@AAVCThing@@@Z 0x008F1CD0, ??0CTCTavernGameCardSorting@@QAE@AAVCThing@@@Z 0x007D5AD0,
//   ??0CTCTavernGameCardPairs@@QAE@AAVCThing@@@Z 0x007D7520, ??0CTCTavernGameCardBlackjack@@QAE@AAVCThing@@@Z 0x007DB280); respelled in place
//   on the row's local models as one family with the three Alloc factories 0x004D5A11 / 0x004D5A44 / 0x004D5AAA (were CThing*; same bytes).
#define FABLE_RETAIL_CTCTAVERNGAME
#include "engine/card_sorting_types.h"
class CCharString; class CEnginePrimitivePrepareInfo; class CInputEvent; class CInputProcessTavernGame; class CPersistContext; class CProcessedInput; class CWideString;
class CThing;
struct CTavernCard;

struct CCardVector {                    // retail 12-byte vector<CTavernCard*>
    CTavernCard** m_first;
    CTavernCard** m_last;
    CTavernCard** m_endOfStorage;
    CCardVector() : m_first(0), m_last(0), m_endOfStorage(0) {}
};


struct CTCTavernGameCardBlackjack : CTCTavernGameCardBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual CCharString GetClassTypeName() const;
    virtual void FrameUpdate();
    virtual void ProcessInput(const CInputEvent &, CProcessedInput &, CInputProcessTavernGame *);
    virtual void OnSerialise(CPersistContext &, bool);
    virtual void EnterGame();
    virtual void LeaveGame();
    virtual void DealCards();
    virtual void CardsMoving();
    virtual void CardsFinishedMoving();
    virtual void NewGame();
    virtual void NewRound();
    virtual void EndRound();
    virtual bool UpdateValues();
    virtual void CardsMainGame();
    virtual long GetCardOrder();
    virtual bool SelectCard();
    virtual void UpdateHighlightedCard();
    virtual CWideString GetWinPhrase();
    virtual CWideString GetBestScore();
    virtual CWideString GetCurrentScore();
    virtual CWideString GetRequiredScore();
    virtual CWideString GetAdditionalInfo();
    virtual CWideString GetBet();
    virtual void DrawBetAndMoney(const CEnginePrimitivePrepareInfo &, float, float, float, float, float, float);

    CCardVector m_playerCards;          // +0x318
    CCardVector m_dealerCards;          // +0x324
    CCardVector m_deck;                 // +0x330
    CCardVector* m_pCurrentHand;        // +0x33c
    CTCTavernGameCardBlackjack(CThing& owner);
};

CTCTavernGameCardBlackjack::CTCTavernGameCardBlackjack(CThing& owner)
    : CTCTavernGameCardBase(owner)
{
}