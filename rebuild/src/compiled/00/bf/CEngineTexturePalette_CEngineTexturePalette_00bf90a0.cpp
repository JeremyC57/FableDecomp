// CEngineTexturePalette::CEngineTexturePalette(const CGraphicDataBank*, bool, unsigned long) -- empty palette over the bank; a non-retail palette starts with one default entry (index 0, empty name)
// Leaf: ??0CEngineTexturePalette@@QAE@PBVCGraphicDataBank@@_NK@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BF90A0, length 176 bytes (`ret 0Ch`). The manifest label
// "CParticleMorphs::Initialize" is propagated: the only caller is CEngineLandscapeMap's constructor (0x00BDD2F0), which
// builds its TexturePalette member (+0x40) from the engine's graphic bank, false and a creation value.
// Callees: CCharString::CCharString() @ 0x0099E4B0, the CCharString copy ctor @ 0x0099EC30, ~CCharString @ 0x0099EAE0,
//          the STLport vector<CPaletteEntry>::_M_insert_overflow @ 0x00BF94D0.
// Layout: as the landed CEngineTexturePalette::GetTexturePaletteIndex (0x00BF9150): Bank +0, Palette +4 (12-byte
// STLport vector of 8-byte {Index, CCharString Name}), DefaultIndex +0x10, RetailVersion +0x14.
// Shape: the vector's inline constructor nulls its three pointers first, then the scalars are assigned in the body
// (flag, default index, bank); the default entry is a local whose index is zeroed after its name is constructed,
// pushed back through the inline STLport push_back (the copy's index constant-folds to 0).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#include "fable_string.h"
#include "stlport/fable_containers.h"

class CBankFile { };
class CGraphicDataBank : public CBankFile {};

class CEngineTexturePalette {
public:
    struct CPaletteEntry {
        unsigned long Index;
        CCharString Name;
    };
    const CGraphicDataBank* Bank;                         // +0x00
    std::vector<CPaletteEntry> Palette;          // +0x04
    unsigned long DefaultIndex;                     // +0x10
    bool RetailVersion;                             // +0x14
    CEngineTexturePalette(const CGraphicDataBank* bank, bool retailVersion, unsigned long defaultIndex);
};

CEngineTexturePalette::CEngineTexturePalette(const CGraphicDataBank* bank, bool retailVersion, unsigned long defaultIndex)
{
    RetailVersion = retailVersion;
    DefaultIndex = defaultIndex;
    Bank = bank;
    if (!retailVersion) {
        CPaletteEntry entry;
        entry.Index = 0;
        Palette.push_back(entry);
    }
}