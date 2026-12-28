// std::vector<CArray<unsigned short>>::_M_fill_insert(pointer,unsigned int,const value_type&) -- Insert independent copies of nested arrays.
// Leaf: ?_M_fill_insert@?$vector@V?$CArray@G@@V?$allocator@V?$CArray@G@@@std@@@std@@QAEXPAV?$CArray@G@@IABV3@@Z
// Flags: /Gr
// Identity: proven. Own CTriangleStripifier2::BuildVertexAndPolyMaps00f3e6b0 calls both target fills. Original PDB signature has CArray<CArray<long>> and CArray<CArray<unsigned short>> output maps; full inner vector assignment callees00454886/00f3b640 and copy constructors00514160/00a87090 establish scalar widths and genuine template identity. First copy is inherited vector<long>, second explicit original CArray<unsigned short> copy; inner destructor frees its data through CRT free.
// Layout: outer vector12 and inner CArray/vector12 with genuine base/proxy inheritance: engine/CArray.h and the shared STLport vector.
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_ASSIGN
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#include "engine/CArray.h"
template void std::vector<CArray<unsigned short> >::_M_fill_insert(CArray<unsigned short>*, unsigned int, const CArray<unsigned short>&);
