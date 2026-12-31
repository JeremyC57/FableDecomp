// EH unwind funclet @ 0x012141C0 of CRemoteLoader::LoadDataFromRemote (parent @ 0x00C32060): VC7.1 emits the
// unwind funclets and the __ehhandler thunk of an EH-framed function as one block after the function;
// the linker placed Fable's blocks at 0x0121xxxx. This funclet is 8 bytes at +0x0 of the parent's
// block and is produced by the parent's translation unit, included below (no code of its own). It destroys the local CReplyMailbox `wait` at ebp-3Ch (0x00C1DCE0).
// Parent evidence: retail FuncInfo 0x0136DF7C lists 0x012141C0 in its unwind map; its __ehhandler thunk
// 0x012141C8 (mov eax, FuncInfo) is pushed by the parent's EH prologue at 0x00C32060.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x012141C0, oracle length 8 bytes.
// Grade: landed -- byte-exact (the parent's object, funclet block offset 0x0) and the parent's
//        behaviour test PASS under the Linux lane (Wine + cl 13.10.3077).
// Flags: /O2 /Oy /W3 /EHsc
#include "../src/compiled/00/c3/CRemoteLoader_LoadDataFromRemote_00c32060.cpp"