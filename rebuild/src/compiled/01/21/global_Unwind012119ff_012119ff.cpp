// EH unwind funclet @ 0x012119FF of PKCDeferredBank::PKCDeferredBank (parent @ 0x00C14E40): VC7.1 emits the
// unwind funclets and the __ehhandler thunk of an EH-framed function as one block after the function;
// the linker placed Fable's blocks at 0x0121xxxx. This funclet is 8 bytes at +0x8 of the parent's
// block and is produced by the parent's translation unit, included below (no code of its own). It destroys the PKCTRUnkeyedList<CSoundAtmos> part of the list under construction (0x00C15440).
// Parent evidence: retail FuncInfo 0x0136ACE0 lists 0x012119FF in its unwind map; its __ehhandler thunk
// 0x01211A62 (mov eax, FuncInfo) is pushed by the parent's EH prologue at 0x00C14E40.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x012119FF, oracle length 8 bytes.
// Grade: landed -- byte-exact (the parent's object, funclet block offset 0x8) and the parent's
//        behaviour test PASS under the Linux lane (Wine + cl 13.10.3077).
// Flags: /O2 /Oy /W3 /EHsc
#include "../src/compiled/00/c1/PKCDeferredBank_PKCDeferredBank_00c14e40.cpp"