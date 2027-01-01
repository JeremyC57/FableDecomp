// CTCHeroOnlineScoreboard::IsScoreboardEmpty() -- true when no activity has a downloaded clan score
// Leaf: ?IsScoreboardEmpty@CTCHeroOnlineScoreboard@@QAE_NXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0055E7F0, 94 bytes, thiscall, plain `ret`.
// Name: Ego_r.pdb. Called by DisplayScoreboardGUI 0x00563920.
// The loop over DownloadedClanScoreboard (+0x44); the iterator's step is expanded.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_RB_GLOBAL_INCREMENT_SIZE_BODY_PASS27   // the copy of _M_increment 0x004292C0 is size code
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CTCHEROONLINESCOREBOARD_MEMBERS
#include "fable_compiler.h"
#include "engine/CTCHeroOnlineScoreboard.h"

bool CTCHeroOnlineScoreboard::IsScoreboardEmpty()
{
    for (std::map<EOnlineScoreboardActivity, std::vector<std::pair<float, CWideString> > >::iterator it = DownloadedClanScoreboard.begin(); it != DownloadedClanScoreboard.end(); ++it)
        if (it->second.size() != 0)
            return false;
    return true;
}
