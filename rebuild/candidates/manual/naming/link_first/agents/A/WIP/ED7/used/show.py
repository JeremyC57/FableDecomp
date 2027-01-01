"""show.py HOME ROW [diff] : Fable.exe's function at HOME beside the copy in today's object of ROW, operands by name; diff = only lines that differ (registers kept)"""
import sys,os,csv,re,difflib; sys.path.insert(0,os.environ['KEEP']+'/used'); sys.argv,A=sys.argv[:1],sys.argv[1:]
from emu2 import *
def nm(z): return next((n for n in sorted(BY.get(z,[])) if n),'L'+z)
def side_exe(h):
    L,seen=flen(h); o=[]
    for p in sorted(seen):
        i=seen[p]; t=i.op_str
        for m in set(re.findall(r'0x[0-9a-f]{6,8}',t)):
            v=int(m,16)
            if h<=v<h+L and (i.group(M.capstone.CS_GRP_JUMP)): t=t.replace(m,'+%x'%(v-h))
            elif 0x401000<=v<0x1c00000: t=t.replace(m,nm('%08x'%v)[:100])
        o.append((p,i.mnemonic,t))
    return o
def side_obj(o,n):
    d,R,sc,v=o.code(n); rel={p:(y,t) for p,y,t in R}; out=[]
    for i in M.MD.disasm(d,0):
        t=i.op_str; q=next((p for p in rel if i.address<=p<i.address+i.size),None)
        if q is not None:
            y,ty=rel[q]; ad=struct.unpack_from('<I',d,q)[0]; s=(nm(min(T[ah(y[0])])) if T.get(ah(y[0])) else ('{own}' if y[0] in o.def_ else '{NOWHERE}')+y[0])[:100]+('+%x'%ad if ad else '')
            t=s if ty==20 else re.sub(r'(ptr (?:\w+:)?)\[(?:0x)?%x\]'%ad if ad else r'(ptr (?:\w+:)?)\[0\]',lambda m:m[1]+'['+s+']',t) if re.search(r'\[(0x)?%x\]'%ad,t) else t+' {'+s+'}'
        elif i.group(M.capstone.CS_GRP_JUMP) and t.startswith('0x') or re.fullmatch(r'\d',t or '') and i.mnemonic[0]=='j': t='+%x'%int(t,16)
        out.append((i.address,i.mnemonic,t))
    return out
if __name__=='__main__':
    h,a=A[:2]; o=Ob(L7+'w/used/obj/%s.obj'%a); R=[r for r in csv.DictReader(open(K7+'used/SCAN.tsv'),delimiter='\t',quoting=csv.QUOTE_NONE) if r['home']==h and r['row']==a]
    for r in R:
        n=ah(r['function_RS4']) if r['name_now']=='same' else r['name_now']; x,y=side_exe(int(h,16)),side_obj(o,n); print('####',h,a,n[:150],r['used_now'],'<-',r['chain'][:120])
        kx=[re.sub(r'\+[0-9a-f]+$','+',(m+' '+t)) if m[0]=='j' else m+' '+t for _,m,t in x]; ky=[re.sub(r'\+[0-9a-f]+$','+',(m+' '+t)) if m[0]=='j' else m+' '+t for _,m,t in y]
        for tg,i1,i2,j1,j2 in difflib.SequenceMatcher(None,kx,ky,autojunk=False).get_opcodes():
            if tg=='equal':
                if 'diff' in A: print('   = %d lines'%(i2-i1)); continue
                for k in range(i1,i2): print('   %-62s'%('%x %s %s'%x[k])[:110])
            else:
                for k in range(max(i2-i1,j2-j1)): print(' R %-64s| C %s'%(('%x %s %s'%x[i1+k])[:64] if i1+k<i2 else '',('%x %s %s'%y[j1+k])[:90] if j1+k<j2 else ''))
