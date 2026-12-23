// CCountedPointer::CCountedPointer(T*) -- take ownership of a new pointee: a fresh count block (count 1, DeleteData, Data) when non-null (T = NCreatureMode::CModeHoverBase::CHoverAnim)
// Leaf: ??0?$CCountedPointer@VCHoverAnim@CModeHoverBase@NCreatureMode@@@@QAE@PAVCHoverAnim@CModeHoverBase@NCreatureMode@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x008EBE90, 78 bytes. Callees: the count block's DeleteFunc (indirect), operator delete 0x00BFE9BC.
// Was landed as _unattributed::CCountedPointer_008ebe90 (stand-in name).
// T = NCreatureMode::CModeHoverBase::CHoverAnim, proven by: NCreatureMode::CModeHoverBase::UpdateHoverAnim 0x008EA9F0 binds ??0?$CCountedPointer@VCHoverAnim@CModeHoverBase@NCreatureMode@@@@QAE@PAVCHoverAnim@...@Z and releases the pointer with ~CCountedPointer<CHoverAnim> 0x0073D630; Ego_r list<CCountedPointer<NCreatureMode::CModeHoverBase::CHoverAnim>>; FableWin.pdb (T*) ctor name.
// Member: the in-class (T*) constructor of engine/CCountedPointer.h, emitted out of line as its own COMDAT (`ret 4`); the count
//   block stores CCountedPointer<T>::DeleteData (its own COMDAT; T is only forward-declared here).
// Header port (DEF66, 2026-12-09, PRIORITY beh71 rest): the row-local class models are replaced by engine/NCreatureMode_CModeHoverBase.h and the STLport headers.
#define FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY   // only declared: DeleteData is 0x008EBDD0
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
#include "engine/NCreatureMode_CModeHoverBase.h"

template CCountedPointer<NCreatureMode::CModeHoverBase::CHoverAnim>::CCountedPointer(NCreatureMode::CModeHoverBase::CHoverAnim*);
