// CArenaWaveDef::Copy(const CDefClassBase* other) -- copy every member of another CArenaWaveDef
// Leaf: ?Copy@CArenaWaveDef@@UAEXPBVCDefClassBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00F25F50, 5 bytes: a jump to the assignment 0x00F25F60.
// Name: Ego_r.pdb 0x00CFAE10 and FableWin.pdb 0x03B5C640. Slot 19 of the class table 0x012FB2F0.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_ARENA_WAVE_ASSIGNMENT_DECL_PASS29
#include "engine/CArenaWaveDef.h"

void CArenaWaveDef::Copy(const CDefClassBase* other)
{
    *this = *static_cast<const CArenaWaveDef*>(other);
}
