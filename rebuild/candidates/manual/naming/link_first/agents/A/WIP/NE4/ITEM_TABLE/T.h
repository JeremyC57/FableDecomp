void __cdecl operator delete[](void* block);
class CString; struct CTableEntry; struct CBlendEntry; struct CItemDispatcher;
template <class T> struct CPtrArray {
    T* m_data; unsigned long m_capacity; unsigned long m_count;
    CPtrArray() : m_data(0), m_capacity(0), m_count(0) { }
    ~CPtrArray() { if (m_data) { delete[] m_data; m_data = 0; } }
    void Grow(unsigned long);
    void Add(T entry) { if (m_capacity - m_count == 0) Grow(1); m_data[m_count++] = entry; }
    long Find(T entry) { long found = -1; for (long i = m_count - 1; i >= 0 && found < 0; --i) if (m_data[i] == entry) found = i; return found; }
#ifdef INL
    void Remove(T value) { for (unsigned long i = Find(value); i < m_count - 1; ++i) m_data[i] = m_data[i + 1]; --m_count; }
#else
    void Remove(T);
#endif
};
class CItemTable { public:
    virtual unsigned long GetType() = 0; virtual long GetMaxRowCount(); virtual long GetMaxColumnCount(); virtual long Insert(unsigned long row, CTableEntry* entry) = 0;
    virtual unsigned long GetColumnCount(unsigned long row) = 0; virtual unsigned long GetRowCount() = 0; virtual CTableEntry* GetAt(unsigned long row, unsigned long column) = 0;
    virtual CTableEntry* GetByIndex(unsigned long index) = 0; virtual void Remove(unsigned long row, unsigned long column) = 0; virtual void Validate();
    virtual long Find(long key, unsigned long* pRow, unsigned long* pColumn); virtual ~CItemTable() { } CItemTable& CopyFrom(CItemTable& source); };
class CTableRow { public: CTableRow(); CTableEntry* PickNext(); CTableEntry* GetAt(unsigned long index); unsigned long GetCount(); ~CTableRow(); void Add(CTableEntry* entry); void RemoveAt(unsigned long index); 
    CPtrArray<CBlendEntry*> m_entries; };
#define SLOTS virtual unsigned long GetType(); virtual long Insert(unsigned long row, CTableEntry* entry); virtual unsigned long GetColumnCount(unsigned long row); virtual unsigned long GetRowCount(); \
    virtual CTableEntry* GetAt(unsigned long row, unsigned long column); virtual CTableEntry* GetByIndex(unsigned long index); virtual void Remove(unsigned long row, unsigned long column);
class CSingleRowTable : public CItemTable { public: CSingleRowTable(); SLOTS virtual ~CSingleRowTable(); CTableRow m_row; };
class CEntryList : public CItemTable { public: CEntryList(); SLOTS virtual ~CEntryList(); CPtrArray<CBlendEntry*> m_entries; };
class CRowTable : public CItemTable { public: CRowTable(); SLOTS virtual ~CRowTable(); CPtrArray<CTableRow*> m_rows; };
unsigned long __fastcall RandomBelow_00c42a70(unsigned long n);
