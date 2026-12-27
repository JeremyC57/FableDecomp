"""vtaccept.py KIT STEP56LOG: (after vtk.sh; TREE's vt files in $L/vtk) VT_ACCEPT.tsv for the STOP6 rows. A table whose address 'only the kit binds' takes a record; every other wrong table of the row must be HEAD's
own, word for word (s56_KIT/vthead_ROW.txt). Prints the rows that need something else (VT_GONE.tsv or a cure)."""
import os,sys,re
L=os.environ['L']; k,log=sys.argv[1:3]; K=os.environ['KITS']+'/'+k
def tables(p):
    T={}; cur=None
    for l in open(p,errors='replace').read().splitlines():
        if l.startswith('GATE2') or l.startswith('VTG_'): continue
        if not l.startswith('  '): l=re.sub(r'^\S+\.obj ','',l); cur=l.split(' ')[0]; T[cur]=[l]
        elif not re.match(r'\s*\d+ OK ',l): T[cur].append(l)
    return T
out=[]; SLOT4=set(open(L+'/claims_libpk/C_LISTDEL_1.rows').read().split())   # C_LISTDEL_1 (main, 26 Dec): VT_ACCEPT for slot 4 only
for a in sorted(set(re.findall(r'(?m)^(?:STOP6 )?([0-9a-f]{8})(?=$|\s*$| REFUSED| recorded)',open(log).read()))):
    T=tables(L+'/vtk/vt_%s.expected'%a) if os.path.exists(L+'/vtk/vt_%s.expected'%a) else {}; H=tables(L+'/v12/vth_%s/h_%s.txt'%(k,a) if os.path.exists(L+'/v12/vth_%s/h_%s.txt'%(k,a)) else L+'/s56_%s/vthead_%s.txt'%(k,a)); rec=[]; same=[]; bad=[]; stand=[]
    for t,q in T.items():
        if re.search(r' OK notes \d+$',q[0]): continue
        w=[l for l in q[1:] if 'BAD' in l or 'not found' in l]; m=re.search(r'retail ([0-9a-f]{8}) slots (\d+) BAD',q[0])
        sl=[l for l in w if re.match(r'\s*4 BAD ([0-9a-f]{8}) ',l) and t.startswith('??_7?$PKCTRList@') and re.match(r'\s*4 BAD ([0-9a-f]{8}) ',l)[1] in SLOT4]   # a landed stand-in name in slot 4 that a named later kit replaces
        if sl: stand.append((t,m[1],re.match(r'\s*4 BAD ([0-9a-f]{8}) ',sl[0])[1]))
        w=[l for l in w if l not in sl]
        if m and w and all('only the kit binds it' in l for l in w): rec.append((t,m[1],m[2]))
        elif H.get(t)==q: same.append((t,m and m[1]))
        else: bad.append((t,q[:2]))
    if bad or not rec: print(a,'NOT RECORDED',bad[:2],'records',len(rec)); continue
    s='; '.join('%s 0x%s, %s slots'%(t,x.upper(),n) for t,x,n in rec)+': no landed row binds the address, no type descriptor (libpk has no RTTI); every slot read and equal (logs/vtnortti_%s.txt)'%a
    if stand: s=s.replace('every slot read and equal','every slot read; equal but for slot 4 of '+', '.join('%s 0x%s'%(x,y.upper()) for x,y,z in stand)+', whose function (%s) is right and is landed under a stand-in name that C_LISTDEL_1 replaces'%', '.join('0x'+z.upper() for x,y,z in stand))
    if same: s+='. Unchanged from HEAD and wrong there too: '+', '.join('%s 0x%s'%(t,(x or '').upper()) for t,x in same)+' (a stand-in class of one slot; '+os.environ.get('CURE','open work')+')'
    out.append(a+'\t'+s)
open(K+'/VT_ACCEPT.tsv','w').write('address\tverdict\n'+''.join(l+'\n' for l in out)); print(len(out),'records')
