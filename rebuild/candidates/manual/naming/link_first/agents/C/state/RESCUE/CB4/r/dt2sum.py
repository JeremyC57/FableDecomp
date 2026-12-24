"""dt2sum.py FILE: per row of a trial output: SAME/FAIL, tables (OK / slots short / BAD), number of unnamed slots besides 0, NEQ copies"""
import re,sys,collections
rows=collections.OrderedDict(); cur=None
for l in open(sys.argv[1]):
    m=re.match(r'([0-9a-f]{8}) (SAME|FAIL)(.*)',l)
    if m:
        r=m.group(1)
        if m.group(2)=='SAME': cur=r; rows[r]=dict(st='SAME',nm=m.group(3).strip(),t=[],s=[],neq=[])
        else: rows.setdefault(r,dict(st='FAIL',nm='',t=[],s=[],neq=[]))['nm']+=m.group(3)[:90]; cur=r
        continue
    if cur is None: continue
    if 'TABLE' in l: rows[cur]['t'].append(l.split()[1]+' '+' '.join(l.split()[2:]))
    elif ' slot ' in l: rows[cur]['s'].append(l.split()[0]+l.split('slot ')[1].split()[0]+':'+l.split('slot ')[1].split()[1])
    elif 'NEQ' in l: rows[cur]['neq'].append(l.strip()[:120])
c=collections.Counter()
for r,d in rows.items():
    k=d['st'] if d['st']=='FAIL' else 'SAME'+('+NEQ' if d['neq'] else '')+('+SHORT' if any(re.search(r' (\d+)/(\d+) ',x+' ') and len(set(re.search(r' (\d+)/(\d+) ',x+' ').groups()))>1 for x in d['t']) else '')+('+slots' if [x for x in d['s'] if not x.startswith('NOHOME0:')] else '')
    c[k]+=1; d['k']=k
    if len(sys.argv)>2 and re.search(sys.argv[2],k): print(r,k,d['nm'][:120],'|',' ; '.join(d['t']+d['s'])[:200],'|',d['neq'][:2])
print(c)
