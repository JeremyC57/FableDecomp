// CRendererInputPin::~CRendererInputPin: DirectShow base classes (strmbase) vendor library code, not Fable source (grade toolchain_library).
// Vendor-library: strmbase-dxsdk-sum2004(BaseClasses/renbase.cpp) ??1CRendererInputPin@@UAE@XZ -- 5 bytes verified against Fable.exe 0x00CA7200
//
// Retail 0x00CA7200 (5 bytes) is the .text section (COMDAT, /Gy) defining ??1CRendererInputPin@@UAE@XZ in BaseClasses/renbase.cpp of the DirectX 9.0c SDK
// Summer 2004 (dxsdk_sum2004.exe, Samples\C++\DirectShow\BaseClasses, unmodified), compiled by cl 13.10.3077 with the
// recorded flags /O2 /W3 /MD /GS /EHsc /Gz /GF /Gy /DNDEBUG /D_MBCS /D_LIB /D_WIN32_DCOM /DWINVER=0x400 /DWIN32 /DUNICODE
// (tools/decomp_pipeline/libsig/vendor_libs.tsv). What it is: the implicit destructor of renbase.h's CRendererInputPin (the class declares none): a jump to
// CBaseInputPin::~CBaseInputPin 0x00CA8940, the one relocation, which holds the bytes of ??1CBaseInputPin@@UAE@XZ of BaseClasses/amfilter.cpp.
// Caller: the class's deleting destructor 0x00CA71E0, slot 3 of its table 0x012BF408.
// Replaces the free function `Forward` of this row (a tail jump to an unnamed target).
// Owner direction (2026-11-08): third-party code is isolated, identified and linked from its unmodified source, not
// rewritten by hand. The build compiles the vendor TU; nothing here is compiled and there is no body to write.
// Proof: python3 tools/decomp_pipeline/libsig/lib_verify.py 00ca7200 -> MATCH (the claim line above); source tree:
// tools/decomp_pipeline/libsig/fetch_vendor_libs.py strmbase-dxsdk-sum2004; docs/pipeline/LIBRARY_SIGNATURES.md "Vendor libraries".
