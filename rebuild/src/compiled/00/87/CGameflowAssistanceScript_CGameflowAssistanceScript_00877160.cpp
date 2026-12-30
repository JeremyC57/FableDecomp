// CTools::CTools(void* owner) -- store the owner, clear the three words at +4..+0xc and set the four tuning floats (0.12, 0.03, 0.2, 0.01)
// Leaf: ??0CTools@NCameraModes@@QAE@ABVCGameCameraManager@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00877160, length 64 bytes.
// Callees: none. Shape: `this` moved to eax, one zero register for the three clears, the floats stored as immediates, `ret 4`.
#define FABLE_RETAIL_NCAMERAMODES_CTOOLS_CTOR
#define FABLE_RETAIL_NCAMERAMODES_CTOOLS_ROLLING_AVERAGE        // CameraManager is a reference (both PDBs)
#define FABLE_RETAIL_NCAMERAMODES_CTOOLS_SCAN_THINGS_PASS30     // ScanThings is a std::vector
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE                  // declared only: its landed home is 0x004DF88A
#include "engine/CIntelligentPointer.h"
#include "engine/NCameraModes_CTools.h"

NCameraModes::CTools::CTools(const CGameCameraManager& camera_manager)
    : CameraManager(camera_manager)
{
    CameraMeshOffsetDistance = 0.12f;
    CameraCreatureOffsetDistance = 0.03f;
    CameraLandscapeOffsetDistance = 0.2f;
    CameraThemeOffsetDistance = 0.01f;
}
