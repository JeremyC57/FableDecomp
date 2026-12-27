// Contract default (HP9, RHP8-3 form): the class body needs C3DVector.h's packed branch and CTCTavernGame.h's retail branch; the 15
// landed source includers define FABLE_RETAIL_C3DVECTOR_PACKED and FABLE_RETAIL_CTCTAVERNGAME first. Each default is gated on the
// configured header's own guard, so it applies only while that header is not yet configured (RHP8-2 control); no includer's
// preprocessed text changes (equiv_check). Lets the header compile alone (gen_port probe row 0x008F09C0).
#if !defined(FABLE_ENGINE_C3DVECTOR_H) && !defined(FABLE_RETAIL_C3DVECTOR_PACKED)
#define FABLE_RETAIL_C3DVECTOR_PACKED
#endif
#if !defined(FABLE_ENGINE_CTCTAVERNGAME_H) && !defined(FABLE_RETAIL_CTCTAVERNGAME)
#define FABLE_RETAIL_CTCTAVERNGAME
#endif
#ifndef FABLE_ENGINE_CTCTAVERNGAMECARDBASE_H
#define FABLE_ENGINE_CTCTAVERNGAMECARDBASE_H
// CTCTavernGameCardBase (chunk 2016, row 0x007D6870 CTCTavernGameCardPairs::ProcessInput): the base of the tavern card games (RTTI
// vtable 0x01288294; the landed rows 0x008F0930..0x008F2580 still use local models). Needs FABLE_RETAIL_CTCTAVERNGAME (the retail
// CTCTavernGame, 0xF0 bytes).
// Members: Ego_r.pdb (ghidra_out/struct_layouts_egor.tsv, 824 bytes there) in order and spelling at the retail offsets = PDB - 0x18 (the
// six STLport vectors of CTCTavernGame) - 4 per earlier vector of this class (Cards, Pack, ParticleEffects). Retail evidence: 0x007D6BFC
// GamePositionRHSet +0xF0, 0x007D6F26 GamePositionPos +0x108, 0x007D6D1C..0x007D6D84 MinX / MaxX / MinY / MaxY +0x118..+0x124,
// 0x007D6D8E Cards +0x128, 0x007D6BA6 Pointer +0x140, GameType +0x300 / SelectedCard +0x308 (the landed CardsMainGame 0x007D62D0),
// 0x007D6BFF HighlightedCard +0x30C. Retail sizeof is 0x318 (the landed CTCTavernGameCardBlackjack ctor 0x007DB280 starts its own
// members at +0x318; CTCTavernGameCardPairs::AlternateSelectedCard is at +0x318): the members end at +0x314 and the class is 8-aligned
// (CTCTavernGame::LastRenderTime is a double), so the last word is tail padding.
// Virtuals: slots 51..61 in FableWin.pdb / Ego_r.pdb spelling, ordered from the vtables (CTCTavernGameCardSorting 0x0126F5B4 inherits
// slots 51 0x008F0BD0, 52 0x008F2280 CardsMoving (landed), 53 0x008F09E0, 54 0x008F0EB0, 55 0x008F17D0 TurnCardsBack (landed),
// 58 0x008F09B0, 60 0x008F10B0, 61 0x008F18C0; CTCTavernGameCardPairs 0x0126F6FC overrides 53 / 56 / 57 / 58 / 59 / 60, exactly its
// Ego_r.pdb overrides CardsFinishedMoving / CardsMainGame / GetCardOrder / GetRandomCard / SelectCard / ShuffleCards; 0x007D6909 calls
// slot 59 (+0xEC) SelectCard). CardsMainGame has no CTCTavernGameCardBase body in either PDB (declared here without `= 0`, which does
// not change the vtable layout).
#include <stddef.h>
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/C3DVector.h"
#include "engine/CRightHandedSet.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CDefPointer.h"
#include "engine/CTCTavernGame.h"
#include "engine/CCard.h"
class CThingObject;
class CTavernGameCardBaseDef;
enum ECardGameType;                                                      // MS forward enum (Ego_r.pdb member type; values not needed here)
#ifdef FABLE_RETAIL_CTCTAVERNGAMECARDBASE_ECARDGAMETYPE_VALUES
// NF96 opt-in (q11339, rows 0x007D6150 / 0x007D70E0 CTCTavernGameCardPairs::EndRound / NewRound): the enumerators, as engine/card_sorting_types.h
// spells them (Ego_r.pdb CTCTavernGameCardBase::ECardGameType); the rows store / switch on ECGT_ROUND_LIMIT (1). No layout change.
enum ECardGameType { ECGT_TIME_LIMIT=0, ECGT_ROUND_LIMIT=1 };
#endif
class CTCTavernGameCardBase : public CTCTavernGame {
public:
#ifdef FABLE_RETAIL_BLACKJACK_DEAL_PASS23
    // Both original PDBs; original0275ab6a, native008f0b80.
    C3DVector GetPackPosition();
    CTCTavernGameCardBase(CThing&);
#endif
    virtual void ProcessInput(const CInputEvent&, CProcessedInput&, CInputProcessTavernGame*);   // 28 0x008F12D0
#ifdef FABLE_RETAIL_CTCTAVERNGAMECARDBASE_ENTERGAME
    // NF96 opt-in (q11339, row 0x007D60C0 CTCTavernGameCardPairs::EnterGame): Ego_r.pdb 0x00916F90 / FableWin.pdb 0x02AF0300
    // ?EnterGame@CTCTavernGameCardBase@@UAEXXZ (0x008F1E30), the override of CTCTavernGame slot 29 (no new slot, no layout change).
    virtual void EnterGame();                                            // 29 0x008F1E30
#endif
#ifdef FABLE_RETAIL_CTCTAVERNGAMECARDBASE_NEWROUND
    // Retail opt-in (agentC40, row 0x007DB2E0 CTCTavernGameCardBlackjack::NewRound): Ego_r.pdb ?NewRound@CTCTavernGameCardBase@@UAEXXZ
    // (0x008F0960), the override of CTCTavernGame slot 32 (no new slot, no layout change). Declaration only.
    virtual void NewRound();                                             // 32 0x008F0960
#endif
#ifdef FABLE_RETAIL_CTCTAVERNGAMECARDBASE_ENDROUND
    // NF96 opt-in (q11339, row 0x007D6150 CTCTavernGameCardPairs::EndRound): Ego_r.pdb 0x00917300 / FableWin.pdb 0x02AF0AD0
    // ?EndRound@CTCTavernGameCardBase@@UAEXXZ (0x008F1720), the override of CTCTavernGame slot 33 (no new slot, no layout change).
    virtual void EndRound();                                             // 33 0x008F1720
#endif
#ifdef FABLE_RETAIL_CTCTAVERNGAMECARDBASE_QUITMIDGAME
    // NF159 opt-in (q4271, row 0x008F09A0 CTCTavernGameCardBase::QuitMidGame): Ego_r.pdb 0x00915E40 / FableWin.pdb 0x02AF0D80
    // ?QuitMidGame@CTCTavernGameCardBase@@UAEXXZ, the override of CTCTavernGame slot 34 (no new slot, no layout change).
    virtual void QuitMidGame();                                          // 34 0x008F09A0
#endif
#ifdef FABLE_RETAIL_CTCTAVERNGAMECARDBASE_OVERRIDES
    // Retail opt-in (account C, 2026-12-27, row 0x007D7520 CTCTavernGameCardPairs::CTCTavernGameCardPairs, whose object writes the class table 0x0126F6FC): the other
    // overrides of CTCTavernGame slots, Ego_r.pdb / FableWin.pdb names (public virtual). No new slot, no layout change. Declarations only.
    virtual void OnSerialise(CPersistContext&, bool);                    //  1 0x008F0920
    virtual void OnInitialActivate();                                    //  6 0x008F1250
    virtual void FrameUpdate();                                          //  9 0x008F1D40
    virtual void LeaveGame();                                            // 30 0x008F20F0
    virtual void NewGame();                                              // 31 0x008F0930
    virtual void ReactionAndPayout();                                    // 39 0x008F09D0
    virtual CWideString GetCurrentScore();                               // 44 0x008F0A70
#endif
    virtual void DealCards();                                            // 51 0x008F0BD0
    virtual void CardsMoving();                                          // 52 0x008F2280
    virtual void CardsFinishedMoving();                                  // 53 0x008F09E0
    virtual void CardsTurning();                                         // 54 0x008F0EB0
    virtual void TurnCardsBack();                                        // 55 0x008F17D0
#ifdef FABLE_RETAIL_CTCTAVERNGAMECARDBASE_PURE
    // Retail opt-in (account C, 2026-12-27, row 0x008F1CD0, the constructor, whose object writes the class table 0x01288294): slots 56 and 57 of that table hold
    // _purecall 0x00BFEA08, so the class has no body for these two. No new slot, no layout change.
    virtual void CardsMainGame() = 0;                                    // 56 _purecall
    virtual long GetCardOrder() = 0;                                     // 57 _purecall
#else
    virtual void CardsMainGame();                                        // 56
    virtual long GetCardOrder();                                         // 57
#endif
    virtual void GetRandomCard(long&, long&, long, long);                // 58 0x008F09B0
    virtual bool SelectCard();                                           // 59
    virtual void ShuffleCards();                                         // 60 0x008F10B0
    virtual void UpdateHighlightedCard();                                // 61 0x008F18C0
    // Ego_r.pdb / FableWin.pdb ?GetCardDef@CTCTavernGameCardBase@@QAEXPAV?$CDefPointer@$$CBVCTavernGameCardBaseDef@@@@@Z, out of line in
    // retail at 0x008F0B20 (landed, the bound spelling). Declaration only.
    void GetCardDef(CDefPointer<const CTavernGameCardBaseDef>* def);     // 0x008F0B20
    CRightHandedSet     GamePositionRHSet;                               // +0xf0
    C3DVector           GamePositionPos;                                 // +0x108
    long                GamePositionActionPointIndex;                    // +0x114
    float               MinX;                                            // +0x118
    float               MaxX;                                            // +0x11c
    float               MinY;                                            // +0x120
    float               MaxY;                                            // +0x124
    std::vector<CCard*> Cards;                                           // +0x128
    std::vector<CCard*> Pack;                                            // +0x134
    CThingObject*       Pointer;                                         // +0x140
    float               PointerScale;                                    // +0x144
    std::vector<CIntelligentPointer<CThing> > ParticleEffects;           // +0x148
    float               Counter;                                         // +0x154
    bool                RoundFinished;                                   // +0x158
    float               Times[52];                                       // +0x15c
    float               BestTimes[52];                                   // +0x22c
    long                NumCards;                                        // +0x2fc
    ECardGameType       GameType;                                        // +0x300
    long                CardOrder;                                       // +0x304
    CCard*              SelectedCard;                                    // +0x308
    CCard*              HighlightedCard;                                 // +0x30c
    long                CurrentMovingCard;                               // +0x310
};
FABLE_STATIC_ASSERT_AT(71, offsetof(CTCTavernGameCardBase, GamePositionRHSet) == 0xf0);
FABLE_STATIC_ASSERT_AT(72, offsetof(CTCTavernGameCardBase, GamePositionPos) == 0x108);
FABLE_STATIC_ASSERT_AT(73, offsetof(CTCTavernGameCardBase, MinX) == 0x118);
FABLE_STATIC_ASSERT_AT(74, offsetof(CTCTavernGameCardBase, Cards) == 0x128);
FABLE_STATIC_ASSERT_AT(75, offsetof(CTCTavernGameCardBase, Pointer) == 0x140);
FABLE_STATIC_ASSERT_AT(76, offsetof(CTCTavernGameCardBase, Counter) == 0x154);
FABLE_STATIC_ASSERT_AT(77, offsetof(CTCTavernGameCardBase, GameType) == 0x300);
FABLE_STATIC_ASSERT_AT(78, offsetof(CTCTavernGameCardBase, HighlightedCard) == 0x30c);
FABLE_STATIC_ASSERT_AT(79, sizeof(CTCTavernGameCardBase) == 0x318);
#endif
