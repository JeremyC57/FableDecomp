// CStringParser::CalcInQuotes(bool in_quotes, const char* pstart, const char* pend) const -- toggle the in-quotes flag at every
// '"' or '\'' between pstart and pend; returns the final flag.
// Leaf: ?CalcInQuotes@CStringParser@@IBE_N_NPBD1@Z
// NF555 (2026-11-30; retype onto the engine header): Ego_r.pdb / FableWin.pdb ?CalcInQuotes@CStringParser@@IBE_N_NPBD1@Z (protected const
//   thiscall), declared by engine/CStringParser.h's FABLE_RETAIL_CSTRINGPARSER_CALCINQUOTES_DECL opt-in (NF129, row 0x009B9BA0, whose opt-in preamble this row copies); the
//   SkipPastString / SkipPastWholeString call sites 0x009B9BD5 / 0x009B9C35 bind it. Was the row-local __fastcall stand-in with an unused
//   edx parameter (the same stack arguments and `ret 0Ch`); `this` is never read. Bytes unchanged.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CPARSEDITEM
#define FABLE_RETAIL_CSTRINGPARSER
#define FABLE_RETAIL_CSTRINGPARSER_CALCINQUOTES_DECL
#include "engine/CStringParser.h"

bool CStringParser::CalcInQuotes(bool bSeed, const char* p, const char* pEnd) const
{
    bool bInQuotes = bSeed;
    while (p != pEnd)
    {
        char c = *p;
        if (c == '"' || c == '\'')
        {
            bInQuotes = !bInQuotes;
        }
        ++p;
    }
    return bInQuotes;
}
