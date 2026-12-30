#include <stdlib.h>
#include <stdio.h>

// Links against the real reconstruction. The source tail-jumps through an IMPORT slot,
// so the test has to supply that slot: a C symbol spelled `_imp___onexit` is emitted
// as `__imp___onexit`, which is exactly the name `__declspec(dllimport) _onexit`
// resolves to. That lets BOTH branches run here (the old test could only reach one).

// The row defines the CRT function _onexit itself (atonexit.obj); stdlib.h declares it. The library's onexit.obj defines _onexit and
// atexit together: the atexit below keeps it out, so the call can only reach the row's object.
extern "C" int __cdecl atexit(void (__cdecl *)(void)) { return 0; }
extern "C" _onexit_t* __onexitend = 0;
extern "C" _onexit_t* __onexitbegin = 0;

static int g_dllCalls;
static int g_crtCalls;
static _onexit_t g_seenFunction;
static _onexit_t** g_seenFirst;
static _onexit_t** g_seenLast;

static int __cdecl Callback() { return 0; }

extern "C" _onexit_t __cdecl __dllonexit(
    _onexit_t function, _onexit_t** first, _onexit_t** last)
{
    ++g_dllCalls; g_seenFunction = function; g_seenFirst = first; g_seenLast = last;
    return function;
}

static _onexit_t __cdecl FakeOnExit(_onexit_t function)
{
    ++g_crtCalls;
    return function;
}

extern "C" _onexit_t (__cdecl *_imp___onexit)(_onexit_t) = &FakeOnExit;

int main()
{
    __onexitbegin = 0;
    _onexit(&Callback);
    if (g_dllCalls != 1 || g_seenFunction != &Callback) return 1;
    if (g_seenFirst != &__onexitbegin || g_seenLast != &__onexitend) return 2;

    __onexitbegin = reinterpret_cast<_onexit_t*>(-1);
    if (_onexit(&Callback) != &Callback) return 3;
    if (g_dllCalls != 1 || g_crtCalls != 1) return 4;

    printf("GLOBAL_ONEXIT_TEST PASS\n");
    return 0;
}
