// std::list<CCountedPointer<NCreatureMode::CModeHoverBase::CHoverAnim>>::push_back(const value_type& value) -- append a shared counted-pointer node.
// Leaf: ?push_back@?$list@V?$CCountedPointer@VCHoverAnim@CModeHoverBase@NCreatureMode@@@@V?$allocator@V?$CCountedPointer@VCHoverAnim@CModeHoverBase@NCreatureMode@@@@@std@@@std@@QAEXABV?$CCountedPointer@VCHoverAnim@CModeHoverBase@NCreatureMode@@@@@Z
// Identity: proven; own CModeHoverBase::UpdateHoverAnim008ea9f0 calls AnimQueue; exact PDB nested CHoverAnim list type. Actual original STLport _List_base/rebound-node proxy, _List_iterator/usercopy and protected _M_insert(iterator,constT&) with original placement copy/link order. True countedpointer two words and original CCPPointerInfo12 RefCount/fastcallDeleteFunc/Data; no nonexistent CCPPointerInfo::Release or truncated count-only object. Outer classes naming scopes only, no layout/sizeof claims. Own storeddeleter00cdee00 consumesECX, matching actual fastcall pointer type.
// Layout: genuine original list/node storage and non-POD counted-pointer special members; node16/sentinel4 native.
// Header port (DEF66, 2026-12-09, PRIORITY beh71 rest): the row-local class models are replaced by engine/NCreatureMode_CModeHoverBase.h and the STLport headers.
#define FABLE_RETAIL_STLP_LIST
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

template void std::list<CCountedPointer<NCreatureMode::CModeHoverBase::CHoverAnim> >::push_back(const CCountedPointer<NCreatureMode::CModeHoverBase::CHoverAnim>&);
