// Flags: /O2 /Oy /W3 /Os
// Leaf: ??0?$_Vector_base@VCCompositeBlendDesc@@V?$allocator@VCCompositeBlendDesc@@@std@@@std@@QAE@IABV?$allocator@VCCompositeBlendDesc@@@1@@Z
#include "fable_compiler.h"
#include "engine/CCompositeBlendDesc.h"
#include "stlport/fable_containers.h"
template std::_Vector_base<CCompositeBlendDesc,std::allocator<CCompositeBlendDesc> >::_Vector_base(unsigned,const std::allocator<CCompositeBlendDesc>&);
