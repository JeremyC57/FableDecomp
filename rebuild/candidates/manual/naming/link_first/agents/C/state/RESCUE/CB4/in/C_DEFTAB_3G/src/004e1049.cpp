// CTavernGameDef::CTavernGameDef() -- base CSubDefClassBase(), own vtable, the four CDefString members = -1, the PrizeScores vector empty
// Leaf: ??0CTavernGameDef@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004E1049, 61 bytes.
// Name: Ego_r.pdb 0x004FBDBA, FableWin.pdb 0x01BB52F9. It stores the class table 0x012424BC (RTTI name CTavernGameDef).
// Class: engine/CTavernGameDef.h with the members and the virtual functions of the PDB class record, on the switches of Alloc 0x004E2D3B, so the table this unit writes has all 25 slots of Fable.exe.
// Inline-budget: #pragma inline_depth(0) round the scaffold DestroyOne only, set back directly after it -- the call of the implicit destructor in it stays a call and VC7.1 emits 0x004E108C, which retail has out of line; this constructor is compiled before it.
// Shape: the definition modules are compiled for size; the pragma stands behind the includes, so that inline functions of the headers keep the command line's setting.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE
#define FABLE_RETAIL_CTAVERNGAMEDEF_PRIZESCORES_VECTOR
#include "fable_string.h"
#include "engine/CTavernGameDef.h"
#pragma optimize("s", on)

CTavernGameDef::CTavernGameDef()
{
}

namespace {
// Fidelity: scaffolding, not retail: an explicit call makes VC7.1 emit the implicit destructor 0x004E108C, which ??_G 0x004E2D54 then calls as in retail. Never called.
#pragma inline_depth(0)
void DestroyOne(CTavernGameDef& def)
{
    def.CTavernGameDef::~CTavernGameDef();
}
#pragma inline_depth()
}
