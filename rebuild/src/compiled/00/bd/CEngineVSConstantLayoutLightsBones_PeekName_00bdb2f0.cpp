// Leaf: ?PeekName@CEngineVSConstantLayoutLightsBones@@UBE?AVCCharString@@XZ
// CEngineVSConstantLayoutLightsBones::PeekName @ 00bdb2f0
// Real __fastcall member returning CCharString by value: this in ecx (unused),
// hidden UDT return pointer on the stack ([esp+8] after push esi), ret 4.
// Retail: push esi; mov esi,[esp+8]; push -1; push offset "..."; mov ecx,esi;
//         call CCharString::ctor(const char*,long); mov eax,esi; pop esi; ret 4
// The layout name string lives at 0x12a7d0c (pushed as an immediate offset).
// Literal (NF418, 2026-11-25): was extern data `kLayoutName` (table ?kLayoutName@@3PADA -> 0x012A7D0C); now spelled at the use site:
//   "LayoutLightsBones", retail's pooled literal at 0x012A7D0C (/GF-merged ??_C@, NF418 CLASSIFICATION.tsv).
// Header port (NF546, 2026-11-30; PLAN2 P5a, NF524 port_onto_header / R522-7): the row-local model replaced by the shared
//   engine/CEngineVSConstantLayoutLightsBones.h (opt-ins FABLE_RETAIL_CCHARSTRING FABLE_RETAIL_CVERTEXSHADERCONSTANTLAYOUT FABLE_RETAIL_CENGINEVSCONSTANTLAYOUTLIGHTSBONES); the member is defined on the real class as the header declares it (NF533-1), the PDB
//   spelling ?PeekName@CEngineVSConstantLayoutLightsBones@@UBE?AVCCharString@@XZ.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CVERTEXSHADERCONSTANTLAYOUT
#define FABLE_RETAIL_CENGINEVSCONSTANTLAYOUTLIGHTSBONES
#include "fable_string.h"
#include "engine/CEngineVSConstantLayoutLightsBones.h"

CCharString CEngineVSConstantLayoutLightsBones::PeekName() const
{
    return CCharString("LayoutLightsBones", -1);
}
