// CCountedPointer<NCreatureMode::CModeHoverBase::CHoverAnim>::DeleteData(void* data) -- the counted-pointer deleter: destroy the hover animation record (its CCharString at +4) and free it, ignoring null
// Leaf: ?DeleteData@?$CCountedPointer@VCHoverAnim@CModeHoverBase@NCreatureMode@@@@SIXPAX@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008EBDD0, length 26 bytes. Callees: CCharString::~CCharString @ 0x0099EAE0, operator delete @ 0x00BFE9BC.
// Name (DEF66, 2026-12-09, PRIORITY beh71 rest): Ego_r.pdb ?DeleteData@?$CCountedPointer@VCHoverAnim@CModeHoverBase@NCreatureMode@@@@SIXPAX@Z; the only reference
//   is the count block built by CCountedPointer<CHoverAnim>(T*) 0x008EBE90, whose landed row binds this spelling here. Was
//   ?DeleteObject@SCountedNamedRecord_008ebdd0@@SIXPAU1@@Z on a row-local record {long, CCharString} ("the record type is not identified").
// Header port: engine/CCountedPointer.h's DeleteData (`delete static_cast<T*>(data)`) explicitly instantiated; T is the nested CHoverAnim of
//   engine/NCreatureMode_CModeHoverBase.h (opt-in FABLE_RETAIL_CMODEHOVERBASE_HOVERANIM: Ego_r record, 12 bytes, CCharString AnimName at +4).
#define FABLE_RETAIL_CMODEHOVERBASE_HOVERANIM
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CMODEBASE_VIRTUALS
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CTCCreatureModeManager.h"
#include "engine/EAnimUpdateMode.h"
class CAnimationEntry;                                                     // engine/CAnimationEntry.h (only its address is stored)
#include "engine/NCreatureMode_CModeHoverBase.h"

template void FABLE_FASTCALL CCountedPointer<NCreatureMode::CModeHoverBase::CHoverAnim>::DeleteData(void*);
