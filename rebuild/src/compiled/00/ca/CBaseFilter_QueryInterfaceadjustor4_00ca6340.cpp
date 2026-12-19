// CBaseFilter::QueryInterface`adjustor{4}': DirectShow base classes (strmbase) vendor library code, not Fable source (grade toolchain_library).
// Vendor-library: strmbase-dxsdk-sum2004(BaseClasses/renbase.cpp) ?QueryInterface@CBaseFilter@@W3AGJABU_GUID@@PAPAX@Z -- 10 bytes verified against Fable.exe 0x00CA6340
//
// Retail 0x00CA6340 (10 bytes) is the .text section (COMDAT, /Gy) defining ?QueryInterface@CBaseFilter@@W3AGJABU_GUID@@PAPAX@Z in BaseClasses/renbase.cpp of the DirectX 9.0c SDK
// Summer 2004 (dxsdk_sum2004.exe, Samples\C++\DirectShow\BaseClasses, unmodified), compiled by cl 13.10.3077 with the
// recorded flags /O2 /W3 /MD /GS /EHsc /Gz /GF /Gy /DNDEBUG /D_MBCS /D_LIB /D_WIN32_DCOM /DWINVER=0x400 /DWIN32 /DUNICODE
// (tools/decomp_pipeline/libsig/vendor_libs.tsv). What it is: the `this -= 4` adjustor thunk for CBaseFilter::QueryInterface 0x00CA62D0 in the IAMovieSetup vtable (renbase.cpp TU).
// Owner direction (2026-11-08): third-party code is isolated, identified and linked from its unmodified source, not
// rewritten by hand. The build compiles the vendor TU; nothing here is compiled and there is no body to write.
// Proof: python3 tools/decomp_pipeline/libsig/lib_verify.py 00ca6340 -> MATCH (the claim line above; the vendor scan leaves this byte-shared
// section unassigned in vendor_signatures.tsv); source tree:
// tools/decomp_pipeline/libsig/fetch_vendor_libs.py strmbase-dxsdk-sum2004; docs/pipeline/LIBRARY_SIGNATURES.md "Vendor libraries".
