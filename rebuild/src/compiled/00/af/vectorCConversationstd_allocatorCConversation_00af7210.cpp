// CArray<CEnginePrimitiveHandle>::~CArray(): destroy every element through its vtable slot 0 (flag arg 0, stride 8),
// then release the block. __fastcall this=ecx, no args.
// Leaf: ??1?$CArray@VCEnginePrimitiveHandle@@@@QAE@XZ
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_CARRAY_ORIGINAL_USER_SPECIAL_MEMBERS_PASS22
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_DTOR_DECL_ONLY
#include "engine/CArray.h"
#include "engine/CEnginePrimitiveHandle.h"

template CArray<CEnginePrimitiveHandle>::~CArray();
