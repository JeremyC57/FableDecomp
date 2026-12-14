// Leaf: ??0CBaseClassNonCopyable@@IAE@XZ
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CAFILE
#define FABLE_RETAIL_CAFILE_NOVTABLE
#define FABLE_RETAIL_CAFILE_DTOR_DECL_ONLY
#define FABLE_RETAIL_CBASECLASS_INLINE_DESTRUCTOR_PASS32
#include "engine/CAFile.h"

inline CBaseClassNonCopyable::~CBaseClassNonCopyable() {}
inline CBaseClass::CBaseClass() {}
CBaseClassNonCopyable::CBaseClassNonCopyable() {}
inline CAFile::~CAFile() {}

namespace {
template<class T> void destroy(T* object) { object->T::~T(); }
template void destroy<CAFile >(CAFile*);
}
