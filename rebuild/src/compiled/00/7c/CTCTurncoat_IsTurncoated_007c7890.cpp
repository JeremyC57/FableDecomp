// CTCTurncoat::IsTurncoated()
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007C7890, oracle length 39 bytes.
// Grade: landed -- byte-exact (MATCH/RELOCATION_MATCH) and behaviour PASS under the Linux lane
//        (Wine + DDK 13.10.4035 cl.exe, 2026-10-13); the lander's winning pragma, if any, heads the file.
//
// Retail bytes:  mov al,[ecx+2Ch] ; test al,al ; je F ; mov eax,[ecx+14h] ; mov dl,[eax+25h] ; test dl,dl ; je F ; fld [ecx+10h] ; fcomp [ecx+48h] ; fnstsw ax ; test ah,1 ; jne F ; mov eax,1 ; ret ; F: xor eax,eax ; ret
// engine/CTCTurncoat.h (PDB): +0x10 CurrentTurncoatedness, +0x14 PDef_Object, +0x2C
// TurncoatOverride; CreatureTurncoatResistance is at +0x48 in retail (PDB +0x4C: the
// TurncoatStageEffects vector before it is 4 bytes smaller in the shipped build). A creature is
// turncoated when the override flag is on, its def allows it (+0x25) and its turncoatedness has
// reached its resistance. The result is a 32-bit 1/0.
// Layout note: in the shipped binary a std::vector / CArray / map / set / CVectorMap is 4 bytes
// smaller than in Ego_r.pdb (the editor build carries an extra word per container) and a
// std::list is 8 bytes smaller (retail keeps only the head pointer; the PDB list is 0xC bytes).
// A retail std::vector is {first, last, end} with `first` at +0. Members after such containers
// therefore sit earlier than the generated engine header says: 4 bytes per vector/map/set/CArray
// and 8 bytes per list that precede them.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/007c7890 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?IsTurncoated@CTCTurncoat@@QBE_NXZ
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CTCTURNCOAT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_PACKED
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/C3DVector.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CTCBase.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CTurncoatDef.h"
#include "engine/CTCTurncoat.h"

bool CTCTurncoat::IsTurncoated() const
{
    return TurncoatOverride && PDef->Turncoatable && CurrentTurncoatedness >= CreatureTurncoatResistance;
}
