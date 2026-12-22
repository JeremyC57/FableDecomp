// Leaf: ??$__copy@PBEV?$back_insert_iterator@V?$CArray@E@@@std@@H@std@@YI?AV?$back_insert_iterator@V?$CArray@E@@@0@PBE0V10@ABUrandom_access_iterator_tag@0@PAH@Z
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#define FABLE_RETAIL_STLP_BACK_INSERTER
#define FABLE_RETAIL_STLP_COPY_GENERIC_INLINE
#define FABLE_RETAIL_STLP_ORIGINAL_COPY_DISPATCH_PASS22
#define FABLE_RETAIL_STLP_COPY_NOINLINE
#include "stlport/fable_containers.h"
#include "engine/CArray.h"
typedef std::back_insert_iterator<CArray<unsigned char> > CByteInserter;
template CByteInserter __fastcall std::__copy<const unsigned char*, CByteInserter, int>(const unsigned char*, const unsigned char*, CByteInserter, const std::random_access_iterator_tag&, int*);
