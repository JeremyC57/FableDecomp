// SetTextColor import thunk: linker-synthesised from an import-library record, not Fable source (grade toolchain_library).
// Leaf: _SetTextColor@8
// Toolchain-library: gdi32.lib(GDI32.dll) _SetTextColor@8 -- 6 bytes verified against Fable.exe 0x00CB5A1A
//
// Retail 0x00CB5A1A is `jmp dword ptr [__imp__SetTextColor@8]` (FF 25 7C FC 43 01). The IAT slot 0x0143FC7C is
// GDI32.dll!SetTextColor in the retail import directory. The import library is the Platform SDK gdi32.lib (named
// from the WinDDK 3790.1830 lib/wnet/i386 copy); its member `GDI32.dll` that defines _SetTextColor@8 is a short
// import record (CODE, NAME_UNDECORATE): the linker emits this thunk for it whenever a caller references
// _SetTextColor@8 rather than __imp__SetTextColor@8. The address was outside the function manifest until the
// 2026-10-30 boundary pass added it (agent_source boundary).
// The build links gdi32.lib for these bytes; nothing here is compiled and there is no body to write.
// Proof: python3 tools/decomp_pipeline/libsig/lib_verify.py 00cb5a1a -> MATCH;
// oracle row in rebuild/oracles/library_signatures.tsv; docs/pipeline/LIBRARY_SIGNATURES.md.
