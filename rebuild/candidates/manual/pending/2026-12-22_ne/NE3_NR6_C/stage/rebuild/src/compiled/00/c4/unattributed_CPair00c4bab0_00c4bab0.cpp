// PKCMailbox::~PKCMailbox() -- compiler-generated: the semaphore, then the critical section
// Leaf: ??1PKCMailbox@@QAE@XZ
// Flags: /O2 /Oy /W3 /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C4BAB0.
// Name: libpk/PKCMailbox.h (retail header name in the assertions); the member at +0x48 of PKCBufferedReader, built by 0x00C4BC20.
#define FABLE_RETAIL_PKCMAILBOX_BUFFEREDREADER_PASS23
#include "libpk/PKCMailbox.h"

namespace {   // Fidelity: scaffolding, not retail (the smallest use of the implicit destructor, so that this object emits it; never called)
void Destroy(PKCMailbox* object) { object->PKCMailbox::~PKCMailbox(); }
}
