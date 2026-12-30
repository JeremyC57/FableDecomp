// CTCHeroOnlineScoreboard::OnSerialise(CPersistContext& context, bool) -- persists the local scoreboard map as two parallel vectors ("ActivitiesVec", "ScoresVec"): saving copies the map out, loading copies the vectors back into the map
// Leaf: ?OnSerialise@CTCHeroOnlineScoreboard@@UAEXAAVCPersistContext@@_N@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00560720, 508 bytes (0x1FC), virtual (vtable 0x0124DB34 slot 1),
//   thiscall `ret 8`.
// Identity: Ego_r.pdb ?OnSerialise@CTCHeroOnlineScoreboard@@UAEXAAVCPersistContext@@_N@Z; the RTTI vtable of
//   CTCHeroOnlineScoreboard holds 0x00560720 in slot 1. The two vectors hold int (the activity ids; the serialiser
//   CPersistContext_TransferableVector<int> has its own RTTI, vtable 0x0124C5CC) and float.
// Callees: CPersistContext::TransferVector<int>(name, vector&) 0x00569F20,
//   CPersistContext::TransferVector<float>(name, vector&) 0x00569FE0, vector<int>::_M_insert_overflow
//   0x00568150, vector<float>::_M_insert_overflow 0x004408A0, map<EOnlineScoreboardActivity, float>::operator[]
//   0x005692B0, free 0x00BFEA14; "ActivitiesVec" 0x0124C798, "ScoresVec" 0x0124C78C.
// Layout: retail CTCHeroOnlineScoreboard offsets (12-byte STLport containers): PHttp +0x0c, PictureCache (map) +0x10,
//   LocalScoreboard (map<EOnlineScoreboardActivity, float>) +0x1c. CPersistContext Mode +0x18 (saving = 1 or 3).
// Shape: each branch owns its two vectors. Saving walks the map (STLport `_M_increment` inline) copying key and
//   score into named locals and push_back'ing them (the POD `_M_insert_overflow` tag shares the dead context slot
//   with the score), then transfers both vectors; loading transfers
//   both vectors and walks them in step with two iterators, `LocalScoreboard[key] = value`. The named locals are
//   declared score/value first: VC7.1 then loads and stores them in retail's order (saving: score, then key;
//   loading: key, then value, the value stored to its frame word after the subscript's argument push).
#define FABLE_RETAIL_STLP_RB_GLOBAL_INCREMENT_SIZE_BODY_PASS27   // _M_increment 0x004292C0 is a size body
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCHEROONLINESCOREBOARD_MEMBERS
#define FABLE_RETAIL_SCOREBOARD_SERIALISE_PASS30
#include "engine/CPersistContext.h"
#include "engine/CTCHeroOnlineScoreboard.h"

void CTCHeroOnlineScoreboard::OnSerialise(CPersistContext& context, bool)
{
    if (context.IsSaving()) {
        std::vector<int> activities;
        std::vector<float> scores;
        for (std::map<EOnlineScoreboardActivity, float>::iterator it = LocalScoreboard.begin(); it != LocalScoreboard.end(); ++it) {
            float score = (*it).second;
            int activity = (*it).first;
            activities.push_back(activity);
            scores.push_back(score);
        }
        context.TransferVector("ActivitiesVec", activities);
        context.TransferVector("ScoresVec", scores);
    }
    else {
        std::vector<int> activities;
        std::vector<float> scores;
        context.TransferVector("ActivitiesVec", activities);
        context.TransferVector("ScoresVec", scores);
        std::vector<float>::iterator score = scores.begin();
        for (std::vector<int>::iterator activity = activities.begin(); activity != activities.end(); ++activity, ++score) {
            float value = *score;
            EOnlineScoreboardActivity key = (EOnlineScoreboardActivity)*activity;
            LocalScoreboard[key] = value;
        }
    }
}
