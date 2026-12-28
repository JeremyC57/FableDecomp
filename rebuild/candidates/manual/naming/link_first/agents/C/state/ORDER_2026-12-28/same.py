import csv,os,re,collections,sys
W='/tmp/claude-0/s/912842151751/scratchpad/wt_coord/'; O='/tmp/claude-0/s/912842151751/scratchpad/tmp1/ord/'
def code(t):
    t=re.sub(r'/\*.*?\*/','',t,flags=re.S); return '\n'.join(x for x in (re.sub(r'//.*','',l).rstrip() for l in t.splitlines()) if x)
same=collections.defaultdict(list); com=collections.defaultdict(list); tot=collections.Counter()
for l in open(O+'KIT_FILES.tsv').read().splitlines()[1:]:
    p=l.split('\t'); k,f=p[0],p[1]
    if 'src/compiled' not in f: continue
    tot[k]+=1; r=next((O+d+f for d in ('ready_fixed/%s/'%k,'ready/') if os.path.exists(O+d+f)),None)
    if not r or not os.path.exists(W+f): continue
    a=open(r,encoding='utf-8',errors='replace').read(); b=open(W+f,encoding='utf-8',errors='replace').read(); ad=re.search(r'([0-9a-f]{8})\.cpp',f).group(1)
    if a==b: same[k].append(ad)
    elif code(a)==code(b):
        la=[x for x in a.splitlines() if x not in b.splitlines()]
        com[k].append((ad,la[:2]))
print('identical',sum(map(len,same.values())),'comment only',sum(map(len,com.values())),'rows',sum(tot.values()))
for k in tot:
    if same[k] or com[k]: print(k,tot[k],'same',len(same[k]),'comment',len(com[k]),' '.join(same[k][:4]))
import json; json.dump([same,com],open(O+'read/same.json','w'))
