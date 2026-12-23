struct CTableEntry; struct CItemDispatcher; class CString; extern CString g_EmptyCString;
class CItemTable { public:
    virtual unsigned long GetType() = 0; virtual long GetMaxRowCount(); virtual long GetMaxColumnCount();
    virtual long Insert(unsigned long, CTableEntry*) = 0; virtual unsigned long GetColumnCount(unsigned long) = 0; virtual unsigned long GetRowCount() = 0;
    virtual CTableEntry* GetAt(unsigned long, unsigned long) = 0; virtual CTableEntry* GetByIndex(unsigned long) = 0; virtual void Remove(unsigned long, unsigned long) = 0;
    virtual void Validate(); virtual long Find(long, unsigned long*, unsigned long*); virtual ~CItemTable() { }
};
struct CItem {
    virtual void* v00() = 0; virtual void* v01() = 0; virtual const CString& GetName(); virtual void Validate() = 0; virtual unsigned long GetKeyType() = 0;
    virtual CItemTable* GetTable() = 0; virtual void Attach(CItemDispatcher*) = 0; virtual void Detach(CItemDispatcher*) = 0; virtual ~CItem() { }
};
class CSingleItemTable : public CItemTable { public:
    CSingleItemTable();
    virtual unsigned long GetType(); virtual long Insert(unsigned long, CTableEntry*); virtual unsigned long GetColumnCount(unsigned long); virtual unsigned long GetRowCount();
    virtual CTableEntry* GetAt(unsigned long, unsigned long); virtual CTableEntry* GetByIndex(unsigned long); virtual void Remove(unsigned long, unsigned long);
    virtual ~CSingleItemTable();
    CTableEntry* m_pEntry; };
#ifdef TBODY
inline CSingleItemTable::~CSingleItemTable() { }
#endif
struct CHashedItem : public CItem { CHashedItem(unsigned long);
    virtual void* v00(); virtual void* v01(); virtual void Validate(); virtual unsigned long GetKeyType(); virtual CItemTable* GetTable(); virtual void Attach(CItemDispatcher*); virtual void Detach(CItemDispatcher*);
    virtual ~CHashedItem();
    unsigned long m_hash; CSingleItemTable m_table; };
