// ~CItem puts the class table of the root back and touches nothing else.
#include "../src/compiled/00/c1/CBase_CBase_00c1ed80.cpp"
#include <cstdio>
#include <new>
// Stand-ins for the functions of other rows.
static long g_rootName[1];
const CString& CItem::GetName() { return *reinterpret_cast<const CString*>(g_rootName); }
struct SNamed : CItem {                                 // an item with every slot, to have an object that is no CItem alone
    virtual const unsigned long& GetKey() const { return *reinterpret_cast<const unsigned long*>(this); } virtual const unsigned long& GetHash() const { return *reinterpret_cast<const unsigned long*>(this); } virtual const CString& GetName() { return *reinterpret_cast<const CString*>(this); }
    virtual void Validate() { } virtual unsigned long GetKeyType() { return 0; } virtual CItemTable* GetTable() { return 0; }
    virtual void Attach(CItemDispatcher*) { } virtual void Detach(CItemDispatcher*) { }
};
#define CHECK(x) if (!(x)) { std::printf("00c1ed80 FAIL: %s\n", #x); return 1; }
int main()
{
    long m[3] = { 0, 0x2222, 0x3333 }; CItem* item = new (m) SNamed; long before = m[0];
    CHECK(&item->GetName() == reinterpret_cast<const CString*>(m));
    item->CItem::~CItem();
    CHECK(m[0] != before && &item->GetName() == reinterpret_cast<const CString*>(g_rootName));
    CHECK(m[1] == 0x2222 && m[2] == 0x3333);
    std::printf("PASS_00c1ed80\n");
    return 0;
}
