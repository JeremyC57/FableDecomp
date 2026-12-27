// CConsole::Initialise(char, EInputKey, const CFontBank*) -- store the toggle key and font, empty the registered-input map, register the console's own commands and the ConsoleAlpha variable, clear the history and greet the user
// Leaf: ?Initialise@CConsole@@QAEXDW4EInputKey@@PBVCFontBank@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x009ED190, 2266 bytes, `ret 0Ch`.
// Identity: Ego_r.pdb ?Initialise@CConsole@@QAEXDW4EInputKey@@PBVCFontBank@@@Z; the registered names (0x0129C74C "BindString" ..
//   0x0129C630 "ConsoleAlpha") and the static __fastcall Console* / SetConsole*Colour handlers (Ego_r.pdb SIXAAV1@ABV?$vector@VCGenericVar..)
//   stored at +0x18 of each CConsoleCommand<CConsole> (vtable 0x0129C4E0, rtti-vtables).
// Callees: CConsole::AddInput 0x009EC5E0, the map's _M_erase 0x009EF6E0, operator new 0x00BFEA1A, CCharString(const char*, long)
//   0x0099EBF0, CCharString copy 0x0099EC30 / dtor 0x0099EAE0, CConsoleCommandParameters(type, type) 0x009EBB80 /
//   (type, type, type) 0x009EBC00 / copy 0x00419F50, CConsoleCommandBase(const CCharString&, const EGenericVarType&) 0x00414F30,
//   vector<EGenericVarType>::_M_insert_overflow 0x009EF900 (the one-type parameter list, inlined here), free 0x00BFEA14,
//   _List_base<CConsoleCommandLine>::clear 0x009EE7B0, CConsole::SendMessageToUser 0x009EB260.
// Unit of declarations: the command classes, the variable class and the parameter list are the shared ones (engine/CConsoleCommandBase.h, engine/CConsoleVariable.h); CConsole
//   stays local, because engine/CConsole.h has the map and the list as bytes.
// Shape: the list of one type is expanded in this function (the inline definition below; its own address is 0x009EBB30), those of two and three types are calls. The
//   growth insert 0x009EF900 is a call whose body the compiler sees: Fable.exe puts the empty tag on a stack word that is still in use.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE
#define FABLE_RETAIL_CGENERICVAR_PASS27
#define FABLE_RETAIL_PROCESS_COMMAND_LINE_PASS29
#define FABLE_RETAIL_CCONSOLEINPUTBASE_INLINE_DTOR
#define FABLE_RETAIL_CCONSOLECOMMANDBASE_INLINE_DTOR
#define FABLE_RETAIL_CCONSOLECOMMAND
#define FABLE_RETAIL_CCONSOLECOMMAND_CTORS
#define FABLE_RETAIL_CCONSOLECOMMANDPARAMETERS_ADDPARAMETERTYPE
#define FABLE_RETAIL_CCONSOLECOMMAND_PARAMETER_CTORS
#define FABLE_RETAIL_CCONSOLECOMMANDBASE_TYPE_CTOR_OUTOFLINE
#define FABLE_RETAIL_CCONSOLEVARIABLE_CTORS
#define FABLE_RETAIL_CCONSOLECOMMANDLINE_RECORD
#include "engine/CConsoleCommandBase.h"
#include "engine/CConsoleVariable.h"
#include "engine/CCountedPointer.h"
#include "stlport/fable_map.h"
#include "engine/CConsoleCommandLine.h"
enum EInputKey { };
class CFontBank;

inline CConsoleCommandParameters::CConsoleCommandParameters(EGenericVarType type)
{
    ParamTypes.push_back(type);
}

template <class T> class CTBaseSingleton
{
public:
    virtual ~CTBaseSingleton() { }
};

class CConsole : public CTBaseSingleton<CConsole>        // vtable 0x0129C600
{
public:
    unsigned char KeyBindingMap[0xc];                    // +0x04 map<char, CCharString>
    unsigned char StringBindingMap[0xc];                 // +0x10 map<CCharString, CCharString>
    unsigned char FrontCommandLine[0x10];                // +0x1c CConsoleCommandLine
    unsigned char BackCommandLine[0x10];                 // +0x2c CConsoleCommandLine
    CCharString   HelpBarString;                         // +0x3c
    std::map<CCharString, CCountedPointer<CConsoleInputBase> > RegisteredConsoleInputs;   // +0x40
    std::list<CConsoleCommandLine> CommandLineHistory;   // +0x4c
    std::list<CConsoleCommandLine>::iterator VisibleHistoryStart;    // +0x50
    std::list<CConsoleCommandLine>::iterator VisibleHistoryFinish;   // +0x54
    long          NumberOfHistoryLinesOnscreen;          // +0x58
    bool          HistoryMode;                           // +0x5c
    std::list<CConsoleCommandLine>::iterator HistoryPos; // +0x60
    bool          MovingIntoHistory;                     // +0x64
    bool          GuessMode;                             // +0x65
    void*         GuessPos;                              // +0x68
    char          ToggleChar;                            // +0x6c
    EInputKey     ToggleKey;                             // +0x70
    const CFontBank* PFont;                              // +0x74
    bool          Active;                                // +0x78
    long          ConsoleAlpha;                          // +0x7c

