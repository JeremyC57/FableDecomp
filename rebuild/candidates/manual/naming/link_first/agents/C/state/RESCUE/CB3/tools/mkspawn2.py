# mkspawn2.py N: in/C_SPAWNEDHDR_N with whole sources (src/) from HEAD's tree $W: the switch line after the row's FABLE_RETAIL_SUSPENDABLE_PROCESS line; tests that link the row's object alone get one more /alternatename line; rows whose source is an #include of such a row are added
import os,re,glob,shutil,sys
n=sys.argv[1]; L=os.environ['L']; W=os.environ['W']; T=os.environ['S']+'/wt_cb3/rebuild/tests'; I=f'{L}/in/C_SPAWNEDHDR_{n}'; shutil.rmtree(I,ignore_errors=True); os.makedirs(I+'/src'); os.makedirs(I+'/tests'); SW='FABLE_RETAIL_CSPAWNEDFUNCBASE_PREDICATE_DTOR_DECL_ONLY'
idx={f[-12:-4]:f for f in glob.glob(W+'/rebuild/src/compiled/*/*/*.cpp')}; R=open(f'{L}/uc/spawned_{n}.txt').read().split(); odd=[]; rows=[]; bn={os.path.basename(idx[r]):r for r in R}; inc=[]
for f in idx.values():
    b=open(f,'rb').read()
    if b.count(b'\n')<40 or b'.cpp"' in b:
        for m in re.findall(rb'#include "([^"]+\.cpp)"',b):
            q=os.path.basename(m.decode())
            if q in bn: inc.append((f[-12:-4],bn[q]))
for r in R:
    b=open(idx[r],'rb').read(); nl=b'\r\n' if b'\r\n' in b else b'\n'; m=list(re.finditer(rb'^#define FABLE_RETAIL_SUSPENDABLE_PROCESS\b[^\n]*\n',b,re.M))
    if len(m)!=1 or SW.encode() in b: odd.append((r,len(m))); continue
    i=m[0].end(); open(f'{I}/src/{r}.cpp','wb').write(b[:i]+b'#define '+SW.encode()+nl+b[i:]); rows.append(r)
    t=glob.glob(f'{T}/{r[:2]}/{r[2:4]}/*_{r}_test.cpp')
    if t:
        c=open(t[0],'rb').read()
        if b'/alternatename' in c and b'CPredicateBase@NScript@@@@QAE@XZ' not in c:
            k=re.search(rb'^#pragma comment\(linker, "/alternatename:[^\n]*OnPredicateFail@CSpawnedFuncBase@@UAEXXZ=(\w+)"\)\r?\n',c,re.M)
            if not k: odd.append((r,'test')); continue
            z=b'\r\n' if b'\r\n' in c else b'\n'; open(f'{I}/tests/{r}.cpp','wb').write(c[:k.end()]+b'#pragma comment(linker, "/alternatename:??1?$CCountedPointer@$$CBVCPredicateBase@NScript@@@@QAE@XZ='+k[1]+b'")'+z+c[k.end():])
w=lambda f,h,x: open(f'{I}/{f}','w').write(h+'\n'+''.join(y+'\n' for y in x)); add=sorted({a for a,b in inc if a not in rows})
w('HAND.tsv','owner\told\tnew\ttarget',[]); w('MODEL.tsv','row',rows+add); shutil.copy(L+'/in/C_TABSWITCH_1/KIT.tsv',I+'/KIT.tsv'); open(I+'/rows.txt','w').write('\n'.join(rows+add)+'\n')
print(n,len(R),'rows',len(rows),'edited, not made:',odd,'include rows',inc,'tests',os.listdir(I+'/tests'))
if n=='4':   # the two rows whose callee gets its landed name (RS6 G024), drafts in nv/sp4 (made from the same HEAD text)
    H=[]; NEW='?AddSpawnedFunction@CScriptBase@@QAEXPAVCSpawnedFuncBase@@ABVCCharString@@@Z'
    for r in('00d167c0','00d16bb0'):
        d=open(f'{L}/nv/sp4/{r}.cpp','rb').read(); s=open(f'{I}/src/{r}.cpp','rb').read(); assert SW.encode() in d and abs(len(d)-len(s))<200; shutil.copy(f'{L}/nv/sp4/{r}.cpp',I+'/src/'); H.append(f'{r}\t?Add@CQ_BountyHuntScript@NScript@@QAEXPAUCSpawnedFuncPhase3@@ABVCCharString@@@Z\t{NEW}\t00cb7e50')
    w('HAND.tsv','owner\told\tnew\ttarget',H); w('KIT.tsv','address\tfamily\tkind\tside\troute\ttarget_spelling\towner_rows\tflags',[f'00cb7e50\tG024\tbinder\tbinder\thand_port\t{NEW}\t00d167c0,00d16bb0\t'])
