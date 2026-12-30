# every new #pragma optimize / inline line stands between #ifdef _MSC_VER and #endif (lines that HEAD has stay bare); neighbouring lines share one guard
import re,glob
NEWP={'0059525d':[-1],'005e3920':[0,1],'00655bc4':[0,1,2],'0065600a':[0,1],'0065bfbc':[0],'008e7040':[2,3]}
for a,idx in NEWP.items():
    for p in glob.glob('w/C_ONE_08/rebuild/src/compiled/*/*/*_%s.cpp'%a):
        t=open(p,'rb').read().decode('latin1'); nl='\r\n' if '\r\n' in t else '\n'; L=t.split(nl); P=[i for i,l in enumerate(L) if re.match(r'\s*#\s*pragma\s+optimize',l)]
        if any(L[P[k]-1].startswith('#ifdef _MSC_VER') for k in idx): print('guarded',a); continue
        want=sorted(P[k] for k in idx); runs=[]
        for i in want:
            if runs and runs[-1][-1]==i-1: runs[-1].append(i)
            else: runs.append([i])
        for r in reversed(runs): L[r[0]:r[-1]+1]=['#ifdef _MSC_VER']+L[r[0]:r[-1]+1]+['#endif']
        open(p,'wb').write(nl.join(L).encode('latin1')); print('guard',a,len(runs))
# measured without them: these two rows are right without their new mode lines, so the lines go
for a in ('008e7040','0065bfbc'):
    for p in glob.glob('w/C_ONE_08/rebuild/src/compiled/*/*/*_%s.cpp'%a):
        t=open(p,'rb').read().decode('latin1'); n,k=re.subn(r'#ifdef _MSC_VER\r?\n(?:[ \t]*#[ \t]*pragma optimize[^\n]*\n)+#endif\r?\n','',t); assert k==1,(a,k); open(p,'wb').write(n.encode('latin1')); print('mode lines out',a)
