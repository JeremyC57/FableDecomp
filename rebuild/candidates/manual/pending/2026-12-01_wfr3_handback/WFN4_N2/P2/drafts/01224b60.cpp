// dynamic initializer for CString g_EmptyCString @ 0x0143BB3C -- default-constructs it out of line, then registers its destructor with atexit
// Retail: Fable.exe (TLC, VC7.1) function @ 0x01224B60, oracle length 27 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push 0x122d70e ; mov ecx, 0x143bb3c ; call 0xc0bfe0 ; push 0x122ae00 ; call 0x4012bc ; pop ecx ; ret 
// Compiler-generated `??__E` dynamic initializer for one static-storage libpk CString
// living at 0x0143BB3C: it default-constructs it out of line and registers the
// destructor thunk @ 0x0122AE00 (`mov ecx,offset object ; jmp CString::~CString`, already landed)
// with _atexit @ 0x004012BC. Reconstructing the global definition below makes VC7.1 emit this
// exact function (and the thunk) from the .CRT$XCU table; the object's name is descriptive, its
// real identifier is not recoverable. One of 12 bodies of this shape.
// The object is a libpk CString (engine/CString.h): ctor CString(const char*) 0x00C0BFE0 ??0CString@@QAE@PBD@Z, dtor 0x00C0BA40
// ??1CString@@QAE@XZ through the atexit thunk 0x0122AE00 (name-fix NF38; was the stand-in struct CStatic_00c0bfe0). The object's own
// name is descriptive (no source names it).
// Name (wfn4 IDENT-BAKED, RN-B3-2): was the address placeholder g_CString_0143bb3c; the object is a libpk CString built from the empty
//   literal and only ever returned by address (0x00C1EC60, the shared slot of nine libpk vftables 0x012B3428..0x012B3578), so it is
//   registered as the descriptive g_EmptyCString (Lionhead g_ style; no PDB, string or SDK names it: DESCRIPTIVE line; not g_EmptyString, the landed name of the char[] 0x0129AAF4).
// Leaf: _$E1
#define FABLE_RETAIL_CSTRING_BUILDERS
#include "engine/CString.h"

CString g_EmptyCString("");
