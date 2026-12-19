// _setargv: VC7.1 CRT library code, not Fable source (grade toolchain_library).
// Toolchain-library: msvcrt.lib(build\intel\dll_obj\dllargv.obj) __setargv -- 3 bytes verified against Fable.exe 0x00401377
//
// Retail 0x00401377..0x00401379 is `xor eax,eax ; ret` (33 C0 C3): the whole 3-byte .text section (COMDAT) of dllargv.obj in the
// VS .NET 2003 Vc7/lib/msvcrt.lib that retail links, the DLL-CRT `_setargv` stub (`int __cdecl _setargv(void) { return 0; }`,
// @comp.id 95/3077; the DLL builds its own argv). Retail calls it once: WinMainCRTStartup 0x00401067 +0xB4 (crtexew.obj REL32
// __setargv; reloc_bindings.tsv). It follows __matherr 0x00401374, which has the same bytes.
// Re-graded 2026-12-19: the row was first landed as C++ under the shared stand-in `?Get@T@@QAEHXZ` with an invented
// CEngineInternalPrimitiveBase::AddChildPrimitive description; a CRT object has no Fable source, so that body was a stand-in.
// The build links msvcrt.lib for these bytes; nothing here is compiled and there is no body to write.
// Proof: python3 tools/decomp_pipeline/libsig/lib_verify.py --source rebuild/src/compiled/00/40/Global_SetArgv_00401377.cpp -> MATCH;
// docs/pipeline/LIBRARY_SIGNATURES.md.
