import os,io,contextlib
with contextlib.redirect_stdout(io.StringIO()): exec(open(os.environ['L']+'/v12/pk/hdrsplit.py').read())
k='C_PKTABLES_1'; rs=open(O+k+'.rows').read().split(); X={}
for r in rs:
    if r in fn: X[r]=reach(r)
own={r for r in rs if r in fn and os.path.exists(S+'/r2/R1/tree/'+fn[r])}
for h in('libpk/CAudioFormat.h','libpk/CSoundAtmos.h','libpk/CStreamSoundBank.h','libpk/PKCTRKeyedList.h','libpk/PKCWideString.h','libpk/CSoundEmitter.h','libpk/CAllocateVisitor.h'):
    v=[r for r in X if h in X[r]]; print(h,len(v),' '.join(v[:14]))
f=open(L+'/v12/pk/pk1.hd','w'); al=set().union(*X.values())&H; f.write('\n'.join(sorted(al))+'\n'); print(len(al),'R1 headers reached by',len(X),'rows')
only=set(open(O+'R1_HEADERS_1.headers').read().split()); print('of these in R1_HEADERS_1',len(al&only))
