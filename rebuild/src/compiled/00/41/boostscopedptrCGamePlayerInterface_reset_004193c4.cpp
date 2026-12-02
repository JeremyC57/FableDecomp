// boost::scoped_ptr<CGamePlayerInterface>::reset
// Leaf: ?reset@?$scoped_ptr@VCGamePlayerInterface@@@boost@@QAEXPAVCGamePlayerInterface@@@Z
// Flags: /Os
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_EXPRESSION_FRAME
#define FABLE_RETAIL_CDISKFILEWIN32
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_SCOPED_PTR_RESET
class CEnginePrimitivePrepareInfo;
#include "engine/CGamePlayerInterface.h"
#include "boost/scoped_ptr.h"

template void boost::scoped_ptr<CGamePlayerInterface>::reset(CGamePlayerInterface*);
