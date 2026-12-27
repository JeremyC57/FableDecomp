#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CANIMATIONENTRY_DTOR_SIZE_BODY
#include "stlport/fable_containers.h"
#include "engine/CAnimationEntry.h"
struct P { unsigned long first; CAnimationEntry second; P() : first(0), second() { } };
struct CV { P* a; P* b; P* c; void resize(unsigned int n, const P& v); void resize(unsigned int n); };
void CV::resize(unsigned int n) { resize(n, P()); }
