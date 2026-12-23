// Fable.exe (TLC, VC7.1) @ 0x007DCA70
// Leaf: ??_GCTCTavernGameCardBlackjack@@UAEPAXI@Z
// Name: FableWin.pdb and the class table (was ?CTCTavernGameCardBlackjack_scalar_deleting_destructor@@YIPAXPAUCTCTavernGameCardBlackjack@@HI@Z).
#define FABLE_RETAIL_CTCTAVERNGAME
#include "engine/card_sorting_types.h"
class CCharString; class CEnginePrimitivePrepareInfo; class CInputEvent; class CInputProcessTavernGame; class CPersistContext; class CProcessedInput; class CWideString;
class CTCTavernGameCardBlackjack : public CTCTavernGameCardBase {
public:
    CTCTavernGameCardBlackjack(CThing & a0) : CTCTavernGameCardBase(a0) { }          // scaffolding for the table
private:
public:
    virtual ~CTCTavernGameCardBlackjack();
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
private:
};

 CTCTavernGameCardBlackjack* Make_007dca70(CThing & a0) { return new CTCTavernGameCardBlackjack(a0); }          // scaffolding: writes the table and with it this function
