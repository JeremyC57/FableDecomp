// Leaf: _$E4
// CSalSwBaseVoice's two static scratch buffers (GameCODA SDK 2.10 SalSwBaseVoice.cpp): their definitions, which VC7.1 compiles into the
// dynamic initializers and atexit destructor thunks of this translation unit.
// Rows (one source, R-NFB2-2: the four static-storage rows become the SDK static definitions; names as the SDK object SalSwBaseVoice.obj):
//   0x01224BE0 _$E1  m_FormatBuffer (0x0143BF88): ??0CSalSwBuffer (0x00C5D0A0) on it, then atexit(_$E2)
//   0x0122AE40 _$E2  m_FormatBuffer's destructor thunk: mov ecx,&m_FormatBuffer ; jmp ??1CSalSwBuffer (0x00C3E4C0)
//   0x01224C00 _$E4  m_ProcessBuffer (0x0143BF68): ??0CSalSwBuffer on it, then atexit(_$E5)
//   0x0122AE50 _$E5  m_ProcessBuffer's destructor thunk
// Definition order = the SDK object's initializer order (_$E1 m_FormatBuffer before _$E4 m_ProcessBuffer; _$S3 / _$S6 are the guard-less
// atexit slots). The SDK build inlines ~CSalSwBuffer into _$E2 / _$E5; retail calls the out-of-line copy, which the default (non-inline)
// header declaration reproduces. m_ProcessBuffer is private and m_FormatBuffer protected (SDK mangling `0` / `1`); a namespace-scope
// definition of a static member is allowed whatever its access.
// Was: a row-local CStatic_00c5d0a0 g_CStatic_00c5d0a0_0143bf68 / _0143bf88 (initializers) and AutoTinyThunkTarget casts (thunks).
#define FABLE_RETAIL_CSALSWBUFFER_STATIC_CTOR_PASS30
#define FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS
#define FABLE_RETAIL_CSALSWBUFFER_ISEMPTY
#define FABLE_RETAIL_CSALSW_UPDATE_PASS30
#include "engine/CSalSwBaseVoice.h"

CSalSwBuffer CSalSwBaseVoice::m_FormatBuffer;
CSalSwBuffer CSalSwBaseVoice::m_ProcessBuffer;
