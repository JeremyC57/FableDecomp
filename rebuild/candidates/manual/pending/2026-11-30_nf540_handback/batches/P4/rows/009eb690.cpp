// CConsole::ConsoleCommandList(CConsole&, const vector&) -- console command: print the name of every registered input whose type is "command"
// Retail: Fable.exe (TLC, VC7.1) @ 0x009EB690, 196 bytes (208 with padding). PDB: ?ConsoleCommandList@CConsole@@SIXAAV1@
//   ABV?$vector@VCGenericVar@@V?$allocator@VCGenericVar@@@std@@@std@@@Z (static, __fastcall; the parameters are unused).
//   Catalog label "CConsole_ListCommandsCommand" was close; the PDB name is ConsoleCommandList.
// Callees: the input's virtual slot 3 (+0x0c, a type string by value; "command" 0x0122E650 is what CConsoleCommand
//   returns), CBasicString<char>::operator==(const char*) 0x004115A0, ~CCharString 0x0099EAE0,
//   CConsole::SendMessageToUser 0x009EB260.
// Shape: in-order walk of RegisteredConsoleInputs (begin = header->_M_left, end re-read from the console each pass,
//   STLport _Rb_tree increment inline); the inline CCharString::operator==(const char*) has the null-block arm
//   `strcmp(text, "") == 0` (the repe cmpsb); the type temporary dies before the branch; the name is the input's
//   CCharString at +4 (inline GetName). A brace-initialised iterator in the for-init is a VC7.1 syntax error.
// Layout: retail CConsole RegisteredConsoleInputs header +0x40 (as the landed 0x009EB590 / 0x009EB430).
// Leaf: ?ConsoleCommandList@CConsole@@SIXAAV1@ABV?$vector@VCGenericVar@@V?$allocator@VCGenericVar@@@std@@@std@@@Z
// Naming (NF540, 2026-11-30): Ego_r.pdb / FableWin.pdb ?ConsoleCommandList@CConsole@@SIXAAV1@ABV?$vector@VCGenericVar@@V?$allocator@VCGenericVar@@@std@@@std@@@Z (the parameter is the
//   allocator-qualified STLport std::vector<CGenericVar>), the spelling the landed 0x009ED190 binds here (engine/CConsole.h declares
//   neither member: NF533-1, row-local respell). The local allocator-less `std::vector` struct stand-in is replaced by stlport/fable_containers.h (the parameter is unused).
//   Was ?ConsoleCommandList@CConsole@@SIXAAV1@ABU?$vector@VCGenericVar@@@std@@@Z.
#include "fable_compiler.h"
#include "stlport/fable_containers.h"
extern "C" int __cdecl strcmp(const char* a, const char* b);
#pragma intrinsic(strcmp)

#pragma pack(push, 1)
template <class T> class CBasicString { public:
    char*         PData;
    unsigned long StringLength;
    unsigned long DataLength : 31;
    bool          UseFastExtend : 1;
    bool operator==(const char* text) const;        // 0x004115A0
};
class CCharStringData { public:
    CBasicString<char> Data;
    long             NoRefs;
};
#pragma pack(pop)
class CCharString { public:
    CCharStringData* PStringData;
    ~CCharString();                                 // 0x0099EAE0
    FABLE_FORCEINLINE bool operator==(const char* text) const
    {
        if (PStringData == 0) {
            if (strcmp(text, "") == 0)
                return true;
            return false;
        }
        return PStringData->Data == text;
    }
};

class CGenericVar { public:                                // PDB 0x1c bytes
    void*         _vtable;
    long          Type;
    CCharString   ValString;
    long          ValSLONG;
    unsigned long ValULONG;
    bool          ValBool;
    float         ValFloat;
};

class CConsoleInputBase { public:
    virtual ~CConsoleInputBase();
    virtual void v01();
    virtual void v02();
    virtual CCharString GetTypeAsString() const;    // slot 3 (+0x0c): "command" for console commands
    CCharString Name;                               // +0x04
    const CCharString& GetName() const { return Name; }
};
struct CInputPointer {                              // CCountedPointer<CConsoleInputBase>
    CConsoleInputBase* Data;
    void*              Info;
    CConsoleInputBase* operator->() const { return Data; }
};
struct SInputNode {                                 // STLport _Rb_tree_node<pair<const CCharString, CCountedPointer<..>>>
    unsigned char  _M_color;
    SInputNode*    _M_parent;
    SInputNode*    _M_left;
    SInputNode*    _M_right;
    CCharString    first;                           // +0x10
    CInputPointer  second;                          // +0x14
};
struct CInputIterator {
    SInputNode* _M_node;
    SInputNode* operator->() const { return _M_node; }
    FABLE_FORCEINLINE CInputIterator& operator++()
    {
        SInputNode* x = _M_node;
        if (x->_M_right) {
            x = x->_M_right;
            while (x->_M_left) x = x->_M_left;
        } else {
            SInputNode* y = x->_M_parent;
            while (x == y->_M_right) { x = y; y = y->_M_parent; }
            if (x->_M_right != y) x = y;
        }
        _M_node = x;
        return *this;
    }
};
class CConsole { public:
    unsigned char  _pad00[0x40];                    // vptr, maps, command lines, HelpBarString
    SInputNode*    RegisteredConsoleInputsHeader;   // +0x40 map<CCharString, CCountedPointer<CConsoleInputBase>> header
    static void __fastcall ConsoleCommandList(CConsole& console, const std::vector<CGenericVar>& params);
public:
    void SendMessageToUser(const CCharString&);   // 0x009EB260
};

void __fastcall CConsole::ConsoleCommandList(CConsole& console, const std::vector<CGenericVar>& params)
{
    CInputIterator it;
    it._M_node = console.RegisteredConsoleInputsHeader->_M_left;
    for (; it._M_node != console.RegisteredConsoleInputsHeader; ++it)
    {
        if (it->second->GetTypeAsString() == "command")
            console.SendMessageToUser(it->second->GetName());
    }
}