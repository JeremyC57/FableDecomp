"""standin.py : landed rows whose own source gives a container class (vector, list, map, set, _Rb_tree, CArray, deque, _Vector_base, _List_base, CCountedPointer, ..) a body instead of taking it
from a header; -> w/J/STANDIN.tsv (home, row, used, emulator state, hand class, name) for every copy of such a class that differs from its home"""
import sys,os,re,csv,json,collections; sys.path.insert(0,os.environ['KEEP']); from lib7 import *
K=r'(?:vector|list|map|set|multimap|multiset|deque|_Rb_tree|_Vector_base|_List_base|_List_alloc_proxy|allocator|CArray|CList|CMap|CVectorMap|basic_string|CCountedPointer|CIntelligentPointer|CBasicString)'
D=re.compile(r'\b(?:class|struct)\s+('+K+r')\b(?:\s*<[^;{]*>)?\s*(?::[^;{]*)?\{'); O=re.compile(r'\b('+K+r')\s*<[^;{}()]*>\s*::\s*~?\w+[^;{}]*\{'); S1=re.compile(r'template\s*<>\s*[^;{}]*?\b('+K+r')\s*<[^;{}]*\{')
rows={}; 
for a,e in C().items():
    p=W+'rebuild/src/compiled/'+e['Source']
    if not os.path.exists(p): continue
    t=open(p,encoding='latin1').read(); t=re.sub(r'//[^\n]*|/\*.*?\*/','',t,flags=re.S); k=set(D.findall(t))|set(O.findall(t))|set(S1.findall(t))
    if k: rows[a.lower()]=k
q=lambda f:list(csv.DictReader(open(f,encoding='latin1'),delimiter='\t',quoting=csv.QUOTE_NONE))
print('rows with a container class of their own:',len(rows),collections.Counter(x for v in rows.values() for x in v).most_common(14))
R=[l.rstrip('\n').split('\t') for l in open('w/J/SCAN_ALL.tsv',encoding='latin1')]; h=R[0]; print(h)
json.dump({a:sorted(v) for a,v in rows.items()},open('w/J/standin_rows.json','w'))
c=collections.Counter()
with open('w/J/STANDIN.tsv','w',encoding='latin1') as F:
    for r in R[1:]:
        if r[1] in rows and r[6]=='differs': c[r[7]]+=1; F.write('\t'.join(r)+'\n')
print(c)
