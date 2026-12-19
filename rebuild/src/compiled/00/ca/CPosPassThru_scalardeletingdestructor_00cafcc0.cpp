// CPosPassThru::`scalar deleting destructor': DirectShow base classes (strmbase) vendor library code, not Fable source (grade toolchain_library).
// Vendor-library: strmbase-dxsdk-sum2004(BaseClasses/ctlutil.cpp) ??_GCPosPassThru@@UAEPAXI@Z -- 30 bytes verified against Fable.exe 0x00CAFCC0
//
// Retail 0x00CAFCC0 (30 bytes) is the .text section (COMDAT, /Gy) defining ??_GCPosPassThru@@UAEPAXI@Z in BaseClasses/ctlutil.cpp of the DirectX 9.0c SDK
// Summer 2004 (dxsdk_sum2004.exe, Samples\C++\DirectShow\BaseClasses, unmodified), compiled by cl 13.10.3077 with the
// recorded flags /O2 /W3 /MD /GS /EHsc /Gz /GF /Gy /DNDEBUG /D_MBCS /D_LIB /D_WIN32_DCOM /DWINVER=0x400 /DWIN32 /DUNICODE
// (tools/decomp_pipeline/libsig/vendor_libs.tsv). What it is: the compiler-generated scalar deleting destructor of CPosPassThru (its ??_E weak alias is the target of the adjustor thunk 0x00CAFCB0): ~CPosPassThru 0x00CAF070, then operator delete when bit 0 of the flags is set.
// Replaces the old local-struct row CLandscapeBackgroundPatch_vectordeletingdestructor_00cafcc0.cpp (_global::ScalarDeletingDtor_00cafcc0, a label propagated across byte-identical bodies).
// Owner direction (2026-11-08): third-party code is isolated, identified and linked from its unmodified source, not
// rewritten by hand. The build compiles the vendor TU; nothing here is compiled and there is no body to write.
// Proof: python3 tools/decomp_pipeline/libsig/lib_verify.py 00cafcc0 -> MATCH (the claim line above); source tree:
// tools/decomp_pipeline/libsig/fetch_vendor_libs.py strmbase-dxsdk-sum2004; docs/pipeline/LIBRARY_SIGNATURES.md "Vendor libraries".
