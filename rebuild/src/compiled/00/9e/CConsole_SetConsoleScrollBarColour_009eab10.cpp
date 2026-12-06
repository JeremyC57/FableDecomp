// CConsole::SetConsoleScrollBarColour(CConsole&, const std::vector<CGenericVar>&) -- console command: sets the ScrollBarColour from the first three arguments (alpha 255)
// Leaf: ?SetConsoleScrollBarColour@CConsole@@SIXAAV1@ABV?$vector@VCGenericVar@@V?$allocator@VCGenericVar@@@std@@@std@@@Z
// Retail: Fable.exe 0x009EAB10, 39 bytes, `ret` (public static __fastcall: console in ecx, args in edx): reads args[0..2].ValULONG (element
//   stride 0x1C, +0x10) and writes ScrollBarColour at +0x8C byte-wise (B +0x8C = args[2], G +0x8D = args[1], R +0x8E = args[0], A +0x8F = 0xFF).
// Identity: Ego_r.pdb + FableWin.pdb ?SetConsoleScrollBarColour@CConsole@@SIXAAV1@ABV?$vector@VCGenericVar@@V?$allocator@VCGenericVar@@@std@@@std@@@Z; CConsole::
//   Initialise 0x009ED190 (landed) registers it as a CConsoleCommand<CConsole> handler (reloc_bindings.tsv binds this spelling there).
// Model: engine/CConsole.h (FableWin TPI layout, the colour block +0x80..+0x93) with the opt-in FABLE_RETAIL_CCONSOLE_COLOUR_COMMANDS (the five
//   handlers' declarations) and engine/CGenericVar.h with FABLE_RETAIL_CGENERICVAR_GETULONG (?GetULONG@CGenericVar@@QBEKXZ, inline).
// Shape: the three arguments read as dwords last-first (args[2] in edx, args[1] in ebx, args[0] in al), as the landed sibling 0x009EAAE0's
//   SetChannels(r, g, b, a) call evaluates its arguments, then the R, G, B, A byte stores.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CGENERICVAR_PASS27
#define FABLE_RETAIL_CGENERICVAR_GETULONG
#define FABLE_RETAIL_CCONSOLE_COLOUR_COMMANDS
#include "fable_string.h"
#include "engine/CConsole.h"

void FABLE_FASTCALL CConsole::SetConsoleScrollBarColour(CConsole& console, const std::vector<CGenericVar>& args)
{
    unsigned long blue = args[2].GetULONG();
    unsigned long green = args[1].GetULONG();
    unsigned long red = args[0].GetULONG();
    console.ScrollBarColour.R = (unsigned char)red;
    console.ScrollBarColour.G = (unsigned char)green;
    console.ScrollBarColour.B = (unsigned char)blue;
    console.ScrollBarColour.A = 255;
}