#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINVENTORYDEF_DTOR_DECL
#include "engine/CInventoryDef.h"
class FableVt5Probe : public CInventoryDef { public: ~FableVt5Probe(); virtual void FableVtPlanted(); };
FableVt5Probe::~FableVt5Probe() { }
void FableVt5Probe::FableVtPlanted() { }
