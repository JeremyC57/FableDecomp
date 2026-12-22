// Leaf: ?Transfer@?$CBankRecordList@USSampleHeader@@@@QAE_NPAVPKSerialiseCParser@@@Z
// Flags: /EHsc
#define FABLE_RETAIL_BANK_LOAD_WRAPPER_PASS23
#define FABLE_RETAIL_SSAMPLEHEADER_FORMAT
#define FABLE_RETAIL_BANK_PLAY_FIELDS_PASS33
#define FABLE_RETAIL_CBANKRECORDS_SERIALISE
#define FABLE_RETAIL_CSTRING_BUILDERS
#define FABLE_RETAIL_CSTRING_DEFAULT_CTOR
#include <new>
#include "libpk/CBankProcessor.h"
#include "libpk/PKCAutoDelete.h"
class CUnprovenTransferVisitorBase_00C2ED90 { public: virtual void Visit(SSampleHeader*) = 0; virtual ~CUnprovenTransferVisitorBase_00C2ED90() { } };
class CUnprovenTransferVisitor_00C2ED90 : public CUnprovenTransferVisitorBase_00C2ED90 { public: virtual void Visit(SSampleHeader*); PKSerialiseCParser* Archive; unsigned long Failures; CUnprovenTransferVisitor_00C2ED90(PKSerialiseCParser*); };
template<> bool CBankRecordList<SSampleHeader>::Transfer(PKSerialiseCParser* archive)
{
    if (archive->IsReading()) {
        unsigned long count;
        if (!archive->TransferSize(&count))
            return false;
        MorphToArray();
        Reserve(count);
        while (count) {
            PKCAutoDelete<SSampleHeader> item(new SSampleHeader);
            if (!item->Serialise(*archive))
                return false;
            Add(item.Release());
            --count;
        }
        return true;
    } else {
        unsigned long count = GetCount();
        if (!archive->TransferSize(&count))
            return false;
        CUnprovenTransferVisitor_00C2ED90 visitor(archive);
        ForEach(&visitor);
        return visitor.Failures == 0;
    }
}
