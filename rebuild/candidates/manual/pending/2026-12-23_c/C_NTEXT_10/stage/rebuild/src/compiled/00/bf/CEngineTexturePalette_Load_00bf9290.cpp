// CEngineTexturePalette::Load(CDataInputStream& stream) -- read the palette: the retail flag (a retail palette only clears the entry list), else the entry count, the entry names (entry 0 keeps index 0) and for every later entry the graphic-bank index of its name, or the default index when the bank does not know it
// Leaf: ?Load@CEngineTexturePalette@@QAEXAAVCDataInputStream@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BF9290, length 362 bytes, `ret 4`.
// PDB: ?Load@CEngineTexturePalette@@QAEXAAVCDataInputStream@@@Z.
// Callees: CDataInputStream::ReadWithSrcChunkOverflow @ 0x00993CA0 (the inline Read's slow path), vector<CPaletteEntry>::resize
//   (unsigned) @ 0x00BF97A0 (manifest label propagated), the stream's virtual slot 6 (+0x18, the string read returning
//   CCharString by value), CCharString::operator= @ 0x0099EFB0, ~CCharString @ 0x0099EAE0, the bank's entry lookup by name
//   @ 0x009CCDC0 (const CCharString&, as the landed FindEntry callers).
// Layout: as the landed CEngineTexturePalette::GetTexturePaletteIndex 0x00BF9150: Bank +0, Palette (STLport vector of
//   8-byte {Index, CCharString Name}) +4, DefaultIndex +0x10, RetailVersion +0x14.
// Shape: operator[] as `*(begin() + n)` (FABLE_RETAIL_CARRAY of engine/CArray.h). The flag byte and the count are inline by-value stream reads homed in the dead `stream` slot; the count is
//   re-read from that slot for each loop test; the name temporary is a frame word.
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_ONE_DECL
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CBANKFILE_ENTRIES
#define FABLE_RETAIL_CGRAPHICDATABANK_BANKFILE
#define FABLE_RETAIL_CMOVABLERESOURCE
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_CBANKFILEASYNCDATA_WATER
#define FABLE_RETAIL_CENGINETEXTUREPALETTE_LOAD
#include "fable_compiler.h"
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CDataInputStream.h"
#include "engine/CGraphicDataBank.h"
#include "engine/CEngineLandscapeMap.h"

void CEngineTexturePalette::Load(CDataInputStream& stream)
{
    RetailVersion = stream.ReadEBOOL();
    if (RetailVersion) {
        Palette.resize(0);
        return;
    }
    long count = stream.ReadSLONG();
    Palette.resize(count);
    Palette[0].Name = stream.ReadNullTerminatedString();
    Palette[0].Index = 0;
    for (long i = 1; i < count; ++i) {
        Palette[i].Name = stream.ReadNullTerminatedString();
        unsigned long index = Bank->FindIndexBySymbol(Palette[i].Name);
        if (index > 0)
            Palette[i].Index = index;
        else
            Palette[i].Index = DefaultIndex;
    }
}