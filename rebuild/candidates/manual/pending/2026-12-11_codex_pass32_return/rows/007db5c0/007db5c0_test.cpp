// Self-contained fixture using actual shared classes and normal object lifetimes.
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#ifndef _MSC_VER
#define __fastcall
#define __cdecl
#define __stdcall
#define __int64 long long
#define __declspec(x)
#define FABLE_PORTABLE
#include <strings.h>
#define _stricmp strcasecmp
enum EBlackjackWinStates {};
enum ECardGameType {};
#endif
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_STLP_PASS22_COPY_BACKWARD_FASTCALL
#define FABLE_RETAIL_STLP_ORIGINAL_COPY_TRIVIAL_BACKWARD_PASS22
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_STLP_VECTOR_C
#include "engine/ETCInterfaceType.h"
#define FABLE_RETAIL_PASS23_HOST_TEST_ABI
#define FABLE_RETAIL_STLP_HOST_TAGS_PASS23
#define FABLE_RETAIL_DEF_CLASS_BASE_CTOR_DECL
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define private public
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCTAVERNGAME
#define FABLE_RETAIL_CTCTAVERNGAME_GETDEF_OUTOFLINE
#define FABLE_RETAIL_CTAVERNGAMECARDBASEDEF
#define FABLE_RETAIL_CGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_C3DVECTOR_PACKED
#define FABLE_RETAIL_CCARD_POSITIONS
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_C2DVECTOR_FROM3D
#include "fable_game.h"
#include "engine/CTavernGameDef.h"
#include "engine/CTavernGameCardBaseDef.h"
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CRIGHTHANDEDSET
#define FABLE_RETAIL_BLACKJACK_SPLIT_PASS32
#define FABLE_RETAIL_CTCTAVERNGAMECARDBLACKJACK_REORDERCARDS
#define FABLE_RETAIL_BLACKJACK_DEAL_PASS23
#include "engine/CTCTavernGameCardBlackjack.h"
#include "engine/C2DVector.h"
#include <math.h>

#include "engine/CDefString.h"
#ifndef FABLE_TEST_LINK_SUBJECT
#include "007db5c0.cpp"
#endif
#undef private
#undef protected

