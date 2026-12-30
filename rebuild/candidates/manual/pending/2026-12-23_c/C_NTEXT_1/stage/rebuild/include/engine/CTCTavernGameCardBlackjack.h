#ifndef FABLE_ENGINE_CTCTAVERNGAMECARDBLACKJACK_H
#define FABLE_ENGINE_CTCTAVERNGAMECARDBLACKJACK_H
// CTCTavernGameCardBlackjack (agentC40, row 0x007DB2E0 NewRound): the blackjack card game (vtable 0x0126F8F4; slot 32 NewRound
// 0x007DB2E0 at 0x0126F974). Members: Ego_r.pdb names and order (936 bytes there) at retail = PDB - 0x20 (the card base is 0x318 in
// retail), as the landed destructor 0x007DCA90 models them: DealersCards +0x318, PlayersCards +0x324 (0x007DB304), Bets +0x330,
// CurrentPackCardIndex +0x35C (0x007DB361), HasPlayerSplit +0x368, Doubled +0x374 (0x007DB59F). Overrides: Ego_r.pdb names.
// Declarations only.
#include <stddef.h>
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/CTCTavernGameCardBase.h"
enum EBlackjackWinStates;                                                // MS forward enum (Ego_r.pdb member type; values not needed here)
class CTCTavernGameCardBlackjack : public CTCTavernGameCardBase {
public:
#ifdef FABLE_RETAIL_CTCTAVERNGAMECARDBLACKJACK_UPDATEHIGHLIGHTEDCARD
    // Opt-in (row 0x007DA0A0): ?UpdateHighlightedCard@CTCTavernGameCardBlackjack@@UAEXXZ, the slot-61 override (vftable 0x0126F8F4).
    // Both PDBs list it; declaration only, no layout change.
    virtual void UpdateHighlightedCard();                                // 61 0x007DA0A0
#endif
#ifdef FABLE_RETAIL_CTCTAVERNGAMECARDBLACKJACK_ALLOC
    // Opt-in (row 0x004D5AAA): all three PDBs, public static. Declaration only: no layout change.
    static CTCBase* FABLE_FASTCALL Alloc(CThing&);                       // 0x004D5AAA
#endif
#ifdef FABLE_RETAIL_BLACKJACK_DEAL_PASS23
    // Both original PDBs and original0275a3d0 call graph; native007da760/007daef0.
    C3DVector GetPosition(long,long);
    void DealCard();
    // Both PDB constructor/override records; declarations support true class lifetime.
    CTCTavernGameCardBlackjack(CThing&);
    virtual CCharString GetClassTypeName() const;
    virtual CWideString GetBestScore();
    virtual CWideString GetCurrentScore();
    virtual CWideString GetRequiredScore();
#endif
#if defined(FABLE_RETAIL_BLACKJACK_SPLIT_PASS32) && !defined(FABLE_RETAIL_CTCTAVERNGAMECARDBLACKJACK_CARDSMAINGAME)
    // Slots and signatures from the stock CardsMainGame declaration and both blackjack PDB records.
    virtual void CardsMainGame();
    void Split();
#endif
#ifdef FABLE_RETAIL_BLACKJACK_DEALCARDS_PASS26
    virtual void DealCards();
#endif
    virtual void NewRound();                                             // 32 0x007DB2E0
#ifdef FABLE_RETAIL_CTCTAVERNGAMECARDBLACKJACK_OVERRIDES
    // Retail opt-in (account C, 2026-12-27, row 0x007DB280, the constructor, whose object writes the class table 0x0126F8F4): the overrides that no other switch
    // declares. Names and access: Ego_r.pdb, FableWin.pdb. No new slot, no layout change. Declarations only.
    virtual void OnSerialise(CPersistContext&, bool);                    //  1 0x007DAA60
    virtual void FrameUpdate();                                          //  9 0x007DA360
    virtual void ProcessInput(const CInputEvent&, CProcessedInput&, CInputProcessTavernGame*);   // 28 0x007DA010
    virtual void EnterGame();                                            // 29 0x007DA020
    virtual void LeaveGame();                                            // 30 0x007DAAA0
    virtual void NewGame();                                              // 31 0x007DA050
    virtual void EndRound();                                             // 33 0x007DAAE0
    virtual bool UpdateValues();                                         // 40 0x007DAB60
    virtual CWideString GetWinPhrase();                                  // 42 0x007DA3A0
    virtual CWideString GetAdditionalInfo();                             // 46 0x007DA0E0
    virtual void DrawBetAndMoney(const CEnginePrimitivePrepareInfo&, float, float, float, float, float, float);   // 50 0x007DA110
    virtual void CardsMoving();                                          // 52 0x007DA070
    virtual void CardsFinishedMoving();                                  // 53 0x007DA120
    virtual long GetCardOrder();                                         // 57 0x007DA080
    virtual bool SelectCard();                                           // 59 0x007DA090
#endif
#ifdef FABLE_RETAIL_CTCTAVERNGAMECARDBLACKJACK_TURNPLAYERCARDS
    // NF159 opt-in (q4271 / q4273, row 0x007DA290): Ego_r.pdb 0x007D7350 / FableWin.pdb 0x0275B760
    // ?TurnPlayerCards@CTCTavernGameCardBlackjack@@QAEXXZ (public, non-virtual). Declaration only.
    void TurnPlayerCards();                                              // 0x007DA290
#endif
#ifdef FABLE_RETAIL_CTCTAVERNGAMECARDBLACKJACK_REORDERCARDS
    // NF159 opt-in (q4273, row 0x007DA810): Ego_r.pdb 0x007D7220 / FableWin.pdb 0x0275AEB0
    // ?ReorderCards@CTCTavernGameCardBlackjack@@QAEXXZ (public, non-virtual). Declaration only.
    void ReorderCards();                                                 // 0x007DA810
#endif
#ifdef FABLE_RETAIL_CTCTAVERNGAMECARDBLACKJACK_CARDSMAINGAME
    // Retail opt-in (agentC42, row 0x007DB6A0 CardsMainGame): the slot-56 override and the members it uses (Ego_r.pdb / FableWin.pdb
    // names; addresses = the landed rows / reloc bindings). HasGoneBust (landed 0x007DA8B0) and CardsFaceDown
    // (?CardsFaceDown@CTCTavernGameCardBlackjack@@QAE_NXZ, no retail out-of-line copy) are defined by the row's TU text.
    virtual void CardsMainGame();                                        // 56 0x007DB6A0
    void Split();                                                        // 0x007DB5C0
    void DealCard();                                                     // 0x007DAEF0
    bool CanSplit();                                                     // 0x007DA1A0
    long GetHandValue(std::vector<CCard*>* cards, bool includeFaceDown); // 0x007DA230
    bool HasPlayerWonHand();                                             // 0x007DA900
    bool HasPlayerDrawnHand();                                           // 0x007DA9B0
    bool HasGoneBust();                                                  // 0x007DA8B0
    bool CardsFaceDown();
#endif
#ifdef FABLE_RETAIL_CTCTAVERNGAMECARDBLACKJACK_SCORETEXT
    // e01 opt-in (rows 0x007DA400 / 0x007DA520 / 0x007DA640): the slot-44 / 45 / 47 overrides (Ego_r.pdb / FableWin.pdb
    // ?GetCurrentScore / ?GetRequiredScore / ?GetBet@CTCTavernGameCardBlackjack@@UAE?AVCWideString@@XZ; Ego_d blackjack TU order) and
    // GetHandValue 0x007DA230 (landed) when CARDSMAINGAME does not declare it. Declarations only: no layout change.
#ifndef FABLE_RETAIL_BLACKJACK_DEAL_PASS23
    virtual CWideString GetCurrentScore();                               // 44 0x007DA400
    virtual CWideString GetRequiredScore();                              // 45 0x007DA520
#endif
    virtual CWideString GetBet();                                        // 47 0x007DA640
#ifndef FABLE_RETAIL_CTCTAVERNGAMECARDBLACKJACK_CARDSMAINGAME
    long GetHandValue(std::vector<CCard*>* cards, bool includeFaceDown); // 0x007DA230
#endif
#endif
    std::vector<CCard*>               DealersCards;                      // +0x318
    std::vector<std::vector<CCard*> > PlayersCards;                      // +0x324
    std::vector<long>                 Bets;                              // +0x330
    std::vector<CCard*>*              CurrentPlayerCards;                // +0x33c
    std::vector<CCard*>*              CurrentDealingCards;               // +0x340
    CCard*                            NewlyDealtCard;                    // +0x344
    float                             MostMoneyWon;                      // +0x348
    float                             MoneyWonThisSitting;               // +0x34c
    long                              Answer;                            // +0x350
    long                              CurrentPlayerCardsIndex;           // +0x354
    long                              CurrentDealingCardsIndex;          // +0x358
    long                              CurrentPackCardIndex;              // +0x35c
    float                             CurrentBet;                        // +0x360
    EBlackjackWinStates               WinState;                          // +0x364
    bool                              HasPlayerSplit;                    // +0x368
    bool                              HasPlayerFinishedRound;            // +0x369
    bool                              HasDealerStartedTakingCards;       // +0x36a
    long                              AmountWonThisRound;                // +0x36c
    long                              NumHandsWonThisRound;              // +0x370
    bool                              Doubled;                           // +0x374
};
FABLE_STATIC_ASSERT_AT(37, offsetof(CTCTavernGameCardBlackjack, DealersCards) == 0x318);
FABLE_STATIC_ASSERT_AT(38, offsetof(CTCTavernGameCardBlackjack, CurrentPackCardIndex) == 0x35c);
FABLE_STATIC_ASSERT_AT(39, offsetof(CTCTavernGameCardBlackjack, Doubled) == 0x374);
FABLE_STATIC_ASSERT_AT(40, sizeof(CTCTavernGameCardBlackjack) == 0x378);
#if defined(FABLE_RETAIL_CTCTAVERNGAMECARDBLACKJACK_GETHANDVALUE_INLINE) && (defined(FABLE_RETAIL_CTCTAVERNGAMECARDBLACKJACK_CARDSMAINGAME) || defined(FABLE_RETAIL_CTCTAVERNGAMECARDBLACKJACK_SCORETEXT))
// NF94 opt-in (round 8, q11252 rows 0x007DA230 / 0x007DA900): the body of Ego_r.pdb + FableWin.pdb
// ?GetHandValue@CTCTavernGameCardBlackjack@@QAEJPAV?$vector@PAVCCard@@V?$allocator@PAVCCard@@@std@@@std@@_N@Z (out of line at 0x007DA230, 84 bytes),
// inline: retail's HasPlayerWonHand 0x007DA900 expands the first call (the dealer's hand, includeFaceDown folded) and calls 0x007DA230 for the
// second, which the landed 0x007DA900 reproduced with an in-class body. The owner row 0x007DA230 takes its address (nf86 / nf88 scaffolding) so
// VC7.1 emits it there as a pick-any COMDAT; one definition. Needs the CARDSMAINGAME or SCORETEXT declaration.
inline long CTCTavernGameCardBlackjack::GetHandValue(std::vector<CCard*>* cards, bool includeFaceDown)
{
    long total = 0;
    long aces = 0;
    for (std::vector<CCard*>::iterator it = cards->begin(); it != cards->end(); ++it) {
        if (includeFaceDown || (*it)->Turning || !(*it)->FaceDown) {
            long value = (*it)->Value;
            if (value == 11)
                ++aces;
            total += value;
        }
    }
    while (total > 21 && aces > 0) {
        total -= 10;
        --aces;
    }
    return total;
}
#endif
#endif
