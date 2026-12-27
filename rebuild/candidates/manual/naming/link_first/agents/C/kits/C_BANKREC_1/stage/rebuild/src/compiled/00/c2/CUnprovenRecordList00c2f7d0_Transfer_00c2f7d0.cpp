// CRecordList<SSampleHeader>::Transfer(PKSerialiseCParser* archive) -- reads the sample records of a bank into the list, or sends the list's records through a writer
// Leaf: ?Transfer@?$CRecordList@USSampleHeader@@@@QAE_NPAUPKSerialiseCParser@@@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C2F7D0, 410 bytes, thiscall, `ret 4`, EH-framed.
// Identity: descriptive; this part of libpk has no PDB and no RTTI. CBankData::Transfer 0x00C2EE80 calls the three lists one after the other; the class of the
//   list is the one of its constructor (libpk/CBankRecordLists.h). The record is SSampleHeader, 0x20 bytes: constructor 0x00C3B930, destructor 0x00C3B840, Serialise 0x00C3B850.
// Naming (kit C_BANKREC_1): the self was ?Transfer@CUnprovenRecordList_00c2f7d0@@QAE_NPAVPKSerialiseCParser@@@Z.
#define FABLE_RETAIL_BANK_LOAD_WRAPPER_PASS23
#define FABLE_RETAIL_SSAMPLEHEADER_FORMAT
#define FABLE_RETAIL_BANK_PLAY_FIELDS_PASS33
#define FABLE_RETAIL_CBANKRECORDS_SERIALISE
#define FABLE_RETAIL_PKSERIALISECPARSER_READER_PASS23
#define FABLE_RETAIL_PKSERIALISECPARSER_TRANSFER
#define FABLE_RETAIL_SDRIVERRECORD_NAME
#define FABLE_RETAIL_CEVENTRECORD_ARRAY
#define FABLE_RETAIL_PKCAUTODELETEARRAY_ULONG
#define FABLE_RETAIL_CSTRING_BUILDERS
#define FABLE_RETAIL_CSTRING_DEFAULT_CTOR
#define FABLE_RETAIL_CRECORDLIST_TRANSFER
#include <new>
#include "libpk/CBankRecordLists.h"
#include "libpk/CBankRecordVisitors.h"
#include "libpk/PKCAutoDelete.h"

CSampleHeaderWriter::~CSampleHeaderWriter()       // 0x00C2F3B0
{
}

template<> bool CRecordList<SSampleHeader>::Transfer(PKSerialiseCParser* archive)
{
    if (archive->IsReading()) {
        unsigned long count;
        if (!archive->TransferSize(&count))
            return false;
        m_list.MorphToArray();
        m_list.Reserve(count);
        while (count) {
            PKCAutoDelete<SSampleHeader> item(new SSampleHeader);
            if (!item->Serialise(*archive))
                return false;
            m_list.Add(item.Release());
            --count;
        }
        return true;
    } else {
        unsigned long count = m_list.GetCount();
        if (!archive->TransferSize(&count))
            return false;
        CSampleHeaderWriter writer(archive);
        m_list.ForEach(&writer);
        return writer.Failures == 0;
    }
}
