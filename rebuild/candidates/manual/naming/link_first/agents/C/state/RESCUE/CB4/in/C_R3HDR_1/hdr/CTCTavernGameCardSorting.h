#ifndef FABLE_ENGINE_CTCTAVERNGAMECARDSORTING_H
#define FABLE_ENGINE_CTCTAVERNGAMECARDSORTING_H
// CTCTavernGameCardSorting (rows 0x007D5AD0 / 0x007D5F10): the card-sorting game (RTTI vtable 0x0126F5B4). Layout: members, order and
// spelling from Ego_r.pdb (struct_layouts_egor.tsv), at retail = PDB - 0x20 (the card base is 0x318 in retail): TimeLimitNumRoundsToWin
// +0x318, TimeLimitBestNumRounds +0x31C. Names of the constructor and the overrides: Ego_r.pdb and FableWin.pdb; slots read from the table. The base's own overrides need FABLE_RETAIL_CTCTAVERNGAMECARDBASE_CTOR,
// _ENTERGAME, _NEWROUND, _ENDROUND and _QUITMIDGAME. Declarations only.
#include <stddef.h>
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
    long                TimeLimitNumRoundsToWin;                         // +0x318
    long                TimeLimitBestNumRounds;                          // +0x31c
};
FABLE_STATIC_ASSERT_AT(1, offsetof(CTCTavernGameCardSorting, TimeLimitNumRoundsToWin) == 0x318);
#endif
