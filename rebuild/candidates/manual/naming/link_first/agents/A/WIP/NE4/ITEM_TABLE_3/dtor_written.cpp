#define FABLE_RETAIL_CSTRING_BUILDERS
#define FABLE_RETAIL_CNAMEDITEM_CTOR
#define FABLE_RETAIL_CITEM_TABLES
#define DTOR(c) virtual ~c() { }
#define FABLE_RETAIL_CITEM_TABLE_CLASSES
#include "libpk/CItem.h"
#define SIX virtual void* GetKey(); virtual const void* GetKey() const; virtual void Validate(); virtual unsigned long GetKeyType(); virtual CItemTable* GetTable(); virtual void Attach(CItemDispatcher*); virtual void Detach(CItemDispatcher*);
struct CA : public CItem { CA(long key); SIX DTOR(CA) long m_key; CSingleRowTable m_table; };
struct CB : public CItem { CB(long key); SIX DTOR(CB) long m_key; CEntryList m_table; };
struct CC : public CItem { CC(long key); SIX DTOR(CC) long m_key; CRowTable m_table; };
struct CNA : public CA { CNA(const CString& n, long key); virtual const CString& GetName(); DTOR(CNA) CString m_name; };
CA::CA(long key) : m_key(key) { }
CB::CB(long key) : m_key(key) { }
CC::CC(long key) : m_key(key) { }
CNA::CNA(const CString& n, long key) : CA(key), m_name(n) { }
