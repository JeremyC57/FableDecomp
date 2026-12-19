# LF_CODAFREE_3: CVtable_012b4f84::CreateCombatAction news and deletes through the GameCODA root's inline operators

Coordinator link-first hand kit (group 3, the last made-up reference to 0x00C3C370 left by CX1_CODAFREE_1/2). Built at 5e4add26dc.

**Rows (1).** 0x00C3CD00 `?CreateCombatAction@CVtable_012b4f84@@SAPAV1@PAX@Z` (own self unchanged; the Leaf line now spells it in full for the strict-leaf gate); its EH funclet 0x01214F40 (thin row, includes the parent) is regraded with it.

**Evidence (retail).** The base chain of 0x012B4F84 is 0x012B4F74 -> 0x012B5860 -> CCodaObject: the 0x012B4F74 destructor 0x00C33120 ends in ~CVtable_012b5860 0x00C3C5C0 (`mov [ecx],0x012B5860; jmp` into ~CCodaObject), and the 0x012B5860 constructor 0x00C3C590 calls ??0CCodaObject@@QAE@XZ 0x00C4CF20. The body calls CodaMalloc 0x00C3C360 directly (push 0x40), and the unwind funclet 0x01214F40 is `mov eax,[ebp-0x10]; push eax; call 0x00C33100`: 0x00C33100 is the landed out-of-line copy ??3CCodaObjectBase@@SAXPAX@Z of the SDK root's inline operator delete, not CodaFree itself. That is the code VC7.1 emits for a `new` of a CCodaObjectBase class (the same as the CCodaObject factories 0x00C3DCD0 / 0x00C3DDE0, whose funclets 0x01215020 / 0x01215040 call 0x00C33100).

**Row.** The row-local base with its own out-of-line `operator new` / `operator delete` (made-up ??2/??3CVtable_012b4f74, bound to 0x00C3C360 / 0x00C3C370) is replaced by `#include "engine/CCodaObject.h"` and the two vtable-named bases CVtable_012b5860 : CCodaObject and CVtable_012b4f74 : CVtable_012b5860 (same 0x30-byte layout). Now the body references _CodaMalloc (defined by row 0x00C3C360) and the funclet references ??3CCodaObjectBase@@SAXPAX@Z (defined by row 0x00C33100). Both rows RELOCATION_MATCH PASS before and after. The class model changes, so the leaf is proven by step 7d (LEAFEQ.tsv: the CreateCombatAction COMDAT equals HEAD under ??2CVtable_012b4f74 -> _CodaMalloc; the new object also carries the unreferenced pick-any ??2 and the ??3 copy its funclet calls). The pre-existing local CCodaContext model (SHARED_HEADER_AVAILABLE warning, as at HEAD) is untouched: HDR_AS_HEAD.txt.

**Tables.** reloc_bindings: the two made-up operator lines of 0x00C3CD00 deleted (their only binder).

**Link items cleared (1).** group 3: 0x00C3C370 now has no made-up C++ spelling among its referencing rows (50 of 50 with CX1_CODAFREE_1/2).

**Moves (1).** 0x00C3C370 split_unknown -> agree_unverified (its last made-up spelling is gone; every binder now says _CodaFree).

## Landing
- Queue subject: `land: CVtable_012b4f84::CreateCombatAction news and deletes through the GameCODA root's inline operators, 1 row, 1 tracker move (LF kit LF_CODAFREE_3)`
- Body: `Link-first group 3: the last row that reached CodaFree 0x00C3C370 under a made-up spelling. Its base chain ends in CCodaObject (destructors 0x00C33120 -> 0x00C3C5C0 -> ~CCodaObject, constructor 0x00C3C590 -> 0x00C4CF20), so new/delete are the inline forwarders of engine/CCodaObjectBase.h: the body calls _CodaMalloc and the unwind funclet calls ??3CCodaObjectBase@@SAXPAX@Z 0x00C33100, as retail does. Both rows grade as at HEAD.`
