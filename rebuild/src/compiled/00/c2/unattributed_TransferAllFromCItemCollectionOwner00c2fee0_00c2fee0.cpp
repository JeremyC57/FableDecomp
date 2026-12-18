// Leaf: ?TransferAllFrom@?$CRecordList@USSampleHeader@@@@UAEXPAV?$PKCTRList@USSampleHeader@@@@@Z
// Retail 0x00C2FEE0. Slot 16 at 012b4a70 and 012b4b48 reserves the combined count and moves each item using list slots 11, 8 and 9. CBankData 00c2eed0 builds the sample list at +0 through 00c304f0. AddSamples 00c2e270 iterates the SSampleHeader records with slots 13 and 15.
#include "libpk/PKCTRList.h"
struct SSampleHeader;

template<class Record>
struct CRecordList : PKCTRList<Record> {
    virtual void TransferAllFrom(PKCTRList<Record>* source);
};

template<> void CRecordList<SSampleHeader>::TransferAllFrom(PKCTRList<SSampleHeader>* source)
{
    m_pImpl->Reserve(source->GetCount() + m_pImpl->GetCount());
    for (SSampleHeader* item = source->GetFirst(); item; item = source->GetFirst()) {
        source->Remove(item);
        Add(item);
    }
}
