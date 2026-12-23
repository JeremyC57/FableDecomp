import os
D=os.environ['L']+'/t2/'
ELOOP='for (unsigned long count = m_entries.m_count; count != 0; count = m_entries.m_count) m_entries.Remove(m_entries.m_data[count - 1]);'
RLOOP='CRowTable::~CRowTable() { for (unsigned long count = m_rows.m_count; count != 0; count = m_rows.m_count) { CTableRow* row = m_rows.m_data[count - 1]; m_rows.Remove(row); delete row; } }'
I='#define INL\n'
S={
'00c42a60':('??0CTableRow@@QAE@XZ','','CTableRow::CTableRow() { }'),
'00c42a70':('?PickNext@CTableRow@@QAEPAUCTableEntry@@XZ','','CTableEntry* CTableRow::PickNext() { if (m_entries.m_count > 1) { unsigned long index = RandomBelow_00c42a70(m_entries.m_count - 1) + 1; CBlendEntry* picked = m_entries.m_data[index]; m_entries.m_data[index] = m_entries.m_data[0]; m_entries.m_data[0] = picked; } return reinterpret_cast<CTableEntry*>(m_entries.m_data[0]); }'),
'00c42ab0':('?GetAt@CTableRow@@QAEPAUCTableEntry@@K@Z','','CTableEntry* CTableRow::GetAt(unsigned long index) { return reinterpret_cast<CTableEntry*>(m_entries.m_data[index]); }'),
'00c42ac0':('?GetCount@CTableRow@@QAEKXZ','','unsigned long CTableRow::GetCount() { return m_entries.m_count; }'),
'00c42ad0':('??1CTableRow@@QAE@XZ',I,'CTableRow::~CTableRow() { '+ELOOP+' }'),
'00c42b50':('?Add@CTableRow@@QAEXPAUCTableEntry@@@Z','','void CTableRow::Add(CTableEntry* entry) { m_entries.Add(reinterpret_cast<CBlendEntry*>(entry)); }'),
'00c42b80':('?RemoveAt@CTableRow@@QAEXK@Z','','void CTableRow::RemoveAt(unsigned long index) { m_entries.Remove(m_entries.m_data[index]); }'),
'00c34870':('?CopyFrom@CItemTable@@QAEAAV1@AAV1@@Z','','CItemTable& CItemTable::CopyFrom(CItemTable& source) { for (unsigned long row = 0; row < source.GetRowCount(); ++row) for (unsigned long column = 0; column < source.GetColumnCount(row); ++column) Insert(row, source.GetAt(row, column)); return *this; }'),
'00c349c0':('??1CSingleRowTable@@UAE@XZ','','CSingleRowTable::~CSingleRowTable() { }'),
'00c34a10':('?Insert@CSingleRowTable@@UAEJKPAUCTableEntry@@@Z','','long CSingleRowTable::Insert(unsigned long row, CTableEntry* entry) { if (row > 0) return -2; m_row.Add(entry); return 0; }'),
'00c34a40':('?GetColumnCount@CSingleRowTable@@UAEKK@Z','','unsigned long CSingleRowTable::GetColumnCount(unsigned long) { return m_row.GetCount(); }'),
'00c34a50':('?GetRowCount@CSingleRowTable@@UAEKXZ','','unsigned long CSingleRowTable::GetRowCount() { return m_row.GetCount() > 0; }'),
'00c34a70':('?GetAt@CSingleRowTable@@UAEPAUCTableEntry@@KK@Z','','CTableEntry* CSingleRowTable::GetAt(unsigned long, unsigned long column) { return m_row.GetAt(column); }'),
'00c34a80':('?GetByIndex@CSingleRowTable@@UAEPAUCTableEntry@@K@Z','','CTableEntry* CSingleRowTable::GetByIndex(unsigned long) { return m_row.PickNext(); }'),
'00c34a90':('?Remove@CSingleRowTable@@UAEXKK@Z','','void CSingleRowTable::Remove(unsigned long, unsigned long column) { m_row.RemoveAt(column); }'),
'00c34aa0':('??0CSingleRowTable@@QAE@XZ','','CSingleRowTable::CSingleRowTable() { }'),
'00c34b30':('??0CEntryList@@QAE@XZ','','CEntryList::CEntryList() { }'),
'00c34b80':('??1CEntryList@@UAE@XZ',I,'CEntryList::~CEntryList() { '+ELOOP+' }'),
'00c34c40':('?Insert@CEntryList@@UAEJKPAUCTableEntry@@@Z','','long CEntryList::Insert(unsigned long row, CTableEntry* entry) { if (row < m_entries.m_count) return -1; m_entries.Add(reinterpret_cast<CBlendEntry*>(entry)); return 0; }'),
'00c34c80':('?Remove@CEntryList@@UAEXKK@Z','','void CEntryList::Remove(unsigned long row, unsigned long) { m_entries.Remove(m_entries.m_data[row]); }'),
'00c34dd0':('??0CRowTable@@QAE@XZ','','CRowTable::CRowTable() { }'),
'00c34df0':('?GetColumnCount@CRowTable@@UAEKK@Z','','unsigned long CRowTable::GetColumnCount(unsigned long row) { return m_rows.m_data[row]->GetCount(); }'),
'00c34e20':('?GetAt@CRowTable@@UAEPAUCTableEntry@@KK@Z','','CTableEntry* CRowTable::GetAt(unsigned long row, unsigned long column) { CTableRow* entries = m_rows.m_data[row]; return entries->GetAt(column); }'),
'00c34e40':('?GetByIndex@CRowTable@@UAEPAUCTableEntry@@K@Z','','CTableEntry* CRowTable::GetByIndex(unsigned long index) { return m_rows.m_data[index]->PickNext(); }'),
'00c34e60':('??1CRowTable@@UAE@XZ',I,RLOOP),
'00c34f30':('?Insert@CRowTable@@UAEJKPAUCTableEntry@@@Z','','long CRowTable::Insert(unsigned long row, CTableEntry* entry) { unsigned long count = m_rows.m_count; if (row < count) { m_rows.m_data[row]->Add(entry); return 0; } CTableRow* added = new CTableRow; added->Add(entry); m_rows.Add(added); return 0; }'),
'00c34ff0':('?Remove@CRowTable@@UAEXKK@Z','','void CRowTable::Remove(unsigned long row, unsigned long column) { CTableRow* entries = m_rows.m_data[row]; entries->RemoveAt(column); if (entries->GetCount() == 0) { m_rows.Remove(entries); delete entries; } }'),
'00c34d00':('??1?$CPtrArray@PAVCTableRow@@@@QAE@XZ','','template CPtrArray<CTableRow*>::~CPtrArray();'),
'00c34b00':('??_GCSingleRowTable@@UAEPAXI@Z','','CSingleRowTable::CSingleRowTable() { }'),
'00c34cb0':('??_GCEntryList@@UAEPAXI@Z','','CEntryList::CEntryList() { }'),
'00c350d0':('??_GCRowTable@@UAEPAXI@Z','','CRowTable::CRowTable() { }'),
'00c34cd0':('??_GCTableRow@@QAEPAXI@Z',I,RLOOP),
}
for a,(l,p,b) in S.items(): open(D+'t_%s.cpp'%a,'w').write('// Leaf: %s\n// Flags: /EHsc\n%s#include "T.h"\n%s\n'%(l,p,b))
