// _matherr: VC7.1 CRT library code, not Fable source (grade toolchain_library).
// Toolchain-library: msvcrt.lib(build\intel\dll_obj\merr.obj) __matherr -- 3 bytes verified against Fable.exe 0x00401374
//
// Retail 0x00401374..0x00401376 is `xor eax,eax ; ret` (33 C0 C3): the whole 3-byte .text section (COMDAT) of merr.obj in the
// VS .NET 2003 Vc7/lib/msvcrt.lib that retail links (it imports MSVCR71.dll), the default user math-error hook
// `int __cdecl _matherr(struct _exception *) { return 0; }` (@comp.id 95/3077). Retail references it once, as an address:
// WinMainCRTStartup 0x00401067 +0xC1 pushes &__matherr for __setusermatherr (crtexew.obj DIR32 __matherr, library_signatures.tsv).
// The 3-byte __setargv of dllargv.obj that the linker places next, at 0x00401377, has the same bytes.
// The build links msvcrt.lib for these bytes; nothing here is compiled and there is no body to write.
// Proof: python3 tools/decomp_pipeline/libsig/lib_verify.py --source rebuild/src/compiled/00/40/Global_Matherr_00401374.cpp -> MATCH;
// docs/pipeline/LIBRARY_SIGNATURES.md.
