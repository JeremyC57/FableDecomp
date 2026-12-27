// CStringParser::CStringParser(const char*, error function, const CCharString&, long) -- a parser on a text, with its error function, the name of the file and the first line's number
// Leaf: ??0CStringParser@@QAE@PBDP6IXABVCCharString@@@Z1J@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00414E30, 88 bytes, `ret 10h`; class table 0x0122D874. Ten callers, 0x009EC890 among them.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Callees: CBaseClass's constructor 0x0099A2D0, CCharString's constructor 0x0099E4B0 (Filename, TempCharString), malloc 0x00BFEA0E (the empty node of the list of comments),
//   CStringParser::Init 0x009B9530.
// The body stands in the class's header (engine/CStringParser.h): Fable.exe expands it in 0x00501D30 (0x00501DD2..0x00501E0D), and both Ego_r.pdb and FableWin.pdb have the
//   function in command_line.obj, the first file that uses it, not in the parser's own file. So it is a pick-any function.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CSTRINGPARSER
#define FABLE_RETAIL_SKELETAL_MORPH_FILE_PASS30
#include "engine/CStringParser.h"

namespace {
// Fidelity: scaffolding, not retail: the smallest use of the constructor and of the destructor, so this file emits both functions of the class table. Internal to this file.
void ReferenceConstructorFromText(const char* text, void (__fastcall* callback)(const CCharString&), const CCharString& filename, long base_line_offset)
{
    CStringParser parser(text, callback, filename, base_line_offset);
}
}