    void Initialise(char toggle_char, EInputKey toggle_key, const CFontBank* font);
    void AddInput(CConsoleInputBase* input);             // 0x009EC5E0
    void SendMessageToUser(const CCharString& text);     // 0x009EB260
    static void __fastcall ConsoleConsoleListContainingString(CConsole& console, const std::vector<CGenericVar>& args);   // 0x009EB590
    static void __fastcall ConsoleCommandList(CConsole& console, const std::vector<CGenericVar>& args);                   // 0x009EB690
    static void __fastcall ConsoleCommandListContainingString(CConsole& console, const std::vector<CGenericVar>& args);   // 0x009EB760
    static void __fastcall ConsoleVariableList(CConsole& console, const std::vector<CGenericVar>& args);                  // 0x009EB8E0
    static void __fastcall ConsoleVariableListContainingString(CConsole& console, const std::vector<CGenericVar>& args);  // 0x009EB9B0
    static void __fastcall ConsoleRunScript(CConsole& console, const std::vector<CGenericVar>& args);                     // 0x009ECB70
    static void __fastcall ConsoleAddKeyBinding(CConsole& console, const std::vector<CGenericVar>& args);                 // 0x009ECC70
    static void __fastcall ConsoleAddStringBinding(CConsole& console, const std::vector<CGenericVar>& args);              // 0x009ECCE0
    static void __fastcall ConsoleRunStringBinding(CConsole& console, const std::vector<CGenericVar>& args);              // 0x009ECD40
    static void __fastcall SetConsoleTextColour(CConsole& console, const std::vector<CGenericVar>& args);                 // 0x009EAA50
    static void __fastcall SetConsoleHistoryWindowColour(CConsole& console, const std::vector<CGenericVar>& args);        // 0x009EAA80
    static void __fastcall SetConsoleClientWindowColour(CConsole& console, const std::vector<CGenericVar>& args);         // 0x009EAAB0
    static void __fastcall SetConsoleHelpWindowColour(CConsole& console, const std::vector<CGenericVar>& args);           // 0x009EAAE0
    static void __fastcall SetConsoleScrollBarColour(CConsole& console, const std::vector<CGenericVar>& args);            // 0x009EAB10
};

void CConsole::Initialise(char toggle_char, EInputKey toggle_key, const CFontBank* font)
{
    ToggleChar = toggle_char;
    ToggleKey = toggle_key;
    PFont = font;
    RegisteredConsoleInputs.clear();
    AddInput(new CConsoleCommand<CConsole>("BindString", *this, ConsoleAddStringBinding,
        CConsoleCommandParameters(GENERIC_VAR_STRING, GENERIC_VAR_STRING)));
    AddInput(new CConsoleCommand<CConsole>("RunBoundString", *this, ConsoleRunStringBinding,
        CConsoleCommandParameters(GENERIC_VAR_STRING)));
    AddInput(new CConsoleCommand<CConsole>("BindKey", *this, ConsoleAddKeyBinding,
        CConsoleCommandParameters(GENERIC_VAR_STRING, GENERIC_VAR_STRING)));
    AddInput(new CConsoleCommand<CConsole>("RunScript", *this, ConsoleRunScript, GENERIC_VAR_STRING));
    AddInput(new CConsoleCommand<CConsole>("ConsoleListContaining", *this, ConsoleConsoleListContainingString, GENERIC_VAR_STRING));
    AddInput(new CConsoleCommand<CConsole>("CommandList", *this, ConsoleCommandList));
    AddInput(new CConsoleCommand<CConsole>("CommandListContaining", *this, ConsoleCommandListContainingString, GENERIC_VAR_STRING));
    AddInput(new CConsoleCommand<CConsole>("VarList", *this, ConsoleVariableList));
    AddInput(new CConsoleCommand<CConsole>("VarListContaining", *this, ConsoleVariableListContainingString, GENERIC_VAR_STRING));
    AddInput(new CConsoleCommand<CConsole>("SetConsoleTextColour", *this, SetConsoleTextColour,
        CConsoleCommandParameters(GENERIC_VAR_ULONG, GENERIC_VAR_ULONG, GENERIC_VAR_ULONG)));
    AddInput(new CConsoleCommand<CConsole>("SetConsoleHistoryWindowColour", *this, SetConsoleHistoryWindowColour,
        CConsoleCommandParameters(GENERIC_VAR_ULONG, GENERIC_VAR_ULONG, GENERIC_VAR_ULONG)));
    AddInput(new CConsoleCommand<CConsole>("SetConsoleClientWindowColour", *this, SetConsoleClientWindowColour,
        CConsoleCommandParameters(GENERIC_VAR_ULONG, GENERIC_VAR_ULONG, GENERIC_VAR_ULONG)));
    AddInput(new CConsoleCommand<CConsole>("SetConsoleHelpWindowColour", *this, SetConsoleHelpWindowColour,
        CConsoleCommandParameters(GENERIC_VAR_ULONG, GENERIC_VAR_ULONG, GENERIC_VAR_ULONG)));
    AddInput(new CConsoleCommand<CConsole>("SetConsoleScrollBarColour", *this, SetConsoleScrollBarColour,
        CConsoleCommandParameters(GENERIC_VAR_ULONG, GENERIC_VAR_ULONG, GENERIC_VAR_ULONG)));
    AddInput(new CConsoleVariable("ConsoleAlpha", ConsoleAlpha));
    CommandLineHistory.clear();
    HistoryPos = CommandLineHistory.begin();
    SendMessageToUser("Try and shut up and get on with your work.");
}
