// Behaviour test for NEntityEvents::CIsHitEventHitByShot::operator() (0x00810F70): portable model of the row (the hit event's
// CCountedPointer<CHitParameters> at +8 is asked IsShotStrike).
#include <cstdio>
class CHitParametersModel { public: bool Answer; bool IsShotStrike() const { return Answer; } };
struct CCountedPointerModel { CHitParametersModel* Data; CHitParametersModel* operator->() const { return Data; } };
class CEventHitBaseModel { public: void* vptr; long WorldFrame; CCountedPointerModel PHitParams; };
class CIsHitEventHitByShotModel { public: bool operator()(const CEventHitBaseModel* pevent) const; };
bool CIsHitEventHitByShotModel::operator()(const CEventHitBaseModel* pevent) const
{
    return pevent->PHitParams->IsShotStrike();
}
int main()
{
    CHitParametersModel yes, no; yes.Answer = true; no.Answer = false;
    CEventHitBaseModel e; e.vptr = 0; e.WorldFrame = 0; CIsHitEventHitByShotModel f;
    e.PHitParams.Data = &yes; bool a = f(&e);
    e.PHitParams.Data = &no; bool b = f(&e);
    if (a && !b) { std::printf("00810f70_TEST PASS\n"); return 0; }
    std::printf("00810f70_TEST FAIL\n");
    return 1;
}
