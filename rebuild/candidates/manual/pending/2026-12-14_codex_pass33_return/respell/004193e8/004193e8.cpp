// Leaf: ?reset@?$scoped_ptr@VCWorld@@@boost@@QAEXPAVCWorld@@@Z
// Flags: /O2 /Oy /W3 /Os
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_SCOPED_PTR_RESET
#include "engine/CWorld.h"
#include "boost/scoped_ptr.h"

template void boost::scoped_ptr<CWorld>::reset(CWorld*);
