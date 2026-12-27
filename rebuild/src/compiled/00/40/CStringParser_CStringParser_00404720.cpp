// CStringParser::CStringParser(const CCharString& text, void (__fastcall* errorCallback)(const CCharString&), const CCharString& filename, long baseLineOffset) -- build a parser over a CCharString
// Leaf: ??0CStringParser@@QAE@ABVCCharString@@P6IX0@Z0J@Z
// Name: FableWin.pdb has it at 0x01871F40 on line 134 of lib_string_parser.hpp, a header line, so an inline function: the body is the one in
//   engine/CStringParser.h.
// Naming wave 17: the callback is the __fastcall (const CCharString&) one its 33 callers name (wave 16 sp) and Init is Ego_r's
//   ?Init@CStringParser@@QAEXPBDP6IXABVCCharString@@@Z1J@Z (const char*); was void (*)(CCharString*) / char* -- name-only.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00404720, 117 bytes (`ret 10h`). Callees: CBaseClass::CBaseClass 0x0099A2D0, CCharString::CCharString
// 0x0099E4B0 (Filename, TempCharString), malloc 0x00BFEA0E (the comment list's 16-byte head node), CCharString::operator=
// 0x0099EFB0, CStringParser::Init(const char*, callback, const CCharString&, long) 0x009B9530.
//
// The string parser reads our text data files (defs, scripts, config) and tracks the cursor and line number for
// error messages. The char* Init does the real work but does not own the characters it walks, so when a caller
// hands us a CCharString we keep a reference-counted copy in TempCharString for the parser's lifetime and then
// initialise over that string's characters (an empty string parses the shared "" literal). The error callback,
// the filename and the base line offset go straight through to Init.
//
// Matching: retail CStringParser is 0x28 bytes (the PDB's 0x30 has a 12-byte list): the comment list is one word,
// an STLport list whose head node is allocated self-linked in the member constructor (zeroed first, then
// malloc(16) into a LOCAL that is linked to itself and stored once); the vtable (0x0122D874) is stored after the polymorphic CBaseClass constructor;
// the characters come from the ARGUMENT (kept in ebx) through the null-case-first inline accessor, so the ""
// literal is the fall-through arm; TempCharString's address lives in edi across the two calls on it.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CSTRINGPARSER
#define FABLE_RETAIL_CSTRINGPARSER_INLINE_CTOR
#define FABLE_RETAIL_CPARSEDITEM
#define FABLE_RETAIL_SKELETAL_MORPH_FILE_PASS30   // the comment list's destructor 0x004046B0 is only declared
#include "engine/CStringParser.h"

// Helpers that Fable.exe does not have. construct() makes the compiler write the header's inline constructor out, which is this row. destroy(), as in the landed
// file of 0x004047D0: with the destructor used once in this file the deleting destructor beside the class table gets its 0x004047D0 form, with the destructor
// expanded; without it the file writes one that calls the destructor.
namespace {
template<class T> T* construct(void* p, const CCharString& text) { return new(p) T(text); }
template CStringParser* construct<CStringParser>(void*, const CCharString&);
template<class T> void destroy(T* p) { p->T::~T(); }
template void destroy<CStringParser>(CStringParser*);
}
