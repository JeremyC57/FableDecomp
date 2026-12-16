// CEngineWaterRenderer::GetConsoleEnableFunctionName() -- returns "EnableWater" as a CCharString
// Leaf: ?GetConsoleEnableFunctionName@CEngineWaterRenderer@@UAE?AVCCharString@@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B7ED80, oracle length 25 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane
//        (Wine + DDK 13.10.4035 cl.exe, 2026-10-13).
//
// Retail bytes:  push esi ; mov esi,[esp+8] ; push -1 ; push offset "EnableWater" ; mov ecx,esi ; call CCharString::CCharString(char*,long) ; mov eax,esi ; pop esi ; ret 4
// A CCharString returned by value: the hidden result slot (first stack argument) is constructed
// from the literal with length -1 (strlen) through the landed-trusted CCharString(char*, long)
// @ 0x0099EBF0 and its address is returned in eax; `this` is unused.
// Naming (P4A_E3B, E3): the self moves onto the RTTI class: ?GetConsoleEnableFunctionName@CEngineWaterRenderer@@UAE?AVCCharString@@XZ
//   (vftable 0x012A3364 slot 9, retail RTTI .?AVCEngineWaterRenderer@@; Ego_r + FableWin name sets), the virtual of
//   engine/CEngineWaterRenderer.h under FABLE_RETAIL_CENGINEWATERRENDERER. Was the row-local CEngineWaterRenderer_Methods; the body is unchanged.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CENGINEWATERRENDERER
#include "engine/CEngineWaterRenderer.h"

CCharString CEngineWaterRenderer::GetConsoleEnableFunctionName()
{
    return CCharString("EnableWater", -1);
}
