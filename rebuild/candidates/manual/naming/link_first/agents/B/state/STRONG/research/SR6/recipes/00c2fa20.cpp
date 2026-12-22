// Leaf: ?Transfer@?$CBankRecordList@USDriverRecord@@@@QAE_NPAVPKSerialiseCParser@@@Z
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
class CUnprovenTransferVisitorBase_00C2EDC0 { public: virtual void Visit(SDriverRecord*) = 0; virtual ~CUnprovenTransferVisitorBase_00C2EDC0() { } };
class CUnprovenTransferVisitor_00C2EDC0 : public CUnprovenTransferVisitorBase_00C2EDC0 { public: virtual void Visit(SDriverRecord*); PKSerialiseCParser* Archive; unsigned long Failures; CUnprovenTransferVisitor_00C2EDC0(PKSerialiseCParser*); };
template<> bool CBankRecordList<SDriverRecord>::Transfer(PKSerialiseCParser* archive)
{
    if (archive->IsReading()) {
        unsigned long count;
        if (!archive->TransferSize(&count))
            return false;
        MorphToArray();
        Reserve(count);
        while (count) {
            PKCAutoDelete<SDriverRecord> item(new SDriverRecord);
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
        CUnprovenTransferVisitor_00C2EDC0 visitor(archive);
        ForEach(&visitor);
        return visitor.Failures == 0;
    }
}
