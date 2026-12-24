// Behaviour test for 0x009CB910 CBankCreatorException::CBankCreatorException(const CCharString&): links the row object. The entry symbol is
// default-constructed first, then the error text is copied from the argument.
#include <stdio.h>
static int g_seq = 0;
class CCharString { public:
    unsigned long Word;                 // 4 bytes, as the row's CCharString
    CCharString();
    CCharString(const CCharString& other);
    ~CCharString();
};
class CBankCreatorException { public:
    CBankCreatorException(const CCharString& error_text);   // defined by the row
    CCharString EntrySymbol;            // +0
    CCharString ErrorText;              // +4
};
static const CCharString* g_source = 0;
static int g_default_at = 0, g_copy_at = 0;
CCharString::CCharString() { Word = 0x11; g_default_at = ++g_seq; }
CCharString::CCharString(const CCharString& other) { Word = other.Word; g_source = &other; g_copy_at = ++g_seq; }
CCharString::~CCharString() { }

int main()
{
    CCharString text;
    text.Word = 0xDEAD;
    g_seq = 0; g_default_at = 0;
    CBankCreatorException e(text);
    bool ok = g_seq == 2 && g_default_at == 1 && g_copy_at == 2 && g_source == &text
        && e.EntrySymbol.Word == 0x11 && e.ErrorText.Word == 0xDEAD;
    printf(ok ? "COMBBLEND_OK\n" : "COMBBLEND_FAIL\n");
    return ok ? 0 : 1;
}
