// CRendererPosPassThru::~CRendererPosPassThru: DirectShow base classes (strmbase) vendor library code, not Fable source (grade toolchain_library).
// Vendor-library: strmbase-dxsdk-sum2004(BaseClasses/ctlutil.cpp) ??1CRendererPosPassThru@@UAE@XZ -- 34 bytes verified against Fable.exe 0x00CAFD90
//
// Retail 0x00CAFD90 (34 bytes) is the .text section (COMDAT, /Gy) defining ??1CRendererPosPassThru@@UAE@XZ in BaseClasses/ctlutil.cpp of the DirectX 9.0c SDK
// Summer 2004 (dxsdk_sum2004.exe, Samples\C++\DirectShow\BaseClasses, unmodified), compiled by cl 13.10.3077 with the
// recorded flags /O2 /W3 /MD /GS /EHsc /Gz /GF /Gy /DNDEBUG /D_MBCS /D_LIB /D_WIN32_DCOM /DWINVER=0x400 /DWIN32 /DUNICODE
// (tools/decomp_pipeline/libsig/vendor_libs.tsv). What it is: ctlutil.h CRendererPosPassThru's implicit destructor: DeleteCriticalSection on m_PositionLock (CCritSec), then the CPosPassThru / CMediaPosition teardown (~CMediaPosition 0x00CAEFB0).
// Replaces the old local-struct row CLockedAudioObject00cafd90_CLockedAudioObject00cafd90_00cafd90.cpp (CLockedAudioObject00cafd90::~CLockedAudioObject00cafd90, a label propagated across byte-identical bodies).
// Owner direction (2026-11-08): third-party code is isolated, identified and linked from its unmodified source, not
// rewritten by hand. The build compiles the vendor TU; nothing here is compiled and there is no body to write.
// Proof: python3 tools/decomp_pipeline/libsig/lib_verify.py 00cafd90 -> MATCH (the claim line above); source tree:
// tools/decomp_pipeline/libsig/fetch_vendor_libs.py strmbase-dxsdk-sum2004; docs/pipeline/LIBRARY_SIGNATURES.md "Vendor libraries".
