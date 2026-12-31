// CWorldMap::LoadGameState(CPersistContext& context) -- restore the region game state: binary modes read the region count, resize Regions and transfer each region (from the second) by name; text modes parse REGION "name" ... END_REGION blocks, each known region loading its block through a nested text context (unknown regions are skipped)
// Leaf: ?LoadGameState@CWorldMap@@QAEXAAVCPersistContext@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x005079C0, 612 bytes (+ int3 padding), `ret 4`. PDB ?LoadGameState@CWorldMap@@QAEXAAVCPersistContext@@@Z
//   (the counterpart of the landed CWorldMap::SaveGameState 0x004FDE80).
// Callees: CPersistContext::CheckCRC 0x00404500, CDataOutputStream::WriteSLONG 0x00993EB0, CPersistTraits<unsigned
//   long>::TransferBinaryIn 0x0040F8A0, CRegion() 0x006BC410 / ~CRegion 0x0051A110, vector<CRegion>::resize(n, x)
//   0x0051D350, CCharString() 0x0099E4B0 / (const char*, long) 0x0099EBF0 / operator= 0x0099EFB0 / ~ 0x0099EAE0,
//   CPersistContext::Transfer(CCharString&) 0x00431143, CRegion::TransferGameState 0x006BC290, CStringParser
//   SkipWhitespace 0x009B9C60 / ReadAsStringUntilWhitespace 0x009BA4A0 / ReadNextItemAsQuotedString 0x009BA1D0 /
//   the string-terminated read 0x009BA3E0 / the skip 0x009B9BA0, CWorldMap::GetRegionNumberFromName 0x004FC210,
//   CStringParser(const CCharString&, callback, const CCharString&, long) 0x00404720 (implicit inline destructor: the
//   comment list's clear + node free, two ~CCharString, ~CBaseClass 0x0099A2E0), CPersistContext(CStringParser*, ...)
//   0x009BADD0, free 0x00BFEA14. Literals "" 0x0122D70E, "END_REGION" 0x01244B68.
// Layout: Regions vector<CRegion> at +0x2C (0x58-byte CRegion, Name +0x18) as the landed SaveGameState; CPersistContext
//   PParser +0x08, Mode +0x18, PLoadStream +0x24, PSaveStream +0x28 (landed ctor 0x009BADD0).
// Shape: the count stays in ebp only with the same-TU noinline stand-in for TransferBinaryIn (an out-of-line
//   declaration homes it in memory for the whole function); the two "END_REGION" reads go through inline const char*
//   helpers with a named CCharString (lea-addressed, destroyed at the helper's end); the comment list's destructor is
//   inlined (STLport clear + node free).
// Naming (NF129, 2026-11-20, q6340): ReadNextItemAsQuotedString returns bool (Ego_r.pdb 0x00B0ECB0 + FableWin.pdb 0x03056EF0
//   ?ReadNextItemAsQuotedString@CStringParser@@QAE_NAAVCCharString@@@Z, the landed 0x009BA1D0 definition); respelled in place in the local model.
#include "fable_compiler.h"
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CAFILE
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CDATAINPUTSTREAM_READ_ISVALIDPOSITION
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_CSTRINGPARSER
#define FABLE_RETAIL_CSTRINGPARSER_READQUOTED
#define FABLE_RETAIL_CPERSISTTRAITS
#define FABLE_RETAIL_CPERSISTCONTEXT
#define FABLE_RETAIL_CPERSISTCONTEXT_ISBINARY
#define FABLE_RETAIL_CWORLDMAP
#define FABLE_RETAIL_CWORLDMAP_LOADGAMESTATE
#define FABLE_RETAIL_CREGION
#define FABLE_RETAIL_CREGION_LOADBINARY
#define FABLE_RETAIL_CREGION_TRANSFERGAMESTATE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_VALUE_DECL_ONLY
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CMemoryDataInputStream.h"
#include "engine/CDataOutputStream.h"
#include "engine/CStringParser.h"
#include "engine/CPersistContext.h"
#include "engine/CPersistTraits.h"
#include "engine/CRegion.h"
#include "engine/CWorldMap.h"

template<> inline void CPersistTraits<unsigned long>::TransferBinaryIn(CMemoryDataInputStream& stream, unsigned long& value)
{
    value = stream.ReadULONG();                    // 0x0040F8A0, called: the body has to be visible, else the count stays in memory
}
#ifdef _MSC_VER
#pragma optimize("s", on)
#pragma optimize("y", off)
#endif
template<> FABLE_FORCEINLINE void CPersistContext::Transfer<unsigned long>(unsigned long& value)
{
    CheckCRC("");
    CPersistTraits<unsigned long> traits;
    switch (Mode) {
    case MODE_LOAD_BINARY:
        traits.TransferBinaryIn(*PLoadStream, value);
        break;
    case MODE_SAVE_BINARY:
        traits.TransferBinaryOut(*PSaveStream, value);
        break;
    }
}
#ifdef _MSC_VER
#pragma optimize("", on)
#endif

static inline bool SkipPastText(CStringParser* parser, const char* text)
{
    CCharString item(text);
    return parser->SkipPastString(item);
}
static inline CCharString ReadUntilPastText(CStringParser* parser, const char* text)
{
    CCharString item(text);
    return parser->ReadAsStringUntilPastString(item);
}

void CWorldMap::LoadGameState(CPersistContext& context)
{
    if (context.IsBinary()) {
        unsigned long count = 0;
        context.Transfer(count);
        Regions.resize(count, CRegion());
        for (unsigned long i = 1; i < count; ++i) {
            CCharString name;
            context.Transfer(name);
            Regions[i].Name = name;
            Regions[i].TransferGameState(context);
        }
        return;
    }
    CStringParser* parser = context.GetPParser();
    parser->SkipWhitespace();
    while (!parser->AtEnd()) {
        CCharString keyword = parser->ReadAsStringUntilWhitespace();
        parser->SkipWhitespace();
        CCharString name;
        parser->ReadNextItemAsQuotedString(name);
        long index = GetRegionNumberFromName(name);
        if (index > 0) {
            CCharString body = ReadUntilPastText(parser, "END_REGION");
            CStringParser regionParser(body, 0, CCharString(""), 0);
            CPersistContext regionContext(regionParser, 0, true, 0, 0, 0);
            Regions[index].TransferGameState(regionContext);
        }
        else
            SkipPastText(parser, "END_REGION");
        parser->SkipWhitespace();
    }
}
