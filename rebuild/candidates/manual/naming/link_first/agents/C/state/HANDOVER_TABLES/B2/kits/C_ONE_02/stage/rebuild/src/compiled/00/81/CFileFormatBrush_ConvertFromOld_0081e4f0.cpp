// CFileFormatBrush::ConvertFromOld(const COldFileFormatBrush* old_thing) -- take over the old record's area, script name (snprintf + forced terminator), creation time and pattern; clear the three thing counts
// Leaf: ?ConvertFromOld@CFileFormatBrush@@QAEXPBVCOldFileFormatBrush@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0081E4F0, length 90 bytes; one caller, CReplaceSerialise<CFileFormatBrush, COldFileFormatBrush>::ConvertPreviousUnknownVersionUp 0x00825590.
// Callees: _snprintf @ 0x00BFEB96 (__cdecl, "%s" @ 0x012724BC).
// Shape: the 16-byte area is copied through two `lea` bases; the name's last byte is cleared from the `xor eax,eax` register that also feeds the three trailing zero stores;
// the two words at +0x35 / +0x39 are moved as dwords.
extern "C" int __cdecl _snprintf(char* buffer, unsigned int count, const char* format, ...);
#define FABLE_RETAIL_CFILEFORMATBRUSH
#define FABLE_RETAIL_CFILEFORMATBRUSH_CONVERTFROMOLD_ONE
#include "engine/CFileFormatBrush.h"

#pragma pack(push, 1)
class COldFileFormatBrush : public CBaseSerialise<COldFileFormatBrush, 1> {    // Ego_r.pdb, 61 bytes
public:
    C2DBoxI GameArea;                                  // +0x05
    char    ScriptName[32];                            // +0x15
    float   CreationTimeSeconds;                       // +0x35
    long    CreationPattern;                           // +0x39
};
#pragma pack(pop)

void CFileFormatBrush::ConvertFromOld(const COldFileFormatBrush* old_thing)
{
    GameArea = old_thing->GameArea;
    _snprintf(ScriptName, sizeof(ScriptName), "%s", old_thing->ScriptName);
    ScriptName[sizeof(ScriptName) - 1] = 0;
    CreationTimeSeconds = old_thing->CreationTimeSeconds;
    CreationPattern = old_thing->CreationPattern;
    NumberOfThingsToMove = 0;
    NumberOfThingsToDelete = 0;
    NumberOfThingsToAdd = 0;
}
