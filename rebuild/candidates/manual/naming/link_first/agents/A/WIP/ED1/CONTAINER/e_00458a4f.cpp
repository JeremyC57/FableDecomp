#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE
#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY
#define FABLE_RETAIL_CGLOBALDEF_DTOR_IMPLICIT
#include "engine/CGlobalDef.h"
#include "engine/NSpeechGainManager.h"
namespace {
void Reference(CGlobalDef* p) { p->CGlobalDef::~CGlobalDef(); }
}
