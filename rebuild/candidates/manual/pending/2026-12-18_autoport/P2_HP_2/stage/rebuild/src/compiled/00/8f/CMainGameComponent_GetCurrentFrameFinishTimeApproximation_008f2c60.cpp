// Leaf: ?GetCurrentFrameFinishTimeApproximation@@YINPAUS@@@Z
#define FABLE_RETAIL_KRAKEN_ROAR
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#define FABLE_RETAIL_C3DVECTOR
#include "engine/C3DVector.h"
#include "engine/CCombatActionBase.h"
struct S; extern double __fastcall gcf_helper(S*);
struct S { char pad[0x118]; float f118; };
double __fastcall GetCurrentFrameFinishTimeApproximation(S* self){ return (double)(reinterpret_cast<const CCombatActionBase*>((self))->CCombatActionBase::GetFrameUpdateTime()) * self->f118; }