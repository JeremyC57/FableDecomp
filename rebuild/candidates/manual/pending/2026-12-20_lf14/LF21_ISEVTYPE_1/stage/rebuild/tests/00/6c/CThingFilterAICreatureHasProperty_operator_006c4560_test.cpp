// Behaviour test for NEntityEvents::CIsEventOfType::operator() (model: the event type is slot 1, CEventBase::GetType) (0x006C4560)
#include <cstdio>
#include <cstring>

class CEventBaseModel { public: long m_type; virtual ~CEventBaseModel() { } virtual long GetType() const { return m_type; } };
class CIsEventOfTypeModel { public:
    long m_property;
    bool operator()(const CEventBaseModel& event) const { return event.GetType() == m_property; }
};
#define CHECK(c) if (!(c)) { std::printf("006c4560_TEST FAIL\n"); return 1; }
int main()
{
    CEventBaseModel c; c.m_type = 3;
    CIsEventOfTypeModel f = { 3 };
    CHECK(f(c));
    c.m_type = 4;
    CHECK(!f(c));
    std::printf("006c4560_TEST PASS\n");
    return 0;
}