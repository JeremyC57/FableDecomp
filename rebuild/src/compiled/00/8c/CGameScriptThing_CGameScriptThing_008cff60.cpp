// CGameScriptThing::CGameScriptThing(CWorld&) -- the empty script thing: no thing, default name, zero positions, the owning world
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008CFF60, length 123 bytes (padded to 128).
// Callees: CBaseClass::CBaseClass @ 0x0099A2D0, CBaseIntelligentPointer::CBaseIntelligentPointer @ 0x00A01B10,
//          CBaseIntelligentPointer::SetPItem @ 0x00A01B90 (NULL), CCharString::CCharString @ 0x0099E4B0 (x2),
//          CCharString::operator= @ 0x0099EFB0 from the static default name @ 0x013BAFCC.
// Vtables: CGameScriptThing 0x012852CC, CIntelligentPointer<CThing> 0x01238C6C.
// Shape: the +4/+8 zero words stored BEFORE the class vtable belong to a `__declspec(novtable)` CScriptThing base whose
// member has an inline constructor; the intelligent pointer is built by its (CThing*) constructor with NULL; the name
// assignment and the 64-bit UID clear are body statements (after the init list).
// Leaf: ??0CGameScriptThing@@AAE@AAVCWorld@@@Z
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CGAMESCRIPTTHING
#define FABLE_RETAIL_CGAMESCRIPTTHING_VIRTUALS
#define FABLE_RETAIL_CGAMESCRIPTTHING_INITFROMTHING
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/C3DVector.h"
#include "engine/CThing.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CGameScriptThing.h"
inline CScriptThing::CScriptThing() { }                  // both constructors of this class expand it
inline CScriptThing::~CScriptThing() { }                 // and the destructor expands this one
namespace { extern CCharString SThingNullName; }         // 0x013BAFCC (the default script-thing name)
CGameScriptThing::CGameScriptThing(CWorld& world)
    : PThing(0), ScriptCounter(0), Pos(0.0f, 0.0f, 0.0f), HomePos(0.0f, 0.0f, 0.0f), AngleXY(0.0f), World(&world)
{
    Name = SThingNullName;
    ThingUID = 0;
}

CGameScriptThing::CGameScriptThing(CWorld& world, const CThing& thing)   // 0x008D0250
    : ScriptCounter(0), Pos(0.0f, 0.0f, 0.0f), HomePos(0.0f, 0.0f, 0.0f), AngleXY(0.0f), World(&world)
{
    InitFromThing(thing);
}
