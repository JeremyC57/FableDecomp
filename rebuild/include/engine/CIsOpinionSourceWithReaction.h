#ifndef FABLE_ENGINE_CISOPINIONSOURCEWITHREACTION_H
#define FABLE_ENGINE_CISOPINIONSOURCEWITHREACTION_H
#if defined(FABLE_RETAIL_OPINION_FILTER_PASS27) || defined(FABLE_RETAIL_OPINIONREACTIONROOT_ISRUNNABLE_PASS27)
#include "engine/EOpinionReactionType.h"
class CAIStateGroup_OpinionReactionRoot;
class CTCCreatureOpinionOfHero;
class COpinionReactionManager;
class CThing;
class CIsOpinionSourceWithReaction {
    CAIStateGroup_OpinionReactionRoot* PStateGroup;
#ifdef FABLE_RETAIL_CISOPINIONSOURCEWITHREACTION_CONST_OPINION
    // Opt-in (row 0x0095F9A0): the type records of Ego_r.pdb, FableWin.pdb and Ego_d.pdb have a pointer to const; the row fills it through the const PeekTC.
    const CTCCreatureOpinionOfHero* PTCOpinion;
#else
    CTCCreatureOpinionOfHero* PTCOpinion;
#endif
    COpinionReactionManager* ReactionManager;
    bool IsFollowingPlayer;
    bool IsAwareOfPlayerForReactions;
    mutable EOpinionReactionType Reaction;
public:
    CIsOpinionSourceWithReaction(CAIStateGroup_OpinionReactionRoot*);
    bool operator()(const CThing&) const;
    EOpinionReactionType PeekReaction() const { return Reaction; }
};
FABLE_STATIC_ASSERT_AT(21, sizeof(CIsOpinionSourceWithReaction) == 20);
#endif
#endif
