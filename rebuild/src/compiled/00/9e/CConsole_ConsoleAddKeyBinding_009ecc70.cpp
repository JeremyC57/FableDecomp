// CConsole::ConsoleAddKeyBinding(CConsole&, const std::vector<CGenericVar>&) -- console command "BindKey": binds a key character to a command string
// Retail: Fable.exe 0x009ECC70, 111 bytes: copies args[1].ValString then args[0].ValString into temporaries (CCharString
// copy ctor 0x0099EC30), takes the first character of the key string (GetAsCharArray: data or ""), assigns the binding
// to KeyBindingMap[key] (map<char, CCharString>::operator[] 0x009EFCF0, then CCharString::operator= 0x0099EFB0) and
// destroys the temporaries (0x0099EAE0) in reverse order.
// Identity: CConsole::Initialise 0x009ED190 registers this handler (`mov [edi+18h],9ECC70h`) under the command name
// "BindKey" (0x0129C734); Ego_r.pdb ?ConsoleAddKeyBinding@CConsole@@SIXAAV1@ABV?$vector@VCGenericVar@@V?$allocator@
// VCGenericVar@@@std@@@std@@@Z (public static __fastcall). The body is the inlined private
// AddKeyBinding(char, const CCharString&) over the by-value CGenericVar::GetString(); the call arguments evaluate
// right to left, which is why args[1]'s copy is built first.
// Layout: KeyBindingMap (map<char, CCharString>, STLport 0xC bytes) is CConsole's first member after the vptr (+4).
// Leaf: ?ConsoleAddKeyBinding@CConsole@@SIXAAV1@ABV?$vector@VCGenericVar@@V?$allocator@VCGenericVar@@@std@@@std@@@Z
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CGENERICVAR_PASS27
#define FABLE_RETAIL_CGENERICVAR_GETSTRING
#define FABLE_RETAIL_CCONSOLE_STRINGBINDINGS
#define FABLE_RETAIL_CCONSOLE_KEYBINDINGS
#include "engine/CConsole.h"

void FABLE_FASTCALL CConsole::ConsoleAddKeyBinding(CConsole& console, const std::vector<CGenericVar>& args)
{
    console.AddKeyBinding(args[0].GetString().GetAsCharArray()[0], args[1].GetString());
}
