// CSalRenderPanMMX::`scalar deleting destructor'(unsigned int) -- ~CSalRenderPanMMX 0x00C555A0, then CodaFree when bit 0 of the flags is set; returns this
// Leaf: ??_GCSalRenderPanMMX@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C55580, 30 bytes, thiscall, `ret 4`
// Name: GameCODA 2.10 SDK CODAApi.lib SalSw3DVoice.obj defines this symbol (one source, descriptive_names line). Identity: slot 0 of vftable
//   0x012B8AB4, which the landed constructor of the class stores. Was the shared stand-in ?CLandscapeBackgroundPatch_vector_deleting_destructor@@...
// Callees: ~CSalRenderPanMMX 0x00C555A0 (implicit, landed), CodaFree 0x00C3C370 through CCodaObjectBase::operator delete (inline).
// Model: engine/CSalRenderPanMMX.h with the opt-ins of the landed destructor row 0x00C555A0.
// Flags: /O2 /Oy /W3 /EHsc
#define FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23
#define FABLE_RETAIL_CSALRENDER_MEMBERS
#include "engine/CSalRender.h"
#include "engine/CSalRenderPanMMX.h"
// Fidelity: scaffolding, not retail: never called, makes the compiler emit the class table and with it the deleting destructor. CSalSw3DVoice::CreateRenderer 0x00C55270 creates the object so.
namespace {
CSalRender* Fable_Create_00c55580() { return new CSalRenderPanMMX; }
}
