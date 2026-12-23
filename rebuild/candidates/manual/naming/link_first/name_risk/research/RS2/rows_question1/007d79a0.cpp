// Fable.exe (TLC, VC7.1) @ 0x007D79A0
// Leaf: ??_GCTCTavernGameCardPairs@@UAEPAXI@Z
// Name: FableWin.pdb and the class table (was ?CTCTavernGameCardPairs_scalar_deleting_destructor@@YIPAXPAUCTCTavernGameCardPairs@@HI@Z).
#define FABLE_RETAIL_CTCTAVERNGAME
#include "engine/card_sorting_types.h"
class CCharString; class CInputEvent; class CInputProcessTavernGame; class CPersistContext; class CProcessedInput; class CWideString;
class CTCTavernGameCardPairs : public CTCTavernGameCardBase {
public:
    CTCTavernGameCardPairs(CThing & a0) : CTCTavernGameCardBase(a0) { }          // scaffolding for the table
private:
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual CCharString GetClassTypeName() const;
    virtual void ProcessInput(const CInputEvent &, CProcessedInput &, CInputProcessTavernGame *);
    virtual void OnSerialise(CPersistContext &, bool);
    virtual void EnterGame();
    virtual void LeaveGame();
    virtual void CardsFinishedMoving();
    virtual void NewRound();
    virtual void EndRound();
    virtual bool UpdateValues();
    virtual void CardsMainGame();
    virtual long GetCardOrder();
    virtual void GetRandomCard(long &, long &, long, long);
    virtual bool SelectCard();
    virtual void ShuffleCards();
    virtual CWideString GetBestScore();
    virtual CWideString GetCurrentScore();
    virtual CWideString GetRequiredScore();
private:
};

 CTCTavernGameCardPairs* Make_007d79a0(CThing & a0) { return new CTCTavernGameCardPairs(a0); }          // scaffolding: writes the table and with it this function
