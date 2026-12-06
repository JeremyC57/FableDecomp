// COpinionReactionManager::~COpinionReactionManager() -- destroy the opinion reaction manager: its debug creature pointer, the opinion-source list, the opinion-source pointer, the reaction list, then release its definition
// Leaf: ??1COpinionReactionManager@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004AC800, length 87 bytes, plain `ret`. Callers: the non-virtual ??_G 0x004ACA70 and the
//   CCountedPointer per-type deleter 0x004AD600, stored by CCountedPointer<COpinionReactionManager>::Reset 0x004ADAE0, which the world
//   setup calls at 0x004A740A on `new` (0x728 bytes) + COpinionReactionManager::COpinionReactionManager 0x007004B0 (landed).
// Identity: Ego_r.pdb 0x004B3890 / FableWin.pdb 0x01B5A750 ??1COpinionReactionManager@@QAE@XZ, user-declared public in both type
//   records (engine/COpinionReactionManager.h FABLE_RETAIL_COPINIONREACTIONMANAGER_DTOR). The body is empty: the member destructors
//   in reverse order are the compiler's.
// Callees: CBaseIntelligentPointer::~CBaseIntelligentPointer @ 0x00A01C10 (DebugCreature +0x720, PThingOpinionSource +0x714), the
//   opinion-source list's _List_base<CIntelligentPointer<const CThing> >::clear @ 0x0043F230 (out of line; the TU's ~list / ~_List_base
//   inline around it: the head word reloaded and null-tested before free @ 0x00BFEA14), the reaction list's
//   ~_List_base<CReactionMatch*> @ 0x004AB420 (out of line, clear inlined in it), then CDefPointer<const COpinionReactionManagerDef>'s
//   release (CDefPointeeBase slot 1 DeleteThis, the pointer zeroed).
// PRIORITY def19 (DEF18): was row-local CDefPointer / CDefPointeeBase / list stand-ins (made-up ??1CReactionMatchList@@QAE@XZ and
//   ?clear@COpinionSourceList@@QAEXXZ); now the shared engine/COpinionReactionManager.h (STLport lists of stlport/fable_containers.h,
//   default inlining, no list opt-in), so 0x004AB420 and 0x0043F230 keep one spelling each.
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_COPINIONREACTIONMANAGER_DTOR
#include "engine/COpinionReactionManager.h"

COpinionReactionManager::~COpinionReactionManager()
{
}
