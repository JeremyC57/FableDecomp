#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CSTRINGPARSER
#define FABLE_RETAIL_CPARSEDITEM
#define FABLE_RETAIL_SKELETAL_MORPH_FILE_PASS30
#include "engine/CStringParser.h"
namespace { template<class T> void destroy(T* p) { p->T::~T(); } template void destroy<CStringParser>(CStringParser*); }

CStringParser::CStringParser(const CCharString& text, void (__fastcall* errorCallback)(const CCharString&), const CCharString& filename, long baseLineOffset)
{
    TempCharString = text;
    Init(text.GetAsCharArray(), errorCallback, filename, baseLineOffset);
}
