// Flags: /Gr
// Leaf: ??$__copy@PAVC2DLineF@@V?$back_insert_iterator@V?$list@VC2DLineF@@V?$allocator@VC2DLineF@@@std@@@std@@@std@@H@std@@YI?AV?$back_insert_iterator@V?$list@VC2DLineF@@V?$allocator@VC2DLineF@@@std@@@std@@@0@PAVC2DLineF@@0V10@ABUrandom_access_iterator_tag@0@PAH@Z
#define FABLE_RETAIL_STLP_BACK_INSERTER
#define FABLE_RETAIL_STLP_ORIGINAL_COPY_DISPATCH_PASS22
#define FABLE_RETAIL_STLP_COPY_NOINLINE
#define FABLE_RETAIL_STLP_COPY_GENERIC_INLINE
#define FABLE_RETAIL_C2DVECTOR
#include "stlport/fable_containers.h"
#include "engine/C2DLineF.h"
typedef std::list<C2DLineF> Lines;
typedef std::back_insert_iterator<Lines> Inserter;
namespace std {template Inserter __fastcall __copy(C2DLineF*,C2DLineF*,Inserter,const random_access_iterator_tag&,int*);}
