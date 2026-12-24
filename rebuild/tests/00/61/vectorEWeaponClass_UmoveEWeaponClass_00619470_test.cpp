// Behaviour test for 0x00619470 CPersistContext_TransferableVector<ECategory>::Resize: called through the vtable slot, it hands the count and a zero
// value to the transferred vector's own resize (here a recorder that also resizes a fixed buffer).
#include <stdio.h>
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_VALUE_DECL_ONLY
#include "engine/CHeroLogBook.h"
#include "engine/CPersistContext_TransferableVector.h"
typedef CHeroLogBook::CHeroLogBookEntry::ECategory ECategory;
typedef std::vector<ECategory, std::allocator<ECategory> > CCategories;
typedef CPersistContext_TransferableVector<ECategory> CTransferable;

static CCategories* g_vector = 0;
static long g_calls = 0;
static unsigned int g_size = 0;
static long g_value = -1;
template <> void CCategories::resize(size_type size, const ECategory& value)
{
    ++g_calls;
    g_vector = this;
    g_size = size;
    g_value = (long)value;
}
template <> long CTransferable::Size() { return -1; }
template <> void CTransferable::TransferOut(CPersistContext&, CCharString&, long) { }
template <> void CTransferable::TransferIn(CPersistContext&, CStringParser&, long) { }
template <> void CTransferable::Resize(long size);

int main()
{
    long failures = 0;
    CCategories first, second;
    CTransferable a(first), b(second);
    CPersistContext_TransferableVectorGenericType* item = &a;
    item->Resize(5);
    if (g_calls != 1 || g_vector != &first || g_size != 5 || g_value != 0) ++failures;
    g_value = -1;
    item = &b;
    item->Resize(0);
    if (g_calls != 2 || g_vector != &second || g_size != 0 || g_value != 0) ++failures;
    if (!first.empty() || !second.empty()) ++failures;
    printf(failures ? "FAIL_00619470\n" : "PASS_00619470\n");
    return (int)failures;
}
