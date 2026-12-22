import dos,vt,csv,re,sys
P=__import__('pickle').load(open('pdb.pkl','rb')); SELF={v[1]:k for k,v in dos.T.items() if v[1]}
for r in csv.DictReader(open('ROWS.tsv'),delimiter='\t'):
    k=r['address']; a=int(k,16)
    if not('CEntityScriptBase' in (r['extra'] or '')+(r['lead'] or '')): continue
    xs=dos.absx(a); o=[]
    for x in xs:
        if x<0x122d000: o.append('code%x'%x); continue
        s=vt.slots(x); n=dos.T.get('%08x'%s[4],('','')) if len(s)>4 else ('','')
        m=re.match(r'\?SuspendableProcess@\?\$CActiveEntityScript@(.*)@@UAEXXZ$',n[1]); T=m.group(1) if m else None
        g='??_G?$CActiveEntityScript@%s@@UAEPAXI@Z'%T if T else ''
        st=['%x:%x'%(y,dos.owner(y)) for y in dos.absx(x)]
        o.append('vt %x slot4 %x %s %s | G=%s inpdb=%s taken=%s | stores %s'%(x,s[4] if len(s)>4 else 0,n[0],n[1],g,g in P,SELF.get(g),st))
    print(k,r['current_self'] or dos.T[k][1][:50],o, dos.rawx(a))
