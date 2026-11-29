// ImmGetCandidateListA import thunk: linker-synthesised from an import-library record, not Fable source (grade toolchain_library).
// Leaf: _ImmGetCandidateListA@16
// Toolchain-library: imm32.lib(IMM32.dll) _ImmGetCandidateListA@16 -- 6 bytes verified against Fable.exe 0x00CB551C
//
// Retail 0x00CB551C is `jmp dword ptr [__imp__ImmGetCandidateListA@16]` (FF 25 B0 FC 43 01). The IAT slot
// 0x0143FCB0 is IMM32.dll!ImmGetCandidateListA in the retail import directory. The import library is the Platform
// SDK imm32.lib (named from the WinDDK 3790.1830 lib/wnet/i386 copy); its member `IMM32.dll` that defines
// _ImmGetCandidateListA@16 is a short import record (CODE, NAME_UNDECORATE): the linker emits this thunk for it
// whenever a caller references _ImmGetCandidateListA@16 rather than __imp__ImmGetCandidateListA@16.
// The build links imm32.lib for these bytes; nothing here is compiled and there is no body to write.
// Proof: python3 tools/decomp_pipeline/libsig/lib_verify.py 00cb551c -> MATCH;
// oracle row in rebuild/oracles/library_signatures.tsv; docs/pipeline/LIBRARY_SIGNATURES.md.
