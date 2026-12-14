// Leaf: ??0CEngineSubPrimitiveText@@QAE@PAVCEngineInternalPrimitiveText@@@Z
// Flags: /O2 /Oy /W3
// FableWin 02EBF220 and the complete type in CEngineSubPrimitiveText.h.
#define FABLE_RETAIL_PASS22_PRIMITIVE_IMPLICIT_DESTRUCTORS
#define FABLE_RETAIL_CENGINESUBPRIMITIVEBASE_PORTABLE_NEW_PASS23
#define FABLE_RETAIL_PROJECT_TEXT_PASS27
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_ATTACHED
#include "engine/CEngineInternalPrimitiveText.h"
#include "engine/CEngineSubPrimitiveText.h"
CEngineSubPrimitiveText::CEngineSubPrimitiveText(CEngineInternalPrimitiveText* parent)
    : CEngineSubPrimitiveBase(parent) {}
