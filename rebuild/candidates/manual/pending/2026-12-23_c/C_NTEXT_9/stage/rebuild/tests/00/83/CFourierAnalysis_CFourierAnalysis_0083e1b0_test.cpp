// Links the row object: CThingScriptUIDReplacer::GetReplacedUIDScript gives the string at the start of the object.
#include <stdio.h>
#include <string.h>
class CCharString;
class CThingScriptUIDReplacer { public: const CCharString& GetReplacedUIDScript() const; };
#define CHECK(x) if (!(x)) { printf("0083e1b0_TEST FAIL line %d\n", __LINE__); return 1; }
int main()
{
    unsigned long replacer[2] = { 1, 2 };
    CHECK((const void*)&((const CThingScriptUIDReplacer*)replacer)->GetReplacedUIDScript() == replacer)
    CHECK((const void*)&((const CThingScriptUIDReplacer*)&replacer[1])->GetReplacedUIDScript() == &replacer[1])
    printf("OK_0083e1b0\n");
    return 0;
}
