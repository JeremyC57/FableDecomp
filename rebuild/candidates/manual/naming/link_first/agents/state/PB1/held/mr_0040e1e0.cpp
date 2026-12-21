// _global::GetDefaultVal<CCharString>() -- default value of a CCharString setting: default-construct a local string and return a copy of it
// Leaf: ??$GetDefaultVal@VCCharString@@@CPersistContext@@KI?AVCCharString@@XZ
// Name fix (PB1, kit PB1_MAPRESP_1): self respelt from the free function ??$GetDefaultVal@VCCharString@@@@YI?AVCCharString@@XZ to the
//   Ego_r.pdb / FableWin.pdb protected static member template ??$GetDefaultVal@VCCharString@@@CPersistContext@@KI?AVCCharString@@XZ (symbol
//   map P2) that nine landed callers already bind. The row is the copy owner 0x00409FD0's own declarations plus an explicit instantiation
//   (FZ2 decls-only form); comdat_cmp IDENTICAL to 0x00409FD0's pick-any copy.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0040E1E0, 39 bytes. Callees: CCharString::CCharString()
// 0x0099E4B0, CCharString::CCharString(const CCharString&) 0x0099EC30, CCharString::~CCharString
// 0x0099EAE0 (manifest label `_Cons_val<...CParticleMorphs::CEntry...>` is propagated).
//
// Retail bytes:  push ecx ; push esi ; mov esi,ecx ; lea ecx,[local] ; call CCharString() ;
//   lea eax,[local] ; push eax ; mov ecx,esi ; call CCharString(const CCharString&) ;
//   lea ecx,[local] ; call ~CCharString ; mov eax,esi ; pop esi ; pop ecx ; ret
// The generic `template <class T> T GetDefaultVal() { T value; return value; }`: VC7.1 has no
// named-return-value optimisation, so the named local is copy-constructed into the hidden result
// (which a no-argument __fastcall receives in ecx) and then destroyed. 16 call sites
// (0x00CDC225 .. 0x00F2FC90).
#define FABLE_RETAIL_CCHARSTRING_GETASCHARARRAY_NULLRETURN
#define FABLE_RETAIL_CUSERPROFILEMANAGER_PASS22_DEFAULTS
#define FABLE_RETAIL_CUSERPROFILEMANAGER_PASS22_STATE
#define FABLE_RETAIL_CUSERPROFILEMANAGER_VIDEODEFAULTS
#define FABLE_RETAIL_STLP_QUEUE
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_CPERSISTCONTEXT_STRINGSAVE
#define FABLE_RETAIL_CDATAOUTPUTSTREAM_WRITESTRING
#define FABLE_RETAIL_CDATAOUTPUTSTREAM_ZLIB
#define FABLE_RETAIL_CMEMORYDATAOUTPUTSTREAM_RESERVESIZE
#define FABLE_RETAIL_CCRC_PASS22_BODY
#define FABLE_RETAIL_CRC32TAB_PASS29                  
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CUSERPROFILEMANAGER
#define FABLE_RETAIL_CPERSISTCONTEXT
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_CMEMORYDATAOUTPUTSTREAM
#define FABLE_RETAIL_CAFILE
#include "fable_string.h"
#include "fable_user_profile.h"
#include "engine/CPersistContext.h"
#include "engine/CDataOutputStream.h"
#include "engine/CMemoryDataOutputStream.h"
#include "engine/CAFile.h"
#include "engine/CCRC.h"
CCharString FABLE_FASTCALL GFIntToCharString(long value);
template<class T> inline void CPersistContext::Transfer(const char* name, T& value) { Transfer(name, value, GetDefaultVal<T>()); }
template<class T> inline T FABLE_FASTCALL CPersistContext::GetDefaultVal() { T value = T(); return value; }

// Explicit instantiation of the shared-header template body: emits the pick-any COMDAT retail 0x0040E1E0 is.
template CCharString __fastcall CPersistContext::GetDefaultVal<CCharString>();