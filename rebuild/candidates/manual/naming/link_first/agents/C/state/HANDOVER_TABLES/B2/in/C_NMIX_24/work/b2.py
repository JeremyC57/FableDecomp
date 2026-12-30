exec(open('b1.py').read().split("IP=")[0])
t=rd('004773f1'); a=t.index('// Class: engine/')
t=t[:a]+'''// Class: engine/CEngineLocalDetailLayerDef.h (Ego_r.pdb). It declares no copy constructor: this is the implicit one, its two vectors copied out of line.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_VECTOR_COPY_DECL_ONLY
#include "stlport/fable_containers.h"
#include "engine/CEngineLocalDetailLayerDef.h"
#pragma optimize("s", on)
// scaffolding, not retail: this instantiation only makes the compiler write the implicit copy constructor
template void std::_Construct<CEngineLocalDetailLayerDef, CEngineLocalDetailLayerDef>(CEngineLocalDetailLayerDef*, const CEngineLocalDetailLayerDef&);'''
t=t.replace('#pragma optimize("s", on)\n// CEngine','// CEngine'); wr('004773f1',t)
