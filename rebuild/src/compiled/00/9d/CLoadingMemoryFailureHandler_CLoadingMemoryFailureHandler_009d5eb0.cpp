// CLoadingMemoryFailureHandler::CLoadingMemoryFailureHandler() -- this class's vtable (0x0129B8C4), then the Banks array cleared (its three dwords) and the critical section at +0x10 initialised (InitializeCriticalSection @ IAT 0x0143FEE4)
// Leaf: ??0CLoadingMemoryFailureHandler@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009D5EB0, length 48 bytes; Ego_r lib_bank_file_async.obj (index 32, beside ~X 33,
//   HandleFailedAllocation 34 and the ??_G 76).
// Shape: the vtable stored before the zero stores (the member CArray's inline constructor), one zero register, `ret`.
// TU (Option S, owner 0x009D5EE0; NF510 item 2, F509-4 / R509-3, R496-1 / R508-4 form): retail compiles the constructor in the same
//   object as the destructor, so its vtable 0x0129B8C4 and its ??_GCLoadingMemoryFailureHandler (0x009D8140, the destructor inlined)
//   are that one TU's. This row's former standalone model (no base, a stand-in `virtual void v00()` and a state struct) emitted its own
//   1-slot stand-in ??_7 and, ported alone onto the D8S model, a ??_G that calls the out-of-line ~X (pk NEQ at 0x009D8140); written in
//   the owner instead (CFailedAllocationHandler base, Banks +4 with its inline zeroing constructor, CriticalSection +0x10), it is a thin
//   member that includes the owner below with no code of its own.
#include "../src/compiled/00/9d/CLoadingMemoryFailureHandler_CLoadingMemoryFailureHandler_009d5ee0.cpp"
