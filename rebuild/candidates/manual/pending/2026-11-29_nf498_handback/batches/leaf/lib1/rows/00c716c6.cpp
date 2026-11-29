// waveOutGetDevCapsA import thunk: linker-synthesised from an import-library record, not Fable source (grade toolchain_library).
// Leaf: _waveOutGetDevCapsA@12
// Toolchain-library: winmm.lib(WINMM.dll) _waveOutGetDevCapsA@12 -- 6 bytes verified against Fable.exe 0x00C716C6
//
// Retail 0x00C716C6 is `jmp dword ptr [__imp__waveOutGetDevCapsA@12]` (FF 25 A0 04 44 01). The IAT slot 0x014404A0
// is WINMM.dll!waveOutGetDevCapsA in the retail import directory. The import library is the Platform SDK winmm.lib
// (named from the WinDDK 3790.1830 lib/wnet/i386 copy); its member `WINMM.dll` that defines _waveOutGetDevCapsA@12
// is a short import record (CODE, NAME_UNDECORATE): the linker emits this thunk for it whenever a caller
// references _waveOutGetDevCapsA@12 rather than __imp__waveOutGetDevCapsA@12. The address was outside the function
// manifest until the 2026-10-30 boundary pass added it (agent_source boundary).
// The build links winmm.lib for these bytes; nothing here is compiled and there is no body to write.
// Proof: python3 tools/decomp_pipeline/libsig/lib_verify.py 00c716c6 -> MATCH;
// oracle row in rebuild/oracles/library_signatures.tsv; docs/pipeline/LIBRARY_SIGNATURES.md.
