import os,subprocess,re
L=os.environ['L']; b=open(L+'/v12/sp/ovs1').read()
i=b.index("    for (CCharString *p = _M_start"); j=b.index("    _M_set(newStart"); T=b.index("template<> inline void std::vector")
D="static FABLE_FORCEINLINE void DestroyUp(CCharString* first, CCharString* last) { for (; first != last; ++first) first->~CCharString(); }\n"
deal="    _M_end_of_storage.deallocate(_M_start, _M_end_of_storage._M_data - _M_start);\n"
V={'spec':(b[:T]+"template<> FABLE_FORCEINLINE void std::vector<CCharString>::_M_clear()\n{ for (CCharString *p = _M_start, *last = _M_finish; p != last; ++p) p->~CCharString(); _M_end_of_storage.deallocate(_M_start, _M_end_of_storage._M_data - _M_start); }\n"+b[T:i]+"    _M_clear();\n"+b[j:]),
'dest':(b[:T]+D+b[T:i]+"    DestroyUp(_M_start, _M_finish);\n"+deal+b[j:]),
'self':(b[:T]+D+b[T:i]+"    std::vector<CCharString>& v = *this;\n    DestroyUp(v._M_start, v._M_finish);\n"+deal.replace('_M_start','v._M_start').replace('    _M_end','    v._M_end').replace('(v._M_start, _M_end','(v._M_start, v._M_end')+b[j:]),
'specD':(b[:T]+D+"template<> FABLE_FORCEINLINE void std::vector<CCharString>::_M_clear()\n{ DestroyUp(_M_start, _M_finish); _M_end_of_storage.deallocate(_M_start, _M_end_of_storage._M_data - _M_start); }\n"+b[T:i]+"    _M_clear();\n"+b[j:])}
for k,x in V.items():
    open(L+'/v12/sp/ovs','w').write(x)
    q=subprocess.run(['python3',L+'/t/cbfs.py',L+'/v12/cbf.keep_r13','?_M_insert_overflow@?$vector@VCCharString','00433530','316',L+'/v12/cbfs.b'],capture_output=True,text=True).stdout.split('\n')
    e=[l for l in q if 'error' in l]; n=[l for l in q if ' | ' in l]
    m=lambda s: re.sub(r'0x[0-9a-f]+','',' '.join(s.split()[2:4]))
    d=next((h for h,l in enumerate(n) if l.split('|')[0].split()[1:2]!=l.split('|')[1].split()[1:2] and 'call' not in l and not re.search(r'mov esi, 0',l)),None); print('==',k,e[:2],'first diff',d,'of',len(n)); print('\n'.join(n[d:d+4]) if d is not None else 'EQUAL')
    open(L+'/v12/sp/ovs.'+k,'w').write(x)
