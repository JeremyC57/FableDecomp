// Links the row object: CVirtualKeyboard::Confirm: only once and only with a name; an open input method is told to end its string.
#include <stdio.h>
#include <string.h>
class CWideString { public: CWideString(int length) : Length(length) {} ~CWideString(); long GetLength() const; long Length; };
namespace NUISystem { class CIME { public: static CIME& __fastcall Get(); bool IsIMEActive() const; void FinaliseString(bool accept); }; }
class CVirtualKeyboard { public: void Confirm(); CWideString GetProfileName() const; };
static int g_length, g_names, g_ended, g_finals; static bool g_active, g_accept; static const void *g_keyboard, *g_ime;
CWideString::~CWideString() { ++g_ended; if (Length != g_length) g_ended = 100; }
long CWideString::GetLength() const { return Length; }
CWideString CVirtualKeyboard::GetProfileName() const { ++g_names; g_keyboard = this; return CWideString(g_length); }
NUISystem::CIME& NUISystem::CIME::Get() { return *(NUISystem::CIME*)0x01230000; }
bool NUISystem::CIME::IsIMEActive() const { return this == (void*)0x01230000 && g_active; }
void NUISystem::CIME::FinaliseString(bool accept) { ++g_finals; g_ime = this; g_accept = accept; }
#define CHECK(x) if (!(x)) { printf("00851920_TEST FAIL line %d\n", __LINE__); return 1; }
int main()
{
    unsigned char board[16]; memset(board, 0, sizeof board); board[4] = 1; CVirtualKeyboard* keyboard = (CVirtualKeyboard*)board;
    keyboard->Confirm();                                                       // no name
    CHECK(g_names == 1 && g_ended == 1 && g_keyboard == board && board[4] == 1 && board[5] == 0 && g_finals == 0)
    g_length = 1; keyboard->Confirm();                                         // a name, no input method
    CHECK(g_names == 2 && g_ended == 2 && board[4] == 0 && board[5] == 1 && g_finals == 0)
    board[4] = 1; g_active = true; keyboard->Confirm();                        // done before
    CHECK(g_names == 2 && g_ended == 2 && board[4] == 1 && board[5] == 1 && g_finals == 0)
    board[5] = 0; keyboard->Confirm();
    CHECK(g_names == 3 && g_ended == 3 && board[4] == 0 && board[5] == 1 && g_finals == 1 && g_accept && g_ime == (void*)0x01230000)
    printf("00851920_TEST PASS\n");
    return 0;
}
