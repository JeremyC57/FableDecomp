// Leaf: ?Split@CTCTavernGameCardBlackjack@@QAEXXZ
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_STLP_PASS22_COPY_BACKWARD_FASTCALL
#define FABLE_RETAIL_STLP_ORIGINAL_COPY_TRIVIAL_BACKWARD_PASS22
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCTAVERNGAME
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_PACKED
#define FABLE_RETAIL_CRIGHTHANDEDSET
#define FABLE_RETAIL_BLACKJACK_SPLIT_PASS32
#define FABLE_RETAIL_CTCTAVERNGAMECARDBLACKJACK_REORDERCARDS
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CTCTavernGameCardBlackjack.h"

void CTCTavernGameCardBlackjack::Split()
{
    HasPlayerSplit = true;
    std::vector<std::vector<CCard*> >::iterator current_hand = PlayersCards.begin();
    std::vector<long>::iterator bet = Bets.begin();
    for (long i = 0; i < CurrentPlayerCardsIndex; ++i) {
        ++current_hand;
        ++bet;
    }
    PlayersCards.insert(current_hand, std::vector<CCard*>());
    CurrentPlayerCards = &PlayersCards[CurrentPlayerCardsIndex];
    std::vector<CCard*>& original_cards = PlayersCards[CurrentPlayerCardsIndex + 1];
    CurrentPlayerCards->push_back(original_cards[0]);
    original_cards.erase(original_cards.begin());
    CurrentMoney -= BaseBet;
    Bets.insert(bet, BaseBet);
    ReorderCards();
}
