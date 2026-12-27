#ifndef FABLE_ENGINE_CTCTAVERNGAMECARDSORTING_H
#define FABLE_ENGINE_CTCTAVERNGAMECARDSORTING_H
// CTCTavernGameCardSorting (account C, 2026-12-27, row 0x007D5AD0, whose object writes the class table 0x0126F5B4, 62 slots): the card game against the clock, on the
// engine header of its base. Members and names: Ego_r.pdb, FableWin.pdb; retail offsets +0x318 / +0x31C (constructor 0x007D5AD0). The overrides stand at the slots of the
// table; no new slot. The includer sets the CTCTAVERNGAMECARDBASE switches of engine/CTCTavernGameCardBase.h that its table needs. Declarations only.
// engine/card_sorting_types.h is the older view of this class, on a CTCTavernGameCardBase of its own; a file includes one of the two, never both.
#include "rebuild_abi.h"
#include "engine/CTCTavernGameCardBase.h"
class CTCTavernGameCardSorting : public CTCTavernGameCardBase {
public:
    CTCTavernGameCardSorting(CThing&);                                   // 0x007D5AD0
    virtual void OnSerialise(CPersistContext&, bool);                    //  1 0x007D56D0
    virtual CCharString GetClassTypeName() const;                        // 22 0x007D5EF0
    virtual void EnterGame();                                            // 29 0x007D4E30
    virtual void LeaveGame();                                            // 30 0x007D4DE0
    virtual void NewGame();                                              // 31 0x007D4ED0
    virtual void NewRound();                                             // 32 0x007D5A00
    virtual void EndRound();                                             // 33 0x007D4F40
    virtual bool UpdateValues();                                         // 40 0x007D5730
    virtual CWideString GetBestScore();                                  // 43 0x007D5290
    virtual CWideString GetCurrentScore();                               // 44 0x007D53A0
    virtual CWideString GetRequiredScore();                              // 45 0x007D5450
    virtual CWideString GetAdditionalInfo();                             // 46 0x007D5560
    virtual void CardsMainGame();                                        // 56 0x007D5070
    virtual long GetCardOrder();                                         // 57 0x007D4E10
    virtual bool SelectCard();                                           // 59 0x007D5890
private:
    long TimeLimitNumRoundsToWin;                                        // +0x318
    long TimeLimitBestNumRounds;                                         // +0x31C
};
FABLE_STATIC_ASSERT(sizeof(CTCTavernGameCardSorting) == 0x320);
#endif
