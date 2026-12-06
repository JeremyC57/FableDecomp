// CPersistContext::Transfer<CCharString>(const char* name, CCharString& value) -- transfer a string with an empty default
// Leaf: ??$Transfer@VCCharString@@@CPersistContext@@QAEXPBDAAVCCharString@@@Z
// Respell (agent BEH28, 2026-12-06; BEH27 HELD scope 2): was the non-template ?Transfer@CPersistContext@@QAEXPBDAAVCCharString@@@Z (in no PDB
//   set as a non-template). Ego_r.pdb 0x0040DAD0 + FableWin.pdb 0x01895D30 ??$Transfer@VCCharString@@@CPersistContext@@QAEXPBDAAVCCharString@@@Z,
//   the member template instantiation (engine/CPersistContext.h _NAMED_DEFAULTS: `Transfer(name, value, GetDefaultVal<T>())`), the spelling the
//   landed binder 0x006E0730 already binds. Object scan (agent BEH28): retail has 49 calls to 0x00411010 in 17 functions, all landed; every one
//   declares Transfer(const char*, T&) only as the member template (the shared header or a local `template<class T>` model), none as a
//   non-template, so the respell splits no binder.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00411010, length 76 bytes (+ int3 padding), `ret 8`.
// Callees: CCharString::CCharString() @ 0x0099E4B0, CCharString::CCharString(const CCharString&) @ 0x0099EC30, CCharString::~CCharString()
//   @ 0x0099EAE0 (twice), ??$Transfer@VCCharString@@@CPersistContext@@QAEXPBDAAVCCharString@@ABV1@@Z @ 0x004109A0.
// Shape: GetDefaultVal<CCharString> returns a named local (no NRVO in VC7.1): the local is built, copied into the argument temporary and
//   destroyed, then the 3-argument Transfer, then the temporary destroyed. Port: the local CPersistContext / CCharString models replaced by the
//   shared headers, as the landed CWideString twin 0x00411060 (explicit instantiation of the header's member template).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CPERSISTCONTEXT
#define FABLE_RETAIL_CPERSISTCONTEXT_NAMED_DEFAULTS
#define FABLE_RETAIL_CPERSISTCONTEXT_GETDEFAULTVAL_BODY
#define FABLE_RETAIL_CPERSISTTRAITS
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#include "fable_string.h"
#include "engine/CMemoryDataInputStream.h"
#include "engine/CDataOutputStream.h"
#include "engine/CPersistContext.h"
#include "engine/CPersistTraits.h"

template void CPersistContext::Transfer<CCharString>(const char* name, CCharString& value);
