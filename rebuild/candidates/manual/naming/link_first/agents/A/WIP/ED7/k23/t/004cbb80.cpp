#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#include "stlport/fable_containers.h"
#include "engine/CIntelligentPointer.h"
class CThing;
class CTCBase;
typedef std::pair<CIntelligentPointer<CThing>, CTCBase*> TComponentToRemove;
template TComponentToRemove::pair(const CIntelligentPointer<CThing>&, CTCBase* const&);
