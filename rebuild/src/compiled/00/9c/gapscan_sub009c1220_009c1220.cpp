// 009c1220 get
// Flags: default
// Leaf: ?get@?$scoped_ptr@VCRenderManager@@@boost@@QBEPAVCRenderManager@@XZ
#define FABLE_RETAIL_SCOPED_PTR
#include "boost/scoped_ptr.h"
class CRenderManager;
template CRenderManager* boost::scoped_ptr<CRenderManager>::get() const;
