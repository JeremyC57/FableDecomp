// CWideString::CWideString(const wchar_t* text) -- count the string, then hold a copy of the text unless it is empty
// Leaf: ??0CWideString@@QAE@PBG@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0099B6B0. Callees: AllocStringData 0x0099B3C0; NoStrings 0x013BCA20.
// The body is the shared header's opt-in; operator+(const wchar_t*, const CWideString&) 0x0099BFF0 needs it in view and holds an equal pick-any copy.
#define FABLE_RETAIL_CWIDESTRING_REPLACE_PASS24
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CWIDESTRING_TOCHARSTRING_BODY
#define FABLE_RETAIL_CWIDESTRING_SPRINTF_ORIGINAL
#define FABLE_RETAIL_STLP_CHAR_TRAITS_LENGTH
#define FABLE_RETAIL_CWIDESTRING_REPLACE_PASS32
#define FABLE_RETAIL_STLP_STRING_CSTR_CTOR_TAGGED
#define FABLE_RETAIL_WIDE_LITERAL_PASS33
#include "fable_string.h"
#include "stlport/fable_string_bodies.h"
#include <wchar.h>

#pragma inline_depth(0)   // scaffolding: the constructor stays a call, so that its body is emitted
namespace {
void* Fable_Use_0099b6b0(const wchar_t* text) { return new CWideString(text); }   // Fidelity: scaffolding, not retail (never called)
}
void* (*Fable_Keep_0099b6b0)(const wchar_t*) = Fable_Use_0099b6b0;
#pragma inline_depth()
