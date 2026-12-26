// NHitLocations::CPhysicalPrimitiveCylinder::Init(CPersistContext&, const CCharString&) -- read the name of the dummy object and the sizes from the definition text; an empty text gives -1
// Leaf: ?Init@CPhysicalPrimitiveCylinder@NHitLocations@@UAE_NAAVCPersistContext@@ABVCCharString@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00816150, 406 bytes, slot 4 of the class table 0x0125BA4C.
// Name and access: both PDBs. Callees: CStringParser::CStringParser 0x00404720, SkipPastNextItemIfIs 0x009B9E00,
//   CPersistTraits<CDefString>::TransferIn 0x007E3820, CPersistTraits<float>::TransferIn 0x0040F7E0.
#define FABLE_RETAIL_STLP_LIST_BASE_OUTOFLINE
#define FABLE_RETAIL_CPERSISTCONTEXT_PEEKPSYMBOLMAP
#define FABLE_RETAIL_CSYMBOLMAP
#define FABLE_RETAIL_CSYMBOLMAP_FINDSYMBOL
#define FABLE_RETAIL_CDEFSTRING
#define FABLE_RETAIL_CDEFSTRING_CTOR_SETSTRING
#define FABLE_RETAIL_CPERSISTTRAITS_FLOAT_TRANSFERIN_BODY
#define FABLE_RETAIL_CPERSISTTRAITS_CDEFSTRING_TRANSFERIN_BODY
#define FABLE_RETAIL_CPARSEDITEM
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CSTRINGPARSER
#define FABLE_RETAIL_CPERSISTCONTEXT
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_NHITLOCATIONS_CPHYSICALPRIMITIVEBASE_INLINE_DTOR
#define FABLE_RETAIL_NHITLOCATIONS_CPHYSICALPRIMITIVEBASE_IMPLICIT_MEMBERS
#include "engine/CStringParser.h"
#include "engine/CPersistContext.h"
#include "engine/CDataOutputStream.h"
#include "engine/CDefString.h"
#include "engine/CPersistTraits.h"
#include "engine/NHitLocations_CPhysicalPrimitiveCylinder.h"

namespace NHitLocations {
bool CPhysicalPrimitiveCylinder::Init(CPersistContext& context, const CCharString& text)
{
    if (text == "") {
        Height = Radius = -1.0f;
        BaseName = CDefString();
        return true;
    }
    CStringParser parser(text, 0, CCharString("", -1), 0);
    CPersistTraits<CDefString>().TransferIn(context, parser, BaseName);
    bool notFound;
    { CCharString marker(",", -1); notFound = !parser.SkipPastNextItemIfIs(marker); }
    if (notFound) return false;
    float value;
    CPersistTraits<float>().TransferIn(context, parser, value);
    Radius = value;
    { CCharString marker(",", -1); notFound = !parser.SkipPastNextItemIfIs(marker); }
    if (notFound) return false;
    CPersistTraits<float>().TransferIn(context, parser, value);
    Height = value;
    return true;
}
}
