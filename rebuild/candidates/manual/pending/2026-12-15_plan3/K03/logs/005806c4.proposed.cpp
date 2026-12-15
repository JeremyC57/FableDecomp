#pragma optimize("s",on)
// CPersistContext::Transfer<EHeroTrainingStatus>(const char* name, EHeroTrainingStatus& value) -- the two-argument overload:
// transfer with the type's default value (zero), forwarding to the three-argument instance 0x00580371.
// Retail 0x005806c4. Genuine thiscall member (this in ecx, passed through unspilled), 2 stack args, ret 8: zeroes a local
// temporary and calls 0x00580371 with (name, value, temporary).
// Identity (PLAN3 K03, n14 Q5-6): Ego_r.pdb ??$Transfer@W4EHeroTrainingStatus@@@CPersistContext@@QAEXPBDAAW4EHeroTrainingStatus@@@Z
// (engine/EHeroTrainingStatus.h names this address too); its callee is the EHeroTrainingStatus instance of the three-argument
// template (retail RTTI of the wrapper vtable 0x0124F2F4 that 0x00580371 stores). The default comes from
// CPersistContext::GetDefaultVal<EHeroTrainingStatus>() (Ego_r.pdb, protected static), inline here: the zeroed temporary.
// Was spelt ?Transfer_long_@CPersistContext@@QAEXPADPAJ@Z calling an extern "C" PersistHelper_580371 stand-in.

#include "engine/EHeroTrainingStatus.h"

class CPersistContext
{ public:
    template <class T> void Transfer(const char* name, T& value, const T& defaultValue);   // 0x00580371 for EHeroTrainingStatus
    template <class T> void Transfer(const char* name, T& value);
protected:
    template <class T> static T __fastcall GetDefaultVal() { return T(); }
};

template <class T>
void CPersistContext::Transfer(const char* name, T& value)
{
    Transfer(name, value, GetDefaultVal<T>());
}

template void CPersistContext::Transfer<EHeroTrainingStatus>(const char* name, EHeroTrainingStatus& value);
