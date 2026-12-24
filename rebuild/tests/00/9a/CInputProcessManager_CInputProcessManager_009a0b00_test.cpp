// Behaviour model of 0x009A0B00 CFontBank::~CFontBank (the empty destructor): the class table is CFontBank's again, then the name string is
// destroyed, then the base. Self-contained: the function is emitted by the unit of ~CStreamingFontBank (Option S thin row), and its bytes
// and relocations are graded against retail.
#include <cstdio>
static int g_order = 0, g_name = 0, g_base = 0, g_kindInBody = 0;
class CName { public: ~CName() { g_name = ++g_order; } };
class CBase { public: virtual int Kind() { return 0; } virtual ~CBase() { g_base = ++g_order; } };
class CFontBankModel : public CBase { public: unsigned long FontHeight; CName Name; void* PManager; virtual int Kind() { return 1; } virtual ~CFontBankModel() { g_kindInBody = Kind(); } };
class CDerivedModel : public CFontBankModel { public: virtual int Kind() { return 2; } };
int main()
{
    CFontBankModel* bank = new CDerivedModel; bank->FontHeight = 7; bank->PManager = 0; delete bank;
    bool ok = g_kindInBody == 1 && g_name == 1 && g_base == 2;
    std::printf(ok ? "DTOR_SEQUENCE_OK\n" : "DTOR_SEQUENCE_FAIL\n");
    return ok ? 0 : 1;
}
