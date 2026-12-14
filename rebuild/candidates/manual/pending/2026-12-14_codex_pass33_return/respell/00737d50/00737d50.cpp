// Leaf: ??$__copy@PAV?$CIntelligentPointer@$$CBVCThing@@@@PAV1@H@std@@YIPAV?$CIntelligentPointer@$$CBVCThing@@@@PAV1@00ABUrandom_access_iterator_tag@0@PAH@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN

#include "rebuild_abi.h"
#include "fable_compiler.h"
#include "engine/CIntelligentPointer.h"
#define FABLE_RETAIL_STLP_COPY_NOINLINE
#include "stlport/fable_containers.h"
class CThing;
typedef CIntelligentPointer<const CThing> Handle;
template Handle* __fastcall std::__copy(Handle*,Handle*,Handle*,const std::random_access_iterator_tag&,int*);
