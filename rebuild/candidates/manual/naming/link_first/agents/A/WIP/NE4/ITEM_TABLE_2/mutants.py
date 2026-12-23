"""mutants.py : every wrong body must FAIL the row's test. The row's source (and libpk/CItem.h or libpk/CPtrArray.h, for bodies that stand there) is put into the test text with one change; nothing in the tree is touched"""
import os,re,sys,glob
from pathlib import Path
W=os.environ['W']; os.chdir(W); sys.path[:0]=[W+'/tools/decomp_pipeline']; a_=sys.argv; sys.argv=['x']; import verify_and_land as V; sys.argv=a_
D=Path(os.environ['L']+'/t3/mut'); D.mkdir(exist_ok=True); e=V.env(); ps=open('rebuild/build_candidates.ps1',encoding='utf-8-sig').read()
H=open('rebuild/include/libpk/CItem.h').read(); A=open('rebuild/include/libpk/CPtrArray.h').read(); bad=0; R=[]
def m(a,x,y,w='row'): R.append((a,w,x,y))
m('00c34870','row = 0','row = 1'); m('00c34870','column = 0','column = 1'); m('00c34870','Insert(row,','Insert(column,'); m('00c34870','source.GetAt(row, column)','source.GetAt(column, row)'); m('00c34870','return *this','return source'); m('00c34870','row < source.GetRowCount()','row < GetRowCount()')
m('00c348f0','row = 0','row = 1'); m('00c348f0','column = 0','column = 1'); m('00c348f0','GetColumnCount(row); ++column) {\n','GetColumnCount(row); ++column) { GetAt(row, column);\n')
m('00c34930','*pRow = 0','*pRow = 1'); m('00c34930','*pColumn = 0','*pColumn = 1'); m('00c34930','== key','!= key'); m('00c34930','return 1','return 0'); m('00c34930','return 0','return 1'); m('00c34930','m_key == key','m_key >= key')
m('00c349c0','{\n}','{\n    m_row.m_entries.m_count = 0;\n}'); m('00c349c0','{\n}','{\n    m_row.~CTableRow();\n}'); m('01214330','{\n}','{\n    m_row.~CTableRow();\n}')
for a in ('00c34aa0','01214342'): m(a,'{\n}','{\n    m_row.m_entries.m_count = 1;\n}'); m(a,'{\n}','{\n    m_row.m_entries.m_capacity = 1;\n}')
m('00c34a10','row > 0','row > 1'); m('00c34a10','row > 0','static_cast<long>(row) > 0'); m('00c34a10','-2','-1'); m('00c34a10','    m_row.Add(entry);\n',''); m('00c34a10','return 0','return 1')
m('00c34a40','return m_row.GetCount()','return 1'); m('00c34a40','return m_row.GetCount()','return m_row.m_entries.m_count'); m('00c34a50','> 0','> 1'); m('00c34a50','m_row.GetCount() > 0','static_cast<long>(m_row.GetCount()) > 0'); m('00c34a50',' > 0','')
m('00c34a70','GetAt(unsigned long, unsigned long column)','GetAt(unsigned long column, unsigned long)'); m('00c34a80','return m_row.PickNext()','m_row.PickNext(); return 0'); m('00c34a80','m_row.PickNext()','reinterpret_cast<CTableRow*>(this)->PickNext()'); m('00c34a90','Remove(unsigned long, unsigned long column)','Remove(unsigned long column, unsigned long)')
for a,v in (('00c34af0','0x20100'),('00c34ca0','0x10200'),('00c35040','0x20200')): m(a,v,'0x10100'); m(a,v,v+' + 1')
for a,c in (('00c34b00','CSingleRowTable'),('00c34cb0','CEntryList'),('00c350d0','CRowTable')): m(a,'    virtual long GetMaxRowCount()','    long GetMaxRowCount()','hdr'); m(a,'    virtual long GetMaxRowCount()','    virtual void Extra() { }\n    virtual long GetMaxRowCount()','hdr')
m('00c34b20','return 1','return 0'); m('00c34b20','return 1','return m_entries.m_count')
for a,f in (('00c34b30','m_entries'),('00c34dd0','m_rows')):
    for x in ('m_data = 0','m_capacity = 1','m_count = 1'): m(a,'{\n}','{\n    %s.%s;\n}'%(f,x.replace('m_data = 0','m_data = reinterpret_cast<%s>(this)'%('CBlendEntry**' if f=='m_entries' else 'CTableRow**'))))
m('00c34b50','m_count','m_capacity'); m('00c34e10','m_count','m_capacity'); m('00c42ac0','m_count','m_capacity')
m('00c34b60','GetAt(unsigned long row, unsigned long)','GetAt(unsigned long, unsigned long row)'); m('00c34b60','m_data[row]','m_data[0]'); m('00c34b70','m_data[index]','m_data[0]'); m('00c42ab0','m_data[index]','m_data[0]')
for a in ('00c34b80','01214360'): m(a,'count = m_entries.m_count; count != 0','count = m_entries.m_count; count > 1'); m(a,'    for','    delete[] m_entries.m_data;\n    for')
m('00c34b80','if (m_data) { delete[] m_data; m_data = 0; }','if (m_data) { delete[] m_data; }','arr'); m('00c34b80','if (m_data) { delete[] m_data; m_data = 0; }','{ delete[] m_data; m_data = 0; }','arr'); m('00c42ad0','if (m_data) { delete[] m_data; m_data = 0; }','{ delete[] m_data; m_data = 0; }','arr'); m('00c42ad0','count != 0;','count > 1;')
m('00c34c40','row < m_entries.m_count','row <= m_entries.m_count'); m('00c34c40','row < m_entries.m_count','row != m_entries.m_count'); m('00c34c40','-1','-2'); m('00c34c40','    m_entries.Add(reinterpret_cast<CBlendEntry*>(entry));\n',''); m('00c34c40','return 0','return 1')
m('00c34c80','m_data[row]','m_data[0]'); m('00c34c80','Remove(unsigned long row, unsigned long)','Remove(unsigned long, unsigned long row)'); m('00c42b80','m_data[index]','m_data[0]'); m('00c42b50','    m_entries.Add(reinterpret_cast<CBlendEntry*>(entry));\n','')
m('00c34cd0','delete row','row->~CTableRow()'); m('00c34cd0','delete row','::operator delete(row)')
m('00c34d00','if (m_data) { delete[] m_data; m_data = 0; }','if (m_data) { delete[] m_data; }','arr'); m('00c34d00','if (m_data) { delete[] m_data; m_data = 0; }','{ delete[] m_data; m_data = 0; }','arr')
m('00c34d40','new T[m_capacity + extra]','new T[m_count + extra]'); m('00c34d40','m_capacity * sizeof(T)','m_count * sizeof(T)'); m('00c34d40','        delete[] m_data;\n',''); m('00c34d40','    m_data = data;\n',''); m('00c34d40','m_capacity += extra','m_capacity = extra'); m('00c34d40','if (m_capacity)','if (true)'); m('00c34d40','m_capacity += extra;','m_capacity += extra; ++m_count;')
for a in ('00c34df0','00c34e20'): m(a,'m_data[row]','m_data[0]')
m('00c34e40','m_data[index]','m_data[0]'); m('00c34e20','GetAt(column)','GetAt(row)'); m('00c34df0','m_rows.m_data[row]->GetCount()','m_rows.m_data[row]->GetCount() + 1')
for a in ('00c34e60','01214380','01214388'):
    m(a,'        delete row;\n',''); m(a,'count != 0','count > 1'); m(a,'m_data[count - 1]','m_data[0]'); m(a,'        m_rows.Remove(row);\n        delete row;','        delete row;\n        m_rows.m_count = 0;')
