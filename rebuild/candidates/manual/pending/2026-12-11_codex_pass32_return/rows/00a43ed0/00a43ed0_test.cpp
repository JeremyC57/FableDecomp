#include <stdio.h>
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CLIPSYNCDATABANK_ENTRIES
#define FABLE_RETAIL_STLP_VECTOR_ORIGINAL_RESIZE_INSERT_CHAIN_PASS22
#define FABLE_RETAIL_STLP_VECTOR_FILL_INSERT_DECL_ONLY
#include "rebuild_abi.h"
#include "engine/CLipSyncDataBankEntry.h"
#include "stlport/fable_containers.h"

typedef std::vector<CLipSyncDataBankEntry> Entries;
static Entries* receiver;
static Entries::iterator position;
static Entries::size_type count;
static const CLipSyncDataBankEntry* value;
static unsigned calls;

template <>
void Entries::_M_fill_insert(iterator pos, size_type n, const CLipSyncDataBankEntry& x)
{
    ++calls;
    receiver = this;
    position = pos;
    count = n;
    value = &x;
}

#ifdef FABLE_TEST_LINK_SUBJECT
template <> void Entries::insert(iterator, size_type, const CLipSyncDataBankEntry&);
#endif

int main()
{
    Entries entries;
    CLipSyncDataBankEntry element;
    entries.insert(entries.begin(), 0, element);
    if (calls != 1 || receiver != &entries || position != entries.begin() || count != 0 || value != &element)
        return 1;
    entries.insert(entries.end(), 3, element);
    if (calls != 2 || receiver != &entries || position != entries.end() || count != 3 || value != &element)
        return 1;
    puts("00a43ed0_TEST PASS");
    return 0;
}
