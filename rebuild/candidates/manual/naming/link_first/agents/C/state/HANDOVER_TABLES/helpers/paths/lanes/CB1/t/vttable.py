"""vttable.py KIT: the README part on the class tables that only the kit binds (VT_ACCEPT.tsv): per table address, class, storing instruction, every slot with its address in Fable.exe and the function's name (from the
kit's object; the name's home by the landed own names, the kit's own names and `// Leaf:`-style bindings must be that address), then which row records which table. Writes $L/v12/KIT.vt.md."""
import os,sys,re,struct,subprocess,glob
sys.path.insert(0,os.environ['L']+'/t'); from neqx import *
N=sys.argv[1]; L=os.environ['L']; K=os.environ['KITS']+'/'+N; T=os.environ['W']+'/rebuild/oracles/'; H={}
for p in (K+'/SELF_SYMBOLS.tsv',T+'self_symbols.tsv'):
    for l in open(p):
        q=l.rstrip('\n').split('\t')
        if len(q)>1: H.setdefault(q[1],set()).add(q[0])
for p,i in ((K+'/TABLE_CHANGES.tsv',1),(T+'reloc_bindings.tsv',0)):
    for l in open(p):
        q=l.rstrip('\n').split('\t')
        if len(q)>i+1: H.setdefault(q[i],set()).add(q[i+1])
def und(s):
    o=subprocess.run(['llvm-undname','--no-calling-convention','--no-access-specifier','--no-member-type','--no-return-type',s],capture_output=True,text=True).stdout.split('\n')
    return o[1] if len(o)>1 and o[1] else s
def strip(s):
    s=re.sub(r'`(scalar|vector) deleting dtor\'','deleting destructor',s); out='';d=0
    for c in s:
        if c=='<': d+=1
        elif c=='>': d-=1
        elif not d: out+=c
    return re.sub(r'\(.*','',out).strip()
acc=[l.rstrip('\n').split('\t') for l in open(K+'/VT_ACCEPT.tsv')][1:]; rec={}; head={}
for a,v in acc:
    for l in open(K+'/logs/vt_%s.expected'%a).read().split('.obj ')[1:]:
        t=l.split(' ')[0]; m=re.search(r'retail ([0-9a-f]{8}) slots (\d+) (OK|BAD)',l)
        if not m:
            head.setdefault(t,[]).append(a); continue
        if m[3]=='OK': continue
        s=re.search(r'stored by the instructions? at ([0-9a-f, ]+)',l)
        (rec if 'only the kit binds it' in l else head).setdefault(t if 'only the kit binds it' in l else t,[]).append(a) if 'only the kit binds it' not in l else rec.setdefault((m[1],t,int(m[2]),s[1].strip() if s else ''),[]).append(a)
out=[]; bad=0
def slots(row,t):
    p=[x for x in glob.glob(L+'/out/%s/_work/obj/%s.new.obj'%(N,row))+glob.glob(L+'/s56_%s/lv/%s/%s/%s/%s.obj'%(N,row[:2],row[2:4],row,row)) if os.path.exists(x)][0]
    r=subprocess.run(['llvm-objdump','-r','-t',p],capture_output=True,text=True).stdout
    sec=None
    for l in r.splitlines():
        m=re.match(r'\[\s*\d+\]\(sec\s+(-?\d+)\).* (0x[0-9a-f]+) (\S+)$',l)
        if m and m[3]==t: sec=int(m[1])
    d=open(p,'rb').read(); so=20+struct.unpack_from('<H',d,16)[0]+40*(sec-1); ro,_,nr=struct.unpack_from('<IIH',d,so+24); sy,ns=struct.unpack_from('<II',d,8); st=sy+18*ns; o={}
    for i in range(nr):
        va,ix,ty=struct.unpack_from('<IIH',d,ro+10*i); e=d[sy+18*ix:sy+18*ix+8]; nm=e.rstrip(b'\0').decode() if e[:4]!=b'\0\0\0\0' else d[st+struct.unpack_from('<I',e,4)[0]:].split(b'\0')[0].decode(); o[va//4]=nm
    return o
groups={}
for k in sorted(rec): groups.setdefault(k[2],[]).append(k)
for n,ks in sorted(groups.items(),reverse=True):
    out+=['','| Table | Class | Stored at |','|---|---|---|']+['| 0x%s | `%s` | 0x%s |'%(a.upper(),re.sub(r"::`vftable'",'',und(t)).replace('const ','',1).strip(),s.upper().replace(', ',', 0x')) for a,t,_,s in ks]
    S=[slots(rec[k][0],k[1]) for k in ks]; out+=['','| Slot | '+' | '.join('0x'+k[0].upper() for k in ks)+' |','|---|'+'---|'*len(ks)]
    for i in range(n):
        c=[]
        for k,s in zip(ks,S):
            r=struct.unpack('<I',bytes(rd(int(k[0],16)+4*i,4)))[0]; nm=s.get(i); h=H.get(nm.replace('??_E','??_G') if nm else '',set())|H.get(nm or '',set())
            if nm=='__purecall': ok='__purecall' 
            ok=('%08x'%r) in h
            if not ok: bad+=1; print('SLOT NOT SETTLED',k[0],i,'%08x'%r,nm,sorted(h))
            c.append('0x%08X %s'%(r,strip(und(nm.replace('??_E','??_G'))) if nm else '-'))
        out.append('| %d | '%i+' | '.join(c)+' |')
by={}
for k,v in rec.items():
    for a in v: by.setdefault(a,[]).append('0x'+k[0].upper())
out+=['','| Row with a record | Tables in it |','|---|---|']+['| 0x%s | %s |'%(a.upper(),', '.join(sorted(by.get(a,[])))) for a,_ in acc]
for t,a in head.items(): out.append('HEAD FAULT %s: %s'%(t,a))
open(L+'/v12/%s.vt.md'%N,'w').write('\n'.join(out)+'\n'); print('vttable',N,len(rec),'tables,',bad,'slots not settled')
