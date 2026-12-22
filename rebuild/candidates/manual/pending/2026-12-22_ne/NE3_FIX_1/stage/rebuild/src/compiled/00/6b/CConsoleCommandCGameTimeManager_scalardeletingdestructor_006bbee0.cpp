// CConsoleCommand<CGameTimeManager>::`scalar deleting destructor'(unsigned int) -- run ~CConsoleCommandBase, then operator delete when bit 0 of the flags is set
// Leaf: ??_G?$CConsoleCommand@VCGameTimeManager@@@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006BBEE0, 30 bytes, `ret 4`. Slot 0 of the RTTI class table 0x0125D668 (CConsoleCommand<CGameTimeManager>).
// Callees: CConsoleCommandBase::~CConsoleCommandBase 0x00414F90 (the class's own destructor is implicit and adds nothing), operator delete 0x00BFE9BC.
#define FABLE_RETAIL_CGENERICVAR_PASS27
#define FABLE_RETAIL_PROCESS_COMMAND_LINE_PASS29
#define FABLE_RETAIL_CCONSOLEINPUTBASE_INLINE_DTOR
#define FABLE_RETAIL_CCONSOLECOMMANDBASE_DTOR_DECL
#include "engine/CConsoleCommandBase.h"

template <class T> class CConsoleCommand : public CConsoleCommandBase {   // vtable 0x0125D668, 0x1C bytes
protected:
    virtual bool ProcessCommandLine(const CCharString&, CConsole&);
    virtual CCharString GetFormattedName() const;
    virtual CCharString GetTypeAsString() const;
    virtual CCharString GetHelp();
    virtual void CallCommandFunction(const std::vector<CGenericVar>& args) const;
private:
    T* PObject;                                                           // +0x14
    void (__fastcall* PFunction)(T& object, const std::vector<CGenericVar>& args);   // +0x18
};

class CGameTimeManager;

namespace {
// Fidelity: scaffolding, not retail (as in the landed 0x00413780): the smallest construction of the class, so this file emits its class table and
// with it the scalar deleting destructor (both pick-any COMDATs). Internal to this file.
CConsoleCommandBase* ReferenceConsoleCommandVtable()
{
    return new CConsoleCommand<CGameTimeManager>;
}
}
