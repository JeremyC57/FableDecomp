"""homesel.py KIT: selection (strong / pickany) of each row's own function in HEAD's object (from the census? no: qk/KIT/c/ROW.h.obj) and in the new one"""
import sys,struct,os,glob
L='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB4/'
def syms(p):
    b=open(p,'rb').read(); m,n,t,ps,ns=struct.unpack_from('<HHIII',b); st=ps+18*ns; i=0; sec={}; out={}
    while i<ns:
        e=b[ps+18*i:ps+18*i+18]; nm=e[:8]; s=(nm.rstrip(b'\0') if nm[:4]!=b'\0\0\0\0' else b[st+struct.unpack('<I',nm[4:])[0]:].split(b'\0',1)[0]).decode('latin1')
        v,sn,ty,cl,na=struct.unpack('<IhHBB',e[8:])
        if cl==3 and na and v==0 and sn>0: sec[sn]=(b[ps+18*(i+1)+14],struct.unpack_from('<I',b,20+40*(sn-1)+36)[0]&0x1000)
        elif sn>0 and cl==2 and ty==0x20: out[s]=sn
        i+=1+na
    return {s:('pickany' if sec.get(k,(0,0))[1] and sec[k][0]==2 else 'strong' if not sec.get(k,(0,0))[1] or sec[k][0]==1 else 'sel%d'%sec[k][0]) for s,k in out.items()}
if __name__=='__main__':
    K=sys.argv[1]; H=dict(l.split('\t')[:2] for l in open('rebuild/oracles/self_symbols.tsv') if '\t' in l); N={**H,**dict(l.rstrip('\n').split('=',1) for l in open(L+f'in/{K}/names.txt') if '=' in l)}
    for r in open(L+f'in/{K}/rows.txt').read().split():
        q=[]
        if r not in H:
            m=[l.split('Leaf: ')[1].strip() for l in open(glob.glob(f'rebuild/src/compiled/*/*/*_{r}.cpp')[0],errors='replace') if l.startswith('// Leaf: ')]; H[r]=m[0] if m else None; N.setdefault(r,H[r])
        for k,d in (('h',H),('n',N)):
            p=next((x for x in [L+f'qk/{j}/c/{r}.{k}.obj' for j in [K]+sys.argv[2:]] if os.path.exists(x)),'-')
            q.append(syms(p).get(d.get(r),'?') if os.path.exists(p) else 'no obj')
        if q[0]!=q[1] or '?' in q: print(r,*q,N.get(r))
