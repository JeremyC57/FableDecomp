// behaviour test for 0x0099A380 CBaseObject::CBaseObject(), linked against the built constructor: the back-link is
// cleared, the vtable installed (virtual destructor dispatch reaches CBaseObject's), this returned
// (seen by calling the destructor: it clears the object's record and falls back to the base class table)
#include <cstdio>
#include <cstring>
#include <new>
unsigned long GNoInitClassesInitialised, GNoInitClassesInstantiated;   // of the row's file, not used here
int main();
class CBaseObject;
class CBaseObjectPointer { public: CBaseObject* object; unsigned long refcount; };
class CBaseObject {
    friend int ::main();
protected:
    CBaseObject();
    virtual ~CBaseObject();
public:
    CBaseObjectPointer* IntelligentPointer;
};
int main()
{
    if (sizeof(CBaseObject) != 8) { std::printf("0099a380_TEST FAIL size\n"); return 1; }
    unsigned char buf[sizeof(CBaseObject)];
    std::memset(buf, 0xCD, sizeof(buf));
    CBaseObject* p = new (buf) CBaseObject();
    unsigned long table = *(unsigned long*)buf;
    bool ok = (void*)p == (void*)buf && p->IntelligentPointer == 0 && table != 0xCDCDCDCDu;
    CBaseObjectPointer record = { p, 1 };
    p->IntelligentPointer = &record;
    p->~CBaseObject();
    ok = ok && record.object == 0 && record.refcount == 1 && p->IntelligentPointer == 0 && *(unsigned long*)buf != table;
    if (!ok) { std::printf("0099a380_TEST FAIL\n"); return 1; }
    std::printf("0099a380_TEST PASS\n");
    return 0;
}
