# mksth.py N ROWFILE...: in/C_STHINGDTOR_N (whole sources) from R5's proposal 004ab170: its patches applied to HEAD's text ($W); N=1 also the header with the switch
import os,sys,glob,subprocess,shutil
n=sys.argv[1]; L=os.environ['L']; W=os.environ['W']; P=os.environ['S']+'/r2/R5/PROPOSAL_004ab170'; I=f'{L}/in/C_STHINGDTOR_{n}'; shutil.rmtree(I,ignore_errors=True); os.makedirs(I+'/src'); os.makedirs(I+'/tests')
idx={f[-12:-4]:f for f in glob.glob(W+'/rebuild/src/compiled/*/*/*.cpp')}; T={l.split('\t')[0]:l.rstrip('\n').split('\t') for l in open(P+'/ROWS.tsv').read().splitlines()[1:]}; bad=[]; rows=[]
def ap(src,pat,out):
    shutil.copy(src,out); b=open(out,'rb').read(); crlf=b'\r\n' in b
    if crlf: open(out,'wb').write(b.replace(b'\r\n',b'\n'))
    q=out+'.p'; open(q,'wb').write(open(pat,'rb').read().replace(b'\r\n',b'\n')); r=subprocess.run(['patch','-s','-F0',out,q],capture_output=True,text=True); os.remove(q)
    for x in glob.glob(out+'.orig')+glob.glob(out+'.rej'): os.remove(x)
    if crlf: b=open(out,'rb').read(); open(out,'wb').write(b.replace(b'\r\n',b'\n').replace(b'\n',b'\r\n'))
    return r.returncode==0
for f in sys.argv[2:]:
    for r in open(f).read().split():
        if r in rows: continue
        if not ap(idx[r],P+'/'+T[r][3],f'{I}/src/{r}.cpp'): bad.append(r); os.remove(f'{I}/src/{r}.cpp'); continue
        q=f'{I}/src/{r}.cpp'; b=open(q,'rb').read(); assert b'EMPTY_SCRIPT_THING_CLEANUP_PASS31' not in b,r; open(q,'wb').write(b.replace(b'FABLE_RETAIL_CSCRIPTTHING_INLINE_DTOR_BODY',b'FABLE_RETAIL_EMPTY_SCRIPT_THING_CLEANUP_PASS31')); rows.append(r)   # the header has R5's one-line body under this switch already
for r in rows:
    if os.path.exists(f'{L}/keep_tests/{r}.cpp'): shutil.copy(f'{L}/keep_tests/{r}.cpp',I+'/tests/')
w=lambda f,x: open(f'{I}/{f}','w').write(x); w('HAND.tsv','owner\told\tnew\ttarget\n'); w('MODEL.tsv','row\n'+''.join(r+'\n' for r in rows)); shutil.copy(L+'/in/C_TABSWITCH_1/KIT.tsv',I+'/KIT.tsv'); w('rows.txt',''.join(r+'\n' for r in rows)); print(n,len(rows),'bad',bad)
