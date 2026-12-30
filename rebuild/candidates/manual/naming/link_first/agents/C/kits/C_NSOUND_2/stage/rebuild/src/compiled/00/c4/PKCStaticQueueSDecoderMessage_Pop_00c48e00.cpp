// PKCStaticQueue<SDecoderMessage>::Pop() -- take the oldest 0x40-byte decoder message: trace "Nothing in this queue - you should have checked first!" (PKCStaticQueue.h line 67) and break when the queue is empty, then drop the count and return a copy of the record at the oldest index
// Leaf: ?Pop@?$PKCStaticQueue@USDecoderMessage@@@@UAE?AUSDecoderMessage@@XZ
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C48E00, 288 bytes, thiscall `ret 4` (the hidden return-record pointer), EH-framed
//   (the trace string, state 0); the next function starts at once (no padding).
// Identity (descriptive; libpk has no PDB or RTTI): slot 0 of PKCStaticQueue<SDecoderMessage>'s vtable 0x012B8024 (its only
//   reference, 0x012B8024), the class of the landed constructor 0x00C48F80, destructor 0x00C48DB0 and Push 0x00C49010 (slot 1);
//   the trace names "d:\dev\audio\ver_fable_1.5_b\libpk\PKCStaticQueue.h". Same body as the landed slot-0 rows of the
//   other instantiations (0x00C49F10, 0x00C4BEB0: `T Take()` there), with the record returned by value.
// Callees: OldestIndex 0x00C48F20, the copy constructor 0x00C48770 of the open arguments at +4 (it calls the name's copy constructor 0x00C16900, not the
//   operator= 0x00C16950 that SDecoderMessage::operator= 0x00C49100 calls, so the record is copy-CONSTRUCTED into the return slot: a by-value `T Pop()`);
//   the trace string's `__fastcall` operator<< 0x00C0DEC0 / 0x00C0DF00, its destructor 0x00C0BA40, the debugger break temporary 0x00C16750; globals
//   0x0139C900 (empty buffer) and 0x0143BB2C (assert hook).
// Shape: SDecoderMessage's copy constructor, member by member, expanded: +0 long, the +4 sub-record out of line, +0x20 long, the 16-byte
//   record at +0x24 through `lea` addresses (an embedded struct's implicit copy), +0x34..+0x3C longs; the count is decremented
//   before the record pointer (`index << 6` plus the block) is formed.
#include "fable_compiler.h"
// Inline-budget: FABLE_RETAIL_SDECODERMESSAGE_COPY_EXPANDED -- Fable.exe expands the copy of the message into the return slot (from 0x00C48EC9) and calls only the copy
//   constructor of the open arguments, 0x00C48770; measured alone: forced 288 bytes, equal; with plain `inline` 228, without a written
//   constructor 228: both times the compiler calls a copy constructor of the message, which Fable.exe does not have.
// Inline-budget: FABLE_RETAIL_SOPENARGS_COPY_DECL -- in this row alone the class text of SOpenArgs declares its default and its copy constructor, without a body; all other
//   rows leave both to the compiler, and Fable.exe's copy constructor 0x00C48770 is the compiler's own. Fable.exe calls it here; without the declarations VC7.1 expands it (322 bytes).
#define FABLE_RETAIL_PKCSTATICQUEUE_PUSH_POP
#define FABLE_RETAIL_SDECODERMESSAGE_COPY_EXPANDED
#define FABLE_RETAIL_SOPENARGS_COPY_DECL
#define FABLE_RETAIL_SDECODERMESSAGE_DTOR_DECL
#include "libpk/CASyncDecoder.h"

template SDecoderMessage PKCStaticQueue<SDecoderMessage>::Pop();
