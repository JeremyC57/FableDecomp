// Behaviour test for NEntityEvents::CEventHitBase::IsDecapitate() (0x00810F10): portable model of the row (the hit event's
// CCountedPointer<CHitParameters> at +8; CHitParameters::IsDecapitate reads its flag byte at +0x1B, inline).
#include <cstdio>
class CHitParametersModel { public: unsigned char pad[0x1b]; bool Decapitate; bool IsDecapitate() const { return Decapitate; } };
struct CCountedPointerModel { CHitParametersModel* Data; CHitParametersModel* operator->() const { return Data; } };
class CEventHitBaseModel { public: void* vptr; long WorldFrame; CCountedPointerModel PHitParams; bool IsDecapitate() const; };
bool CEventHitBaseModel::IsDecapitate() const
{
    return PHitParams->IsDecapitate();
}
int main()
{
    CHitParametersModel yes, no; yes.Decapitate = true; no.Decapitate = false;
    CEventHitBaseModel e; e.vptr = 0; e.WorldFrame = 0;
    e.PHitParams.Data = &yes; bool a = e.IsDecapitate();
    e.PHitParams.Data = &no; bool b = e.IsDecapitate();
    if (a && !b) { std::printf("OK_00810f10\n"); return 0; }
    std::printf("00810f10_TEST FAIL\n");
    return 1;
}
