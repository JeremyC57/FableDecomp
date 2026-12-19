// CBaseMediaFilter::NonDelegatingQueryInterface: DirectShow base classes (strmbase) vendor library code, not Fable source (grade toolchain_library).
// Vendor-library: strmbase-dxsdk-sum2004(BaseClasses/amfilter.cpp) ?NonDelegatingQueryInterface@CBaseMediaFilter@@UAGJABU_GUID@@PAPAX@Z -- 98 bytes verified against Fable.exe 0x00CAA7F0
//
// Retail 0x00CAA7F0 (98 bytes) is the .text section (COMDAT, /Gy) defining ?NonDelegatingQueryInterface@CBaseMediaFilter@@UAGJABU_GUID@@PAPAX@Z in BaseClasses/amfilter.cpp of the DirectX 9.0c SDK
// Summer 2004 (dxsdk_sum2004.exe, Samples\C++\DirectShow\BaseClasses, unmodified), compiled by cl 13.10.3077 with the
// recorded flags /O2 /W3 /MD /GS /EHsc /Gz /GF /Gy /DNDEBUG /D_MBCS /D_LIB /D_WIN32_DCOM /DWINVER=0x400 /DWIN32 /DUNICODE
// (tools/decomp_pipeline/libsig/vendor_libs.tsv). What it is: amfilter.cpp `STDMETHODIMP CBaseMediaFilter::NonDelegatingQueryInterface(REFIID, void**)`: IMediaFilter, IPersist, else CUnknown::NonDelegatingQueryInterface 0x00CACCB0 (GetInterface 0x00CACBE0); the landed rows after it are CBaseMediaFilter's SetSyncSource / GetSyncSource / Run (0x00CAA860..).
// Owner direction (2026-11-08): third-party code is isolated, identified and linked from its unmodified source, not
// rewritten by hand. The build compiles the vendor TU; nothing here is compiled and there is no body to write.
// Proof: python3 tools/decomp_pipeline/libsig/lib_verify.py 00caa7f0 -> MATCH (the claim line above; the vendor scan leaves this byte-shared
// section unassigned in vendor_signatures.tsv); source tree:
// tools/decomp_pipeline/libsig/fetch_vendor_libs.py strmbase-dxsdk-sum2004; docs/pipeline/LIBRARY_SIGNATURES.md "Vendor libraries".
