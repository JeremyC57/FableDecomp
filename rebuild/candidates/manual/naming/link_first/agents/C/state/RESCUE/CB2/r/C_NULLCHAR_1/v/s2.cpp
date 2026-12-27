#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CSTRINGPARSER
#define FABLE_RETAIL_CPARSEDITEM
#define FABLE_RETAIL_STLP_LIST_BASE_OUTOFLINE
#include "engine/CStringParser.h"

CStringParser::CStringParser(const CCharString& text, void (__fastcall* errorCallback)(const CCharString&), const CCharString& filename, long baseLineOffset)
{
    TempCharString = text;
    Init(text.GetAsCharArray(), errorCallback, filename, baseLineOffset);
}
