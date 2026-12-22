// Leaf: ?UploadPlayerScores@CTCHeroOnlineScoreboard@@AAE?AW4ENetworkSuccess@1@XZ
// Flags: /Gr
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_CONCAT_STRING
#define FABLE_RETAIL_PASS22_CCHARSTRING_GETASCHARARRAY_ORIGINAL_IFELSE
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_STRING_NE_CSTR_OUTOFLINE
#define FABLE_RETAIL_CTCHEROONLINESCOREBOARD_MEMBERS
#define FABLE_RETAIL_CTCHEROONLINESCOREBOARD_NETWORK
#define FABLE_RETAIL_CTCHEROONLINESCOREBOARD_CLAN_REQUESTS
#define FABLE_RETAIL_CUSERPROFILEMANAGER_SCOREBOARD
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_SCOPED_PTR_RESET
#define FABLE_RETAIL_LHHTTP2
#define FABLE_RETAIL_LHHTTP2_SCOREBOARD
#include "fable_compiler.h"
#include "engine/CTCHeroOnlineScoreboard.h"
#include "stlport/fable_string_bodies.h"
long FABLE_FASTCALL GFCharStringToInt(const CCharString&);
CTCHeroOnlineScoreboard::ENetworkSuccess CTCHeroOnlineScoreboard::UploadPlayerScores()
{
    if (TaskState == 100 || TaskState == 101) {
        if (ResetAndOpenHTTPAndPrepareRequest(CreateStringFromMyScores().GetAsCharArray(), GetCDKey(), false) == ENS_FAILURE)
            return ENS_FAILURE;
    }
    ENetworkSuccess result = UpdateTransaction();
    if (result == ENS_SUCCESS) {
        std::vector<std::string> lines;
        int count = GetDecryptedDocument(lines, GetCDKey());
        if (count > 0) {
            if (lines[0] != "SID:OK")
                return ENS_FAILURE;
        }
        PHttp.reset();
    }
    return result;
}
