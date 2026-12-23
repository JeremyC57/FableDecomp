// Behaviour test for CGenericException::CGenericException(const char*) (0x004FAC70), the inline constructor of the shared header: one byte, thrown with a
// text, caught as itself and as CExceptionBase.
#define FABLE_RETAIL_CWAVELOADER_PASS22_EXCEPTIONS
#define FABLE_RETAIL_CGENERICEXCEPTION_TEXT_CTOR
#include "engine/CGenericException.h"
#include <cstdio>
#include <cstdlib>
#include <cstring>
#define CHECK(x) if (!(x)) { std::printf("004fac70 FAIL: %s\n", #x); return 1; }
int main()
{
    CHECK(sizeof(CGenericException) == 1);
    int caught = 0;
    try { throw CGenericException("text"); } catch (CGenericException&) { caught = 1; } catch (...) { }
    CHECK(caught == 1);
    try { throw CGenericException("text"); } catch (CExceptionBase&) { caught = 2; } catch (...) { }
    CHECK(caught == 2);
    std::printf("OK_004fac70\n");
    return 0;
}
