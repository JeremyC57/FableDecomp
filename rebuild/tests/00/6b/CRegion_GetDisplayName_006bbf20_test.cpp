// Behaviour test for 0x006BBF20 CRegion::GetDisplayName (NF413: linked): links the row object (the function is declared here, not
// defined) and checks that it compares nameB with retail's pooled "" (0x0122D70E) and returns nameB when they differ, else nameA.
//
// Test taken from the Codex pass 33 unit rows/00605ce0/respell/006bbf20: the landed test does not link or pass against the respelt object. The comments above are the landed test's.
#define FABLE_TEST_LINK_SUBJECT
#include <assert.h>
#include <stdio.h>
#include <string.h>
struct StringBlock { const char* text; unsigned long length, capacity; unsigned char fastExtend; };
class CCharString { public: StringBlock* data; bool operator!=(const char*) const; };
class CRegion { public: const CCharString& GetDisplayName() const; };
#ifndef FABLE_TEST_NATIVE_PANEL
inline bool CCharString::operator!=(const char* text) const
{
    return strcmp(data ? data->text : "", text) != 0;
}
#endif
int main()
{
    unsigned long region[0x58/4] = {0};
    CCharString* name = reinterpret_cast<CCharString*>(&region[0x18/4]);
    CCharString* display = reinterpret_cast<CCharString*>(&region[0x1c/4]);
    for (unsigned i = 0; i < 8192; ++i) {
        const char* value = i%3 ? "Bowerstone" : "";
        StringBlock named = {"Oakvale", 7, 8, 0};
        StringBlock shown = {value, static_cast<unsigned long>(strlen(value)),
                             static_cast<unsigned long>(strlen(value))+1, 0};
        name->data = (i & 2) ? &named : 0;
        display->data = (i & 1) ? &shown : 0;
        const bool useDisplay = display->data != 0 && *value != 0;
        assert((*display != "") == useDisplay);
        const CCharString& selected = reinterpret_cast<CRegion*>(region)->GetDisplayName();
        assert(&selected == (useDisplay ? display : name));
        assert(name->data == ((i & 2) ? &named : 0));
        assert(display->data == ((i & 1) ? &shown : 0));
    }
    puts("006bbf20_TEST PASS 8192 region name identity and empty-text cases");
    return 0;
}
