#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
// Leaf: ??4?$pair@W4EGameAction@@V?$CCountedPointer@$$CBVCInputTypeBase@@@@@std@@QAEAAU01@ABU01@@Z
// Flags: /Gr
#define FABLE_RETAIL_EXPRESSION_FRAME
#define FABLE_RETAIL_CDISKFILEWIN32
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_SORT_FASTCALL
class CEnginePrimitivePrepareInfo;
#include "engine/CGamePlayerInterface.h"
typedef std::pair<EGameAction,CCountedPointer<const CInputTypeBase> > Entry;
typedef CKeyPairCompareLess<EGameAction,CCountedPointer<const CInputTypeBase> > Order;
namespace {
typedef Entry& (Entry::*Assign)(const Entry&);
static Assign const& assignment=&Entry::operator=;
}
