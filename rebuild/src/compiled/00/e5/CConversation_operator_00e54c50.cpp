// CConversation::operator=(const CConversation& other) -- memberwise assignment: the def base
// assigned out of line, Lines, then the four CCharString vectors assigned out of line
// Leaf: ??4CConversation@@QAEAAV0@ABV0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00E54C50, length 75 bytes (+ int3 padding).
// Callees: CDefClassBase::operator= @ 0x00431F10 (the def base, as in the landed CCardDef::Copy),
// std::vector<CCharString>::operator= @ 0x00432EE9 (x4). No vtable store (assignment). Returns `this`.
// Layout (engine/CConversation.h): long Lines +0x28, std::vector<CCharString> Speaker +0x2c, Dialogue +0x38, Animation +0x44, AnimLoop +0x50.
// The manifest label "Copy" is rejected: the body is the assignment operator (the copy constructor twin is @ 0x00E54CA0).
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_VECTOR_ASSIGN
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CConversation.h"
CConversation& CConversation::operator=(const CConversation& other)
{
    CDefClassBase::operator=(other);
    Lines = other.Lines;
    Speaker = other.Speaker;
    Dialogue = other.Dialogue;
    Animation = other.Animation;
    AnimLoop = other.AnimLoop;
    return *this;
}
