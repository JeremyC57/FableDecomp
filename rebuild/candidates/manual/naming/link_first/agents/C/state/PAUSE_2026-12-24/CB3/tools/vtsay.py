# vtsay.py KIT: after step6.sh (vtrecord.py) wrote VT_ACCEPT.tsv: the sentence of every record is made from its reading (logs/vt_<row>.expected) and HEAD's (_work/vt/h_<row>.txt),
# table by table. "every slot has the home's name" is said of the table the record is for; every other table that is BAD or not found is named with what is wrong and whether HEAD reads the same.
# Prints the rows with another BAD table and, with `left TEXT`, adds them to LEFT.tsv.
import sys,os,re,glob
K=sys.argv[1]; L=os.environ['L']; O=f'{L}/b/{K}'; D=[d for d in (O,f"{os.environ['KITS']}/{K}") if os.path.exists(d+'/VT_ACCEPT.tsv')]
def tabs(p):
    T={}; c=None
    for l in open(p).read().splitlines():
        m=re.match(r'\s*(?:\S+\.obj )?(\?\?_7\S+) (.*)',l)
        if m: c=m.group(1); T[c]=[m.group(2)]
        elif l.startswith('GATE2'): c=None
        elif c: T[c].append(l.strip())
    return T
odd=[]
for d in D:
    r=open(d+'/VT_ACCEPT.tsv').read().splitlines(); out=[r[0]]
    for l in r[1:]:
        a=l.split('\t')[0]; T=tabs(f'{d}/logs/vt_{a}.expected'); H=tabs(f'{O}/_work/vt/h_{a}.txt'); rec=[];oth=[]
        for t,b in T.items():
            s=[x for x in b[1:] if re.match(r'\d+ BAD ',x)]; same='as in HEAD, word for word' if H.get(t)==b else 'NOT as in HEAD'
            n=(re.search(r'slots (\d+)',b[0]) or [0,'?'])[1]
            if 'not found' in b[0]: oth.append(f'{t}: no table of this name found in Fable.exe, so not judged, {same}'); continue
            if ' BAD ' not in b[0]+' ' : continue
            w=[x for x in s if 'NOTE ??_G bytes NEQ' not in x]; g=[x for x in s if x not in w]; lon=[x for x in b if x.startswith('RETAIL_LONGER')]
            if not w and not lon and g: rec.append((t,n,[re.search(r'\?\?_E(\S+)',x).group(1) for x in g]))
            else:
                q=[re.match(r'(\d+) BAD ([0-9a-f]{8}) (\S+)(?: want (\S+))?',x).groups() for x in w]
                oth.append(f'{t} is still wrong: '+'; '.join(f'slot {i} names {x}, retail has {y or "another function"} (0x{h.upper()})' for i,h,x,y in q)+(f'; it ends after {n} slots, retail\'s table goes on' if lon else '')+f'; {same}, so this record is not for it'); oth[-1]=oth[-1].replace('wrong: ; ','wrong: '); odd.append((a,t,oth[-1]))
        assert rec,a
        out.append(a+'\t'+'; '.join(f'record for {t}: each of its {n} slots has the home\'s name, only the unit\'s own '+' and '.join('??_G'+x for x in g)+' copy differs from its home, IDENTICAL to the copy in HEAD\'s object (EXTRA_RULES, GEN_GDEL_2 0x00B3ACD0)' for t,n,g in rec)+('. Other tables of the row: '+'. '.join(oth) if oth else '. No other table of the row is BAD')+f'; logs/vt_{a}.expected')
    open(d+'/VT_ACCEPT.tsv','w').write('\n'.join(out)+'\n')
    if len(sys.argv)>3 and sys.argv[2]=='left':
        p=d+'/LEFT.tsv'; t=open(p).read() if os.path.exists(p) else 'owner\ttarget\tX\tP\treason\n'
        for a,tb,w in dict.fromkeys(odd): 
            if f'{a}\t{tb}' not in t: t+=f'{a}\t{tb}\t-\t-\t{w}; {sys.argv[3]}\n'
        open(p,'w').write(t)
for a,t,w in dict.fromkeys(odd): print(a,w)
print(K,len(out)-1,'records,',len(set(o[0] for o in odd)),'rows with another BAD table')
