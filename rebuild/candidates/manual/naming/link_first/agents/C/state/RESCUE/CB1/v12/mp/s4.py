from sw import *
from s3 import put,P
P.clear()
P['reset_i']='''#pragma optimize("s", on)
template<> inline void CCountedPointer<NUISystem::CComponent>::Reset(NUISystem::CComponent* data)
{
    ReleaseData();
    Data = data;
    if (data)
        Info = new CCPPointerInfo(1, DeleteData, (void*)Data);
}
#pragma optimize("", on)'''
P['rel_i']='''#pragma optimize("s", on)
template<> inline void CCountedPointer<NUISystem::CComponent>::ReleaseData()
{
    if (Info) {
        --Info->RefCount;
        if (Info->RefCount == 0) {
            Info->DeleteFunc(Info->Data);
            delete Info;
        }
    }
    Data = 0;
    Info = 0;
}
#pragma optimize("", on)'''
P['dtor_i']='''#pragma optimize("s", on)
template<> inline CCountedPointer<NUISystem::CComponent>::~CCountedPointer() { ReleaseData(); }
#pragma optimize("", on)'''
if __name__=='__main__':
    t('i_reset',put(['reset_i'])); t('i_rel',put(['rel_i'])); t('i_dtor',put(['dtor_i'])); t('i_all',put(['rel_i','dtor_i','reset_i']))