for a in ('00c34f30','0121439d'):
    m(a,'row < count','row <= count'); m(a,'row < count','row != count'); m(a,'    added->Add(entry);\n',''); m(a,'    m_rows.Add(added);\n',''); m(a,'        m_rows.m_data[row]->Add(entry);\n',''); m(a,'m_data[row]','m_data[0]'); m(a,'    added->Add(entry);\n    m_rows.Add(added);\n','    m_rows.Add(added);\n    added->Add(entry);\n')
m('00c34ff0','RemoveAt(column)','RemoveAt(row)'); m('00c34ff0','GetCount() == 0','GetCount() <= 1'); m('00c34ff0','        m_rows.Remove(entries);\n',''); m('00c34ff0','        delete entries;\n',''); m('00c34ff0','m_data[row]','m_data[0]')
for a in ('00c35050','00c42b50','00c34c40'): m(a,'m_capacity - m_count == 0','m_capacity - m_count == 1','arr'); m(a,'Grow(1)','Grow(2)','arr'); m(a,'m_count++','m_count','arr')
F='long i=m_count-1; i>=0 && found<0; --i'
m('00c35080',F,'long i=0; i<static_cast<long>(m_count) && found<0; ++i','arr'); m('00c35080','        --m_count;\n','        if (found >= 0) --m_count;\n'.replace('found >= 0','m_count > 1'),'arr'); m('00c35080','m_data[i] = m_data[i+1]','m_data[i] = m_data[m_count-1]','arr'); m('00c35080','i<m_count-1','i<m_count-2','arr')
m('00c42a60','{\n}','{\n    m_entries.m_count = 1;\n}'); m('00c42a60','m_capacity(0), ','','arr'); m('00c42a60','m_data(0), ','','arr')
m('00c42a70','m_count > 1','m_count > 0'); m('00c42a70','m_count - 1)','m_count)'); m('00c42a70',' + 1;',';'); m('00c42a70','        m_entries.m_data[0] = picked;\n',''); m('00c42a70','        m_entries.m_data[index] = m_entries.m_data[0];\n','')
dry='-n' in sys.argv; only=[x for x in sys.argv[1:] if x!='-n']; seen={r[0] for r in R}
for i,(a,w,x,y) in enumerate(R):
    if only and a not in only: continue
    src=open(glob.glob('rebuild/src/compiled/*/*/*_%s.cpp'%a)[0]).read()
    if a[:2]=='01': src=open('rebuild/src/compiled/'+re.search(r'#include "\.\./src/compiled/([^"]*)"',src)[1]).read()
    src=re.sub(r'(?m)^//.*\n','',src)   # comment lines may quote the code
    b=ps[ps.index("Address = '%s'"%a):]; b=b[:b.index('    }')]; g=lambda k:re.search(r"\b%s = '([^']*)'"%k,b)[1]; h,r=H,A
    if w=='row': assert src.count(x)==1,(a,x,src.count(x)); src=src.replace(x,y)
    elif w=='hdr':
        n=h.count(x); assert n>=1,(a,x,n); h=h.replace(x,y,1)
    else: assert r.count(x)==1,(a,x,r.count(x)); r=r.replace(x,y)
    h=h.replace('#include "libpk/CPtrArray.h"\n','\n'+r+'\n'); s2=src.replace('#include "libpk/CItem.h"\n','\n'+h+'\n').replace('#include "libpk/CPtrArray.h"\n','\n'+r+'\n'); t=open('rebuild/tests/'+g('TestSource')).read(); n=re.sub(r'#include "\.\./src/[^"]*"\n',lambda _:s2+'\n',t,count=1); assert n!=t
    if dry: continue
    q=V.behaviour_of(n,a,g('PassPattern'),D,e); ok=q=='FAIL'; bad+=not ok; print('ok ' if ok else 'BAD',a,w,repr(x.strip()[:46]),'->',repr(y.strip()[:60]),q,flush=True)
print(len(R),'mutants',bad,'not caught; rows without a mutant:',sorted({l.split('\t')[0] for l in open(os.environ['L']+'/t3/plan.txt')}-seen))
