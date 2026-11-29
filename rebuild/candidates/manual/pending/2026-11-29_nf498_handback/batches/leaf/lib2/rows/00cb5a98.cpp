// CoFreeUnusedLibraries import thunk: linker-synthesised from an import-library record, not Fable source (grade toolchain_library).
// Leaf: _CoFreeUnusedLibraries@0
// Toolchain-library: ole32.lib(ole32.dll) _CoFreeUnusedLibraries@0 -- 6 bytes verified against Fable.exe 0x00CB5A98
//
// Retail 0x00CB5A98 is `jmp dword ptr [__imp__CoFreeUnusedLibraries@0]` (FF 25 34 06 44 01). The IAT slot
// 0x01440634 is ole32.dll!CoFreeUnusedLibraries in the retail import directory. The import library is the Platform
// SDK ole32.lib (named from the WinDDK 3790.1830 lib/wnet/i386 copy); its member `ole32.dll` that defines
// _CoFreeUnusedLibraries@0 is a short import record (CODE, NAME_UNDECORATE): the linker emits this thunk for it
// whenever a caller references _CoFreeUnusedLibraries@0 rather than __imp__CoFreeUnusedLibraries@0. The address
// was outside the function manifest until the 2026-10-30 boundary pass added it (agent_source boundary).
// The build links ole32.lib for these bytes; nothing here is compiled and there is no body to write.
// Proof: python3 tools/decomp_pipeline/libsig/lib_verify.py 00cb5a98 -> MATCH;
// oracle row in rebuild/oracles/library_signatures.tsv; docs/pipeline/LIBRARY_SIGNATURES.md.