// Unrelated virtual methods abort if the selected row calls them.
void CBaseObject::Validate() const { abort(); }
void CClass::Save(CCharString&) { abort(); }
void CTCBase::OnSerialise(CPersistContext&, bool) { abort(); }
void CTCBase::OnRemove() { abort(); }
void CTCBase::ConstructFromParams(const CTCParamsBase&) { abort(); }
void CTCBase::OnCreate() { abort(); }
void CTCBase::InitialActivate() { abort(); }
void CTCBase::OnInitialActivate() { abort(); }
void CTCBase::RenderUpdate(float) { abort(); }
bool CTCBase::HasFrameUpdate() const { abort(); }
void CTCBase::FrameUpdate() { abort(); }
void CTCBase::BulletTimeFrameUpdate() { abort(); }
void CTCBase::DrawPreparePrimitivesForRendering(const CEnginePrimitivePrepareInfo&) { abort(); }
void CTCBase::Copy(const CTCBase&) { abort(); }
void CTCBase::OnDie() { abort(); }
void CTCBase::OnKill() { abort(); }
void CTCBase::OnLevelUnload() { abort(); }
void CTCBase::OnSetInLimbo(bool) { abort(); }
bool CTCBase::Validate(CCharString&) const { abort(); }
bool CTCBase::IsFreeForDeletion() const { abort(); }
bool CTCBase::IsSerialiseCreatable() const { abort(); }
bool CTCBase::IsSerialisableForHeroState() const { abort(); }
bool CTCBase::IsComponentSerialisable() const { abort(); }
bool CTCBase::IsDriver() const { abort(); }
bool CTCBase::IsCopyable() const { abort(); }
void CTCBase::GlobalUpdate(bool) { abort(); }
void CTCBase::HandleMessage(const NTCMessages::CMessageBase&) { abort(); }
void CTCTavernGame::OnSerialise(CPersistContext&, bool) { abort(); }
void CTCTavernGame::OnInitialActivate() { abort(); }
bool CTCTavernGame::HasFrameUpdate() const { abort(); }
void CTCTavernGame::FrameUpdate() { abort(); }
void CTCTavernGame::DrawPreparePrimitivesForRendering(const CEnginePrimitivePrepareInfo&) { abort(); }
ETCInterfaceType CTCTavernGame::GetInterfaceType() const { abort(); }
void CTCTavernGame::ProcessInput(const CInputEvent&, CProcessedInput&, CInputProcessTavernGame*) { abort(); }
void CTCTavernGame::EnterGame() { abort(); }
void CTCTavernGame::LeaveGame() { abort(); }
void CTCTavernGame::NewGame() { abort(); }
void CTCTavernGame::NewRound() { abort(); }
void CTCTavernGame::EndRound() { abort(); }
void CTCTavernGame::QuitMidGame() { abort(); }
void CTCTavernGame::Greeting() { abort(); }
void CTCTavernGame::Options() { abort(); }
void CTCTavernGame::Instructions() { abort(); }
void CTCTavernGame::Betting() { abort(); }
void CTCTavernGame::ReactionAndPayout() { abort(); }
bool CTCTavernGame::UpdateValues() { abort(); }
void CTCTavernGame::Farewell() { abort(); }
CWideString CTCTavernGame::GetWinPhrase() { abort(); }
CWideString CTCTavernGame::GetAdditionalInfo() { abort(); }
CWideString CTCTavernGame::GetBet() { abort(); }
CWideString CTCTavernGame::GetPlayersMoney() { abort(); }
CWideString CTCTavernGame::GetTotalWinnings() { abort(); }
void CTCTavernGame::DrawBetAndMoney(const CEnginePrimitivePrepareInfo&, float, float, float, float, float, float) { abort(); }
void CTCTavernGameCardBase::ProcessInput(const CInputEvent&, CProcessedInput&, CInputProcessTavernGame*) { abort(); }
void CTCTavernGameCardBase::DealCards() { abort(); }
void CTCTavernGameCardBase::CardsMoving() { abort(); }
void CTCTavernGameCardBase::CardsFinishedMoving() { abort(); }
void CTCTavernGameCardBase::CardsTurning() { abort(); }
void CTCTavernGameCardBase::TurnCardsBack() { abort(); }
void CTCTavernGameCardBase::CardsMainGame() { abort(); }
long CTCTavernGameCardBase::GetCardOrder() { abort(); }
void CTCTavernGameCardBase::GetRandomCard(long&, long&, long, long) { abort(); }
bool CTCTavernGameCardBase::SelectCard() { abort(); }
void CTCTavernGameCardBase::ShuffleCards() { abort(); }
void CTCTavernGameCardBase::UpdateHighlightedCard() { abort(); }
CBaseClass::CBaseClass() {}
CBaseClass::~CBaseClass() {}
CBaseClassNonCopyable::CBaseClassNonCopyable() {}
CBaseClassNonCopyable::~CBaseClassNonCopyable() {}
CBaseObject::CBaseObject() : IntelligentPointer(0) {}
CBaseObject::~CBaseObject() {}
CBaseIntelligentPointer::CBaseIntelligentPointer():PData(0){}
CBaseIntelligentPointer::~CBaseIntelligentPointer(){}
CCharString::CCharString():PStringData(0){}
CCharString::~CCharString() {}
CWideString::CWideString():PStringData(0){}
CWideString::~CWideString(){}
CTCBase::CTCBase(CThing& thing):ParentThing(&thing){}
CTCBase::~CTCBase(){}
CTCTavernGame::CTCTavernGame(CThing& thing):CTCBase(thing){}
CTCTavernGame::~CTCTavernGame(){}
CTCTavernGameCardBase::CTCTavernGameCardBase(CThing& thing):CTCTavernGame(thing){}
CTCTavernGameCardBlackjack::CTCTavernGameCardBlackjack(CThing& thing):CTCTavernGameCardBase(thing){}
void CTCTavernGameCardBlackjack::NewRound(){abort();}
CCharString CTCTavernGameCardBlackjack::GetClassTypeName() const {abort();}
CWideString CTCTavernGameCardBlackjack::GetBestScore(){abort();}
CWideString CTCTavernGameCardBlackjack::GetCurrentScore(){abort();}
CWideString CTCTavernGameCardBlackjack::GetRequiredScore(){abort();}
#ifndef TEST_INTEGRATED
void CTCTavernGameCardBlackjack::CardsMainGame() { abort(); }
#else
void CTCTavernGame::GetDef(CDefPointer<const CTavernGameDef>* def) { assert(!def->Object); }
void CTCTavernGame::SetState(ETavernGameStates state) { TavernGameState = state; }
void CTCTavernGame::SetStateAfterOK(CWideString, CWideString, ETavernGameStates) { abort(); }
void CTCTavernGame::SetStateAfterYesNo(CWideString, CWideString, ETavernGameStates, CWideString, ETavernGameStates) { abort(); }
void CTCTavernGame::SetStateAfterTime(ETavernGameStates, float) { abort(); }
CWideString CTCTavernGame::GetText(unsigned long) { abort(); }
unsigned long CTCTavernGame::PlaySoundW(const CCharString&) { abort(); }
CCharString::CCharString(const char*, long) { abort(); }
void CCard::Turn() { abort(); }
void CTCTavernGameCardBlackjack::DealCard() { abort(); }
#endif

static CCard fixture_cards[36];
static int hand_count, hand_size, split_index, reorder_calls;
static long initial_money, wager;

void CTCTavernGameCardBlackjack::ReorderCards()
{
    ++reorder_calls;
    assert(HasPlayerSplit && CurrentPlayerCardsIndex == split_index);
    assert(CurrentPlayerCards == &PlayersCards[split_index]);
    assert(CurrentMoney == initial_money - wager && BaseBet == wager);
    assert(Bets.size() == (unsigned)hand_count + 1 && PlayersCards.size() == Bets.size());
    for (int i = 0; i <= hand_count; ++i) {
        if (i == split_index) {
            assert(Bets[i] == wager && PlayersCards[i].size() == 1);
            assert(PlayersCards[i][0] == &fixture_cards[6 * split_index]);
        } else {
            int old_index = i < split_index ? i : i - 1;
            int removed = old_index == split_index ? 1 : 0;
            assert(Bets[i] == 73 + old_index);
            assert(PlayersCards[i].size() == (unsigned)(hand_size - removed));
            for (int j = removed; j < hand_size; ++j)
                assert(PlayersCards[i][j - removed] == &fixture_cards[6 * old_index + j]);
        }
    }
}

int main()
{
    CThing owner;
    unsigned cases = 0;
    for (hand_count = 1; hand_count <= 6; ++hand_count)
    for (split_index = 0; split_index < hand_count; ++split_index)
    for (hand_size = 1; hand_size <= 6; ++hand_size)
    for (int spare = 0; spare < 4; ++spare)
    for (int state = 0; state < 3; ++state) {
        CTCTavernGameCardBlackjack game(owner);
        std::vector<CCard*> empty;
        for (int i = 0; i < hand_count; ++i) {
            game.PlayersCards.push_back(empty);
            for (int j = 0; j < hand_size; ++j)
                game.PlayersCards[i].push_back(&fixture_cards[6 * i + j]);
            game.Bets.push_back(73 + i);
        }
        if (spare & 1) {
            game.Bets.push_back(0);
            game.Bets.pop_back();
        }
        if (spare & 2) {
            game.PlayersCards.push_back(empty);
            game.PlayersCards.pop_back();
        }
        game.HasPlayerSplit = state == 2;
        game.CurrentPlayerCardsIndex = split_index;
        game.CurrentPlayerCards = &game.PlayersCards[split_index];
        game.CurrentMoney = initial_money = (state - 1) * 100;
        game.BaseBet = wager = state * 7;
        reorder_calls = 0;
#ifdef TEST_INTEGRATED
        game.RoundFinished = false;
        game.HasPlayerFinishedRound = false;
        game.TavernGameState = (CTCTavernGame::ETavernGameStates)0x1c;
        game.CTCTavernGameCardBlackjack::CardsMainGame();
        assert(game.TavernGameState == 0x14);
#else
        game.Split();
#endif
        assert(reorder_calls == 1);
        ++cases;
    }
    assert(cases == 1512);
    puts("1512 cases");
    puts("007db5c0_TEST PASS");
    return 0;
}
