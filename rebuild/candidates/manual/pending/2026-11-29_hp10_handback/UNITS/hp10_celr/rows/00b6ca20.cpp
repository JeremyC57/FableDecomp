// CEngineLandscapeRenderer::GetConsoleEnableFunctionName() -- returns "EnableLandscape" as a CCharString
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B6CA20, oracle length 25 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane
//        (Wine + DDK 13.10.4035 cl.exe, 2026-10-13).
//
// Retail bytes:  push esi ; mov esi,[esp+8] ; push -1 ; push offset "EnableLandscape" ; mov ecx,esi ; call CCharString::CCharString(char*,long) ; mov eax,esi ; pop esi ; ret 4
// A CCharString returned by value: the hidden result slot (first stack argument) is constructed
// from the literal with length -1 (strlen) through the landed-trusted CCharString(char*, long)
// @ 0x0099EBF0 and its address is returned in eax; `this` is unused.
// Naming (HP10, 2026-11-29, RHP8-4 / RHP9-6): the CEngineComponent override at slot 9 of retail vftable 0x012A2B54 (rtti-vtables-full.tsv),
// Ego_r.pdb + FableWin.pdb ?GetConsoleEnableFunctionName@CEngineLandscapeRenderer@@UAE?AVCCharString@@XZ. The class comes from
// engine/CEngineLandscapeRenderer.h (retail branch) with its override-list opt-in FABLE_RETAIL_CENGINELANDSCAPERENDERER_VIRTUALS; the
// local stand-in CEngineLandscapeRenderer_Methods is gone.
// Leaf: ?GetConsoleEnableFunctionName@CEngineLandscapeRenderer@@UAE?AVCCharString@@XZ
#define FABLE_RETAIL_CENGINELANDSCAPERENDERER
#define FABLE_RETAIL_CENGINELANDSCAPERENDERER_VIRTUALS
#include "fable_string.h"
#include "engine/CEngineLandscapeRenderer.h"

CCharString CEngineLandscapeRenderer::GetConsoleEnableFunctionName()
{
    return CCharString("EnableLandscape", -1);
}
