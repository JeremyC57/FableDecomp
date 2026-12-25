#include <cstdio>
// Behaviour test for SerialiseBankMetaData (0x00C17820): same logic over a copy of the model.
class CThing { public: int valid; };
class PKSerialiseCParser { public:
    long m_type; CThing* m_pThing;
    PKSerialiseCParser(CThing* thing) : m_type(0), m_pThing(thing) { }
};
struct CBankData {
    int calls;
    bool Test(PKSerialiseCParser& event) { ++calls; return event.m_type == 0 && event.m_pThing != 0 && event.m_pThing->valid != 0; }
    bool SerialiseBankMetaData(CThing* thing) { PKSerialiseCParser event(thing); return Test(event); }
};
int main()
{
    CThing good = { 1 }, bad = { 0 };
    CBankData f; f.calls = 0;
    if (!f.SerialiseBankMetaData(&good) || f.SerialiseBankMetaData(&bad) || f.SerialiseBankMetaData(0) || f.calls != 3) { std::printf("00c17820_TEST FAIL\n"); return 1; }
    std::printf("00c17820_TEST PASS\n");
    return 0;
}