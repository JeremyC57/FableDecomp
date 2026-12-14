// Leaf: ?IsNonBeginningChar@@YA_NG@Z
// Flags: /O2 /Oy /W3
// Wordwrap.obj, FableWin stream 1258. The shared header uses the tree's unsigned-short ABI.
#define FABLE_RETAIL_WORDWRAP_PASS32
#define FABLE_RETAIL_WORDWRAP_CHARACTER_PREDICATES_PASS32
#include "engine/WordWrap.h"

// Fidelity: scaffolding, not retail. Keep this file-local predicate.
namespace {
    template<class Char> bool TestCharacter(Char c) { return IsNonBeginningChar(c); }
    template bool TestCharacter<WordWrapCharacter>(WordWrapCharacter);
}
