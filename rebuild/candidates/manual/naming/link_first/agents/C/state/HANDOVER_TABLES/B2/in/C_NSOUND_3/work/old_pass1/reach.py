"""reach.py OBJDIR NAMES.tsv: every function an object defines and its rows reach (calls, class tables), compared with Fable.exe at the address that Fable.exe's own bytes give; no names of HEAD are used"""
import sys,os,struct,collections
sys.path.insert(0,'SCRATCH/lanes/CD2/x5'); import fn
D=sys.argv[1]; NM=dict(l.rstrip('\n').split('\t') for l in open(sys.argv[2])); H={}
for l in open('SCRATCH/lanes/CD2/tree/rebuild/oracles/self_symbols.tsv'):
    q=l.split('\t'); H[q[0]]=q[1]
bad=n=0; seen=set(); W={}
for r,s in sorted(NM.items()):
    p=f'{D}/{r}.obj'; Q=[(s,int(r,16),'row')]; done={}
    while Q:
        s,a,via=Q.pop()
        if s.startswith('$T'): continue                                       # tables of the exception handling: labels inside a section
        if s in done:
            if done[s]!=a: print(r,'TWO ADDRESSES',s[:100],'%x %x'%(a,done[s]))
            continue
        x=fn.fn(p,s)
        if x and s.startswith('__ehhandler$'): a-=len(x[0])-10                    # the symbol stands behind the unwind parts of its section
        if not x: continue
        done[s]=a; d,R=x; e=bytearray(fn.rd(a,len(d)) or b''); d0=bytes(d); d=bytearray(d)
        if len(e)<len(d): continue
        tab=s.startswith('??_7'); f=bytes(e)
        for o,_,t in R:
            for q in (d,e): q[o:o+4]=b'\0'*4
        if not tab:
            n+=1
            if d!=e:
                if (s,a) not in seen: print(r,'DIFF %08x'%a,s[:110],len(d),'via',via[:60]); bad+=1; seen.add((s,a))
                continue
            h=H.get('%08x'%a)
            if h and h!=s and '%08x'%a not in NM: W[s,'%08x'%a,h]=r
        for o,m,t in R:
            k=struct.unpack_from('<i',f,o)[0]; ad=struct.unpack_from('<i',d0,o)[0]; b=(k-ad+a+o+4 if t==20 else k-ad)&0xffffffff
            Q.append((m,b,s))
print('functions compared',n,'differ',bad); print('homes with another name:')
for (s,a,h),r in sorted(W.items()): print(' ',a,s[:110],'| HEAD',h[:80],'|',r)
