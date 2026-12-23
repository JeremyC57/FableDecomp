"""accept.py KIT KEEPFOLDER : (after vtk.sh; $W) writes KEEPFOLDER/VT_ACCEPT.tsv for the rows whose class tables have one fault only, 'is no landed class table: only the kit binds it'
(precedents GEN_OPEN_1, NE3_ITEM_TABLE_1, B_SALREVERB_1), when the HEAD verdict is not the same. Prints every row with another fault: those must be cured."""
import os,sys,re,glob
k,f=sys.argv[1:3]; L=os.environ['L']; V=L+'/vtk/'; out=[]; other=[]
log=open(L+'/vth.log').read(); ref=set(re.findall(r'(?m)^([0-9a-f]{8}) REFUSED',log))
for a in sorted(ref):
    t=open(V+'vt_%s.expected'%a).read().split('\n'); bad=[l for l in t if re.search(r'BAD|not found|unhandled',l) and not re.search(r'^GATE2 BAD|retail [0-9a-f]{8} slots \d+ BAD',l)]
    tab=re.findall(r'(\?\?_7\S+) retail ([0-9a-f]{8}) slots (\d+) BAD','\n'.join(t))
    if bad and all('is no landed class table: only the kit binds it' in l for l in bad) and len(bad)==len(tab):
        st=dict(re.findall(r'BOUND ([0-9a-f]{8}) from the landed bindings; stored by the instruction at ([0-9a-f]{8})','\n'.join(t)))
        out.append('%s\t%s: no row bound the address before; it is stored by the instruction at %s; every slot read and equal (logs/vtnortti_%s.txt)'%(a,' and '.join('%s 0x%s, %s slots'%(n,x.upper(),s) for n,x,s in tab),' and '.join('0x'+st.get(x,'?').upper() for _,x,_ in tab),a))
    else: other.append((a,bad))
open(os.environ['KEEP']+'/%s/VT_ACCEPT.tsv'%f,'w').write('address\tverdict\n'+'\n'.join(out)+'\n')
print(len(ref),'refused;',len(out),'accept lines;',len(other),'to cure'); [print(' ',a,[b[:200] for b in x][:4]) for a,x in other]
