// Test for CConsoleInputBase::`scalar deleting destructor' @ 0x00413480 (wfb1 2026-12-01): deleting a console input through its base pointer
// runs the destructor chain down to CConsoleInputBase (the Name string destroyed once) and frees the block once; the destructor alone
// (flags 0, an explicit base destructor call on a stack object) destroys the Name and frees nothing. The class comes from
// engine/CConsoleCommandBase.h; CCharString's constructor / destructor are counting stubs.
#define FABLE_RETAIL_CGENERICVAR_PASS27
#define FABLE_RETAIL_PROCESS_COMMAND_LINE_PASS29
#define FABLE_RETAIL_CCONSOLEINPUTBASE_INLINE_DTOR
#include <cstdio>
#include <cstdlib>
#include "engine/CGenericVar.h"
#include "engine/CConsoleCommandBase.h"
static int g_string_dtors = 0, g_deletes = 0;
CCharString::CCharString() { }
CCharString::~CCharString() { ++g_string_dtors; }
void* operator new(size_t size) { return std::malloc(size); }
void operator delete(void* block) { ++g_deletes; std::free(block); }

class CTestInput : public CConsoleInputBase {
protected:
    virtual bool ProcessCommandLine(const CCharString&, CConsole&) { return true; }
    virtual CCharString GetFormattedName() const { return CCharString(); }
    virtual CCharString GetTypeAsString() const { return CCharString(); }
    virtual CCharString GetHelp() { return CCharString(); }
};

int main()
{
    int fails = 0;
    {
        CTestInput on_stack;
    }
    if (g_string_dtors != 1 || g_deletes != 0) fails |= 1;
    CConsoleInputBase* input = new CTestInput;
    delete input;
    if (g_string_dtors != 2 || g_deletes != 1) fails |= 2;
    if (fails) { std::printf("CLandscapeBackgroundPatch_00413480_TEST FAIL %d\n", fails); return 1; }
    std::printf("CLandscapeBackgroundPatch_00413480_TEST PASS\n");
    return 0;
}
