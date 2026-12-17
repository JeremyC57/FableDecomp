import json,re,collections
r=json.load(open('/tmp/claude-0/s/998039617953/scratchpad/census/out/census/_obj_rec.json'))
ks=sorted(r); pos={k:i for i,k in enumerate(ks)}
DT=re.compile(r'^\?\?1\?\$CCountedPointer@(.+?)@@@@QAE@XZ$')
MT=re.compile(r'\?\$CCountedPointer@(.+?)@@@@')
def memT(k):
    s=r[k].get('self_leaf') or ''
    m=MT.search(s)
    return m.group(1) if m and 'Unproven' not in m.group(1) else None
c=collections.Counter(); bad=[]
for k in ks:
    m=DT.match(r[k].get('self_leaf') or '')
    if not m or 'Unproven' in m.group(1): continue
    t=m.group(1); i=pos[k]
    nx=memT(ks[i+1]); pv=memT(ks[i-1])
    res=('next_same' if nx==t else 'next_other' if nx else 'next_none')+'/'+('prev_same' if pv==t else 'prev_other' if pv else 'prev_none')
    c[res]+=1
    if nx and nx!=t: bad.append((k,t,ks[i+1],nx,r[ks[i+1]]['status']))
print(c); [print(b) for b in bad]
# placeholders: next neighbour real-T member
ph=collections.Counter(); out=open('adj20.tsv','w')
for k in ks:
    m=DT.match(r[k].get('self_leaf') or '')
    if not m or 'Unproven' not in m.group(1): continue
    i=pos[k]; nx=memT(ks[i+1]); pv=memT(ks[i-1])
    ph[(bool(nx),bool(pv))]+=1
    out.write('%s\t%s\t%s\t%s\t%s\t%s\n'%(k,nx or '',ks[i+1],r[ks[i+1]]['status'],pv or '',r[ks[i-1]]['status']))
print(ph)
