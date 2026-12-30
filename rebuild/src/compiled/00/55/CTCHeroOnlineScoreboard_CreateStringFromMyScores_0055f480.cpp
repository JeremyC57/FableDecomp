// CTCHeroOnlineScoreboard::CreateStringFromMyScores() -- builds the upload document: header lines, the signed-in user name and session ID, then per locally recorded activity its id, "LIB"/"HIB" (lower/higher is better) and the best score to 6 digits, one item per line
// Leaf: ?CreateStringFromMyScores@CTCHeroOnlineScoreboard@@AAE?AVCCharString@@XZ
// Retail: Fable.exe @ 0x0055F480, 549 bytes, `ret 4` (hidden CCharString result), `and esp,-8` frame (double argument).
// Ego_r.pdb `?CreateStringFromMyScores@CTCHeroOnlineScoreboard@@AAE?AVCCharString@@XZ`.
// Callees: CCharString(const char*, long) 0x0099EBF0 / (const CCharString&) 0x0099EC30 / ~ 0x0099EAE0, operator+(const
// CCharString&, const char*) 0x0099F600 and (const CCharString&, const CCharString&) 0x0099F570 (__fastcall),
// CCharString::operator+= 0x0099F0A0, CTBaseSingleton<CUserProfileManager>::Get 0x0040D2A0, CWideString(const
// CWideString&) 0x0099B720 / ~ 0x0099B510, CWideString::ToCharString 0x0099B2C0, GFIntToCharString 0x0099F830,
// map<EOnlineScoreboardActivity,float>::operator[] 0x005692B0, GFFloatToCharString(double, long) 0x009A08B0.
// Layout: retail LocalScoreboard +0x1c (12-byte STLport map, as landed UpdateScoreForActivity 0x0055F3B0), ActivityInfo
// +0x28 (vector of 16-byte CActivity, LowerIsBetter at +0x0d), SessionID +0x34; map node key +0x10.
// Shape: GetSignedInUserName is the inline by-value getter (named CWideString copy, then ConvertToCharString); the map
// walk uses STLport's inline iterator increment; the key is copied into a named local whose address operator[] takes.
#define FABLE_RETAIL_STLP_RB_GLOBAL_INCREMENT_SIZE_BODY_PASS27   // _M_increment 0x004292C0 is a size body, operator++ 0x00565CD0 is not
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CUSERPROFILEMANAGER_SCOREBOARD
#define FABLE_RETAIL_LHHTTP2
#define FABLE_RETAIL_CCHARSTRING_CONCAT_STRING
#define FABLE_RETAIL_CTCHEROONLINESCOREBOARD_MEMBERS
#define FABLE_RETAIL_CTCHEROONLINESCOREBOARD_NETWORK
#define FABLE_RETAIL_CTCHEROONLINESCOREBOARD_CLAN_REQUESTS
#include "engine/CTCHeroOnlineScoreboard.h"
CCharString FABLE_FASTCALL GFIntToCharString(long value);                       // 0x0099F830
CCharString FABLE_FASTCALL GFFloatToCharString(double value, long precision);   // 0x009A08B0

CCharString CTCHeroOnlineScoreboard::CreateStringFromMyScores()
{
    CCharString result = GetGameIdent() + "UPLOAD_SCORES\r\n";
    result += GetSignedInUserName() + "\r\n" + SessionID + "\r\n";
    for (std::map<EOnlineScoreboardActivity, float>::iterator it = LocalScoreboard.begin(); it != LocalScoreboard.end(); ++it) {
        long activity = (*it).first;
        result += GFIntToCharString(activity) + "\r\n";
        result += CCharString(ActivityInfo[activity].LowerIsBetter ? "LIB" : "HIB") + "\r\n";
        result += GFFloatToCharString(LocalScoreboard[(EOnlineScoreboardActivity)activity], 6) + "\r\n";
    }
    return result;
}
