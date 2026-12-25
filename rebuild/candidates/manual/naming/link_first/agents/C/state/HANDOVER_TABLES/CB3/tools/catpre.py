# catpre.py KIT...: catalog Module/Function of every row whose own name changes, against the class of the new name; prints the lines that need CATALOG_EDITS.tsv
import os,sys,re
L=os.environ['L'];LT=os.environ['LT'];os.chdir(L+'/ht');sys.path[:0]=[LT+'/naming_batch'];import census_pairs as CP
ent=CP.catalog('.')
def cls(n):
    m=re.match(r'\?\?_[GE](.*?)@@',n) or re.match(r'\?\?[014](.*?)@@',n) or re.match(r'\?\w+@(.*?)@@',n)
    return m.group(1) if m else ''
for K in sys.argv[1:]:
    ed={tuple(l.split('\t')[:2]) for l in open(f'{L}/in/{K}/CATALOG_EDITS.tsv')} if os.path.exists(f'{L}/in/{K}/CATALOG_EDITS.tsv') else set()
    for l in open(f'{L}/in/{K}/HAND.tsv'):
        q=l.rstrip('\n').split('\t')
        if len(q)<4 or q[0]!=q[3]: continue
        e=ent[q[0]];c=cls(q[2]);b=c.split('@')[0]
        if b.startswith('?$'): b=b[2:]
        if b and (b not in (e.get('Module') or '')) or re.search(r'_00[0-9a-f]{6}|Unproven',(e.get('Module') or '')+(e.get('Function') or '')): print(K,q[0],e.get('Module'),'|',e.get('Function'),'|',q[2],'EDITED' if (q[0],'Module') in ed else '')
