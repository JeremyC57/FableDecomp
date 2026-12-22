// Behaviour test for 0x00C2DF20 (PKCTRKeyedList<CSegment, CString, &CSegment::GetName>::FindByKey): the list hands the call to its container implementation (+4), slot 8, with itself and the key, and returns what it finds
#include <cstdio>
struct Container {              // recording stand-in for the container interface: which slot ran, with what
    int slot; void* first; const void* second; void* result;
    Container() : slot(-1), first(0), second(0), result(0) { }
    virtual void MorphToArray(void* list) { slot = 2; first = list; }
    virtual void MorphToTree(void* list) { slot = 3; first = list; }
    virtual void Add(void* list, void* item) { slot = 5; first = list; second = item; }
    virtual void Remove(void* list, void* item) { slot = 6; first = list; second = item; }
    virtual void* FindByKey(void* list, const void* key) { slot = 8; first = list; second = key; return result; }
};
struct Item { int value; };
struct Key { int value; };
struct List {
    Container* m_pImpl;
    explicit List(Container* impl) : m_pImpl(impl) { }
    virtual void MorphToArray() { m_pImpl->MorphToArray(this); }
    virtual void MorphToTree() { m_pImpl->MorphToTree(this); }
    virtual void Remove(Item* item) { m_pImpl->Remove(this, item); }
    virtual void Add(Item* item) { m_pImpl->Add(this, item); }
    virtual Item* FindByKey(const Key& key) { return static_cast<Item*>(m_pImpl->FindByKey(this, &key)); }
};
int main()
{
    Container container, other; List list(&container); Item item, next; Key key; item.value = next.value = key.value = 0;
    bool ok = true;
    ok = ok && list.FindByKey(key) == 0 && container.slot == 8 && container.first == &list && container.second == &key;
    container.result = &item; ok = ok && list.FindByKey(key) == &item;
    ok = ok && other.slot == -1;
    if (!ok) { std::printf("00c2df20_TEST FAIL\n"); return 1; }
    std::printf("PASS_00c2df20\n");
    return 0;
}
