// Exercise the landed unit, including the return path after the diagnostic hook repairs the implementation.
#include <stdio.h>
#include <string.h>
#include "../src/compiled/00/c1/CUnprovenMorphableHandle00C185B0_Slot9_00c181a0.cpp"

char* _afxPchNil = (char*)"";
AssertHook g_pfnAssertHook;
static PKCTRMorphable* receiver;
static PKCContainer_00c17b70* repair;
static char message[128];
static int calls, logged, breaks, destroyed, bad;
static int value;

CString& CString::operator<<(const char* text)
{
    if (m_pchData == _afxPchNil)
        message[0] = 0;
    strcat(message, text);
    m_pchData = message;
    return *this;
}

CString& CString::operator<<(long number)
{
    char buffer[32];
    sprintf(buffer, "%ld", number);
    return *this << buffer;
}

CString::~CString()
{
    ++destroyed;
}

CDebugBreak::CDebugBreak()
{
    if (destroyed != breaks + 1)
        bad = 1;
    ++breaks;
    receiver->Implementation = repair;
}

static void __fastcall Log(const char* text)
{
    ++logged;
    if (strcmp(text, ".\\PKCTRMorphable.cpp(104) : Error: NULL implimentation\n"))
        bad = 1;
}

// Complete both fixture vtables. Dispatch to a different slot fails the test.
PKCTRMorphable::PKCTRMorphable(long) : Implementation(0) { }
PKCTRMorphable::~PKCTRMorphable() { }
PKCContainer_00c17b70::~PKCContainer_00c17b70() { }
int PKCTRMorphable::IsArray() { bad = 1; return 0; }
int PKCTRMorphable::IsTree() { bad = 1; return 0; }
void PKCTRMorphable::MorphToArray(void*) { bad = 1; }
void PKCTRMorphable::MorphToTree(void*) { bad = 1; }
void PKCTRMorphable::Reserve(long) { bad = 1; }
void PKCTRMorphable::Add(void*, void*) { bad = 1; }
void PKCTRMorphable::Remove(void*, void*) { bad = 1; }
void* PKCTRMorphable::Find(void*, const void*) { bad = 1; return 0; }
void* PKCTRMorphable::FindByKey(void*, const void*) { bad = 1; return 0; }
long PKCTRMorphable::GetCount() { bad = 1; return 0; }
void* PKCTRMorphable::GetFirst() { bad = 1; return 0; }
void* PKCTRMorphable::GetLast() { bad = 1; return 0; }
void PKCTRMorphable::ForEach(void*) { bad = 1; }
int PKCContainer_00c17b70::IsArray() { bad = 1; return 0; }
int PKCContainer_00c17b70::IsTree() { bad = 1; return 0; }
void PKCContainer_00c17b70::MorphToArray(void*) { bad = 1; }
void PKCContainer_00c17b70::MorphToTree(void*) { bad = 1; }
void PKCContainer_00c17b70::Reserve(long) { bad = 1; }
void PKCContainer_00c17b70::Add(void*, void*) { bad = 1; }
void PKCContainer_00c17b70::Remove(void*, void*) { bad = 1; }
void* PKCContainer_00c17b70::Find(void*, const void*) { bad = 1; return 0; }
void* PKCContainer_00c17b70::FindByKey(void*, const void*) { bad = 1; return 0; }
long PKCContainer_00c17b70::GetCount() { bad = 1; return 0; }
void* PKCContainer_00c17b70::GetFirst() { bad = 1; return 0; }
void* PKCContainer_00c17b70::GetLast() { bad = 1; return 0; }
void PKCContainer_00c17b70::ForEach(void*) { bad = 1; }

void* PKCContainer_00c17b70::GetItemByIndex(long argument)
{
    if (argument != 37)
        bad = 1;
    ++calls;
    return &value;
}

static bool CheckForwarding()
{
    PKCTRMorphable owner(0);
    PKCContainer_00c17b70 impl;
    receiver = &owner;
    repair = &impl;
    g_pfnAssertHook = Log;

    owner.Implementation = &impl;
    if (owner.GetItemByIndex(37) != &value) return false;
    if (bad || calls != 1 || destroyed || breaks || logged)
        return false;

    owner.Implementation = 0;
    if (owner.GetItemByIndex(37) != &value) return false;
    if (bad || calls != 2 || destroyed != 1 || breaks != 1 || logged != 1)
        return false;

    g_pfnAssertHook = 0;
    owner.Implementation = 0;
    if (owner.GetItemByIndex(37) != &value) return false;
    return !bad && calls == 3 && destroyed == 2 && breaks == 2 && logged == 1;
}

int main()
{
    if (!CheckForwarding()) {
        puts("00c181a0_TEST FAIL");
        return 1;
    }
    puts("00c181a0_TEST PASS");
    return 0;
}
