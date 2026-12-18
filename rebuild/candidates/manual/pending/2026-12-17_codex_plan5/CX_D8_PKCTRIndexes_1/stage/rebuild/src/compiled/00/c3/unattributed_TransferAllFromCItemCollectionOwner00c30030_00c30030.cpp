// Leaf: ?TransferAllFrom@?$CRecordList@USDriverRecord@@@@UAEXPAV?$PKCTRList@USDriverRecord@@@@@Z
// Retail 0x00C30030. Slot 16 at 012b4ab8 and 012b4b90 reserves the combined count and moves each item using list slots 11, 8 and 9. CBankData 00c2eed0 builds the driver list at +0x10 through 00c305e0. AddDrivers 00c2e480 iterates its SDriverRecord records.
#include "libpk/PKCTRList.h"
struct SDriverRecord;

template<class Record>
struct CRecordList : PKCTRList<Record> {
    virtual void TransferAllFrom(PKCTRList<Record>* source);
};

template<> void CRecordList<SDriverRecord>::TransferAllFrom(PKCTRList<SDriverRecord>* source)
{
    m_pImpl->Reserve(source->GetCount() + m_pImpl->GetCount());
    for (SDriverRecord* item = source->GetFirst(); item; item = source->GetFirst()) {
        source->Remove(item);
        Add(item);
    }
}
