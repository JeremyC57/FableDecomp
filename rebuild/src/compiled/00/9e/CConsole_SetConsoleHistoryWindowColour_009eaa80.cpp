// CConsole::SetConsoleHistoryWindowColour(CConsole&, const std::vector<CGenericVar>&) -- console command: sets the HistoryWindowColour from the first three arguments (alpha 255)
// Leaf: ?SetConsoleHistoryWindowColour@CConsole@@SIXAAV1@ABV?$vector@VCGenericVar@@V?$allocator@VCGenericVar@@@std@@@std@@@Z
// Retail: Fable.exe 0x009EAA80, 39 bytes, `ret` (public static __fastcall: console in ecx, args in edx): reads args[0..2].ValULONG (element
//   stride 0x1C, +0x10) and writes HistoryWindowColour at +0x80 byte-wise (B +0x80 = args[2], G +0x81 = args[1], R +0x82 = args[0], A +0x83 = 0xFF).
// Identity: Ego_r.pdb + FableWin.pdb ?SetConsoleHistoryWindowColour@CConsole@@SIXAAV1@ABV?$vector@VCGenericVar@@V?$allocator@VCGenericVar@@@std@@@std@@@Z; CConsole::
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

void FABLE_FASTCALL CConsole::SetConsoleHistoryWindowColour(CConsole& console, const std::vector<CGenericVar>& args)
{
    unsigned long blue = args[2].GetULONG();
    unsigned long green = args[1].GetULONG();
    unsigned long red = args[0].GetULONG();
    console.HistoryWindowColour.R = (unsigned char)red;
    console.HistoryWindowColour.G = (unsigned char)green;
    console.HistoryWindowColour.B = (unsigned char)blue;
    console.HistoryWindowColour.A = 255;
}