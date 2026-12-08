// dynamic initializer for CCharString `anonymous namespace'::LEGACY_SHAPE_TYPE @ 0x013BAD94 -- copy-constructs it from CLOSED_STRING_NAME, then registers its destructor with atexit
// Leaf: _$E1
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0121EE70, oracle length 27 bytes.
// Retail bytes:  push 0x13bad8c ; mov ecx, 0x13bad94 ; call 0x99ec30 ; push 0x1229aa0 ; call 0x4012bc ; pop ecx ; ret
// Compiler-generated dynamic initializer for one file-static CCharString living at 0x013BAD94: it copy-constructs it from
// 0x013BAD8C (CLOSED_STRING_NAME) with CCharString(const CCharString&) 0x0099EC30 and registers the destructor thunk
// @ 0x01229AA0 (`mov ecx,offset object ; jmp CCharString::~CCharString`) with _atexit @ 0x004012BC.
// Names (NFB11, account B's acctB_b12b11 request): Ego_r.pdb `anonymous namespace'::`dynamic initializer for 'LEGACY_SHAPE_TYPE''
//   0x01011830 + `dynamic atexit destructor for 'LEGACY_SHAPE_TYPE'' 0x0101C8C0; FableWin.pdb the same pair 0x03FF3FC0 / 0x0400FAE0.
//   Both PDBs run CLOSED_STRING_NAME, LINE_STRING_NAME, LEGACY_SHAPE_TYPE in that order (Ego_r 0x010117F0 / 0x01011810 / 0x01011830)
//   = retail 0x0121EE30 / 0x0121EE50 / 0x0121EE70 (0x013BAD8C / 0x013BAD90 / 0x013BAD94). The copy source is the TU's
//   CLOSED_STRING_NAME (B's 0x00762620 reads LEGACY_SHAPE_TYPE as the shape-type default). Was g_CStatic_0099ec30_013bad94 (a
//   stand-in CStatic_0099ec30(unsigned long) taking the source address as an integer).
#include "fable_string.h"      // CCharString(const CCharString&) @ 0x0099EC30, ~CCharString @ 0x0099EAE0

namespace {
extern CCharString CLOSED_STRING_NAME;                  // 0x013BAD8C (its own initializer 0x0121EE30)
CCharString LEGACY_SHAPE_TYPE(CLOSED_STRING_NAME);     // 0x013BAD94
}
