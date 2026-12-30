// vector<CQuake>::_M_insert_overflow(CQuake* position, const CQuake& x, const __false_type&, unsigned int fill_len, bool atend) -- STLport non-POD growth of the camera manager's quake vector: allocate old + max(old, n), copy the head, place the n copies, copy the tail, free the old block
// Leaf: ?_M_insert_overflow@?$vector@VCQuake@CGameCameraManager@@V?$allocator@VCQuake@CGameCameraManager@@@std@@@std@@IAEXPAVCQuake@CGameCameraManager@@ABV34@ABU__false_type@2@I_N@Z
//
// Retail 0x0069D300, 208 bytes, thiscall `ret 14h`.
// Callees: malloc @ 0x00BFEA0E (the inline allocate, `len ? malloc(len * 48) : 0`), __uninitialized_copy @ 0x0069C8F0
//   (twice), _Construct @ 0x0069C860 (the fill_len == 1 arm; landed), __uninitialized_fill_n @ 0x0069C970, free @
//   0x00BFEA14 (the inline deallocate).
// Caller: CGameCameraManager::SetEarthquakeAt 0x00699560 (landed: `EarthQuakes.push_back(quake)` -> the overflow arm
//   with fill_len 1 and atend true).
// Shape: STLport 4.x verbatim, as the landed CSeaBodyDesc twin 0x0051C110: `old = size(); len = old + (max)(old,
//   fill_len)` (max by const reference: `lea ecx,[esp+24h] ; jb ; lea ecx,[esp+10h]`), the tag temporaries homed in
//   the atend argument slot (`lea ecx,[esp+28h]`), _M_clear = the trivial destroy loop (folds away) + `if (_M_start)
//   free(_M_start)`, then _M_set.  The three placement helpers are same-TU __declspec(noinline) bodies (declared-only
//   helpers move the tags into a frame byte).
// Element: Ego_r.pdb CGameCameraManager::CQuake (0x30 bytes; model as the landed _Construct 0x0069C860).
// Label: catalog "CGameCameraManager_ConstructQuakeEntry" is behavioural.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0069D300.
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CAIGAMECAMERABASE
#define FABLE_RETAIL_CGAMECAMERAMANAGER_FULL
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#include "engine/C3DVector.h"
#include "stlport/fable_containers.h"
#include "engine/CGameCameraManager.h"
typedef CGameCameraManager::CQuake TElem;
template void std::vector<TElem>::_M_insert_overflow(TElem*, const TElem&, const std::__false_type&, unsigned int, bool);
