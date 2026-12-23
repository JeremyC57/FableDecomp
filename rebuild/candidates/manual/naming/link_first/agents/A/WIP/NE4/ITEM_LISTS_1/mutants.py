"""mutants.py : every wrong body must FAIL the row's test (trial tree root; FABLE_ROOT). The row's source is put into the test text with one change; no tree file is written"""
import os,re
src=open(os.environ['KEEP']+'/CONTAINERS_1/mutants.py').read(); i=src.index("m('00c18a40'"); j=src.index('bad=0; rows='); head,tail=src[:i],src[j:]
tail=tail.replace("'00c32bf0' if a=='00c32f10' else a","UNIT.get(a,a)")
UNIT={'00c09b70':'00c0a610','00c09dc0':'00c0a610','00c098c0':'00c0a610','00c0a4f0':'00c0a610','00c09f30':'00c0a5c0','00c0a450':'00c0a5c0','00c09b60':'00c0a5c0','00c0a4b0':'00c0a5c0'}
exec(head)
for a in('00c09d20','00c0a010'): m(a,('x == y','x != y'),('x == y','x <= y'),('(b)->*Getter)','(a)->*Getter)'))
for a in('00c09d50','00c0a040'): m(a,('x < y','x > y'),('x < y','x <= y'),('x < y','(long)x < (long)y'))
for a in('00c09d70','00c0a060'): m(a,(' == (',' != ('),(' == (',' >= ('))
for a in('00c09d90','00c0a080'): m(a,(' < (',' <= ('),(' < (',' > ('),('return *static_cast<const V*>(key) < (static_cast<const T*>(item)->*Getter)()','return (long)*static_cast<const V*>(key) < (long)(static_cast<const T*>(item)->*Getter)()'))
for a in('00c09c90','00c09f80'): m(a,('source->GetCount() + m_pImpl->GetCount()','source->GetCount()'),('        source->Remove(item);\n        Add(item);','        source->Remove(item);'),('        Add(item);','        source->Reserve(0); Add(item);'),('item; item = source->GetFirst()','item; item = 0'))
for a in('00c09d00','00c09ff0'): m(a,('FindByKey(this, &key)','FindByKey(m_pImpl, &key)'),('FindByKey(this, &key)','FindByKey(this, (const void*)key)'))
m('00c0a6d0',('m_items(1)','m_items(0)'),('m_names(1)','m_names(2)'),('{\n}','{\n    m_names.CItemList::~CItemList();\n}'))
m('00c10320',('        item->Detach(this);\n        delete item;\n    }\n    for','        item->Detach(this);\n    }\n    for'),('        delete item;\n    }\n}','    }\n}'),('item = m_names.GetFirst(); item; item = m_names.GetFirst()','item = m_items.GetFirst(); item; item = m_items.GetFirst()'),('item->Detach(this);\n        delete item;','m_names.Remove(item);\n        delete item;'))
m('00c10400',('m_names.ForEach','m_items.ForEach'),('        list.Remove(item);\n','        list.Remove(item); m_names.Remove(item);\n'),('        action.Run();\n',''),('CItemList list(1)','CItemList list(0)'),('action(this, item)','action(0, item)'))
m('00c104f0',('CItemList list(1)','CItemList list(0)'),('CItemKeyList list(1)','CItemKeyList list(0)'),('A visitor(&list, bank)','A visitor(&list, 0)'),('B visitor(&list, bank)','B visitor(&list, 0)'),('            item->Detach(this);\n            delete item;','            delete item;'),('            delete item;\n',''),('m_names.ForEach','m_items.ForEach'),
  ('CCollectFreeMatchesB visitor(&list, bank);\n        m_names','CCollectFreeMatchesB visitor(&list, bank);\n        m_items'))
m('00c1ee00',('m_pDispatcher(dispatcher)','m_pDispatcher(0)'),('m_pItem(item)','m_pItem(0)'),('m_pItem(item)','m_pItem((CItem*)dispatcher)'))
m('00c1ec70',('    while (','    if ('),('Remove(row, column)','Remove(column, row)'),('        ++count;\n',''),('Find((long)bank','Find((long)this'),('        GetTable()->Remove(row, column);\n','        if (count < 5) GetTable()->Remove(row, 0);\n'))
m('00c1ecf0',('row < GetTable','row + 1 < GetTable'),('GetColumnCount(row)','GetColumnCount(0)'),('GetAt(row, column)','GetAt(column, row)'),('                return 1','                return 0'),('    return 0;\n}','    return 1;\n}'))
for a in('00c10150','00c10190'): m(a,('GetRowCount() == 0','GetRowCount() != 0'),('if (item->ReleaseBank(m_pBank))','item->ReleaseBank(m_pBank);'),('ReleaseBank(m_pBank)','ReleaseBank(0)'),('            m_pList->Add(item);','            ;'))
m('00c10720',('m_pList->Add(item)','m_pList->GetFirst()'),('m_pList->Add(item)','m_pList->Add(item); m_pList->Add(item)'))
F={}
for l in open(glob.glob('rebuild/include/libpk/CItem.h')[0]): pass
for a in '00c1f690 00c1f6a0 00c1f770 00c1f780 00c1f830 00c1f840 00c1f8f0 00c1f900 00c1f9b0 00c1f9c0 00c1fa70 00c1fa80 00c1fb50 00c1fb60 00c1fc30 00c1fc40'.split():
    r=re.search(r'    return ([^;]+);',open(glob.glob('rebuild/src/compiled/*/*/*_%s.cpp'%a)[0]).read())[1]; m(a,('return '+r,'static unsigned long copy; copy = %s; return copy'%r),('return '+r,'return *(&%s + 1)'%r))
exec(tail)
