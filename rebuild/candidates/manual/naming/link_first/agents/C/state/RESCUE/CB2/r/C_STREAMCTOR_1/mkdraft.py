# mkdraft.py : draft folder codex_review/kits/C_STREAMCTOR_1 (stage files, FILES.tsv, proof files, README) without respell_batch.py, whose harmless copy check needs the line of slot_copy.tsv at HEAD
import os,subprocess,hashlib,shutil
S='/tmp/claude-0/s/912842151751/scratchpad/'; K='C_STREAMCTOR_1'; D=S+'codex_review/kits/'+K+'/'; R=S+'lanes/CB2/r/'+K+'/'; X=S+'lanes/CB2/extra/'+K+'/'; W=S+'wt_cb2_h'
g=lambda *a:subprocess.run(['git',*a],capture_output=True,cwd=W)
fl=g('ls-tree','-r','--name-only','HEAD','rebuild/src/compiled','rebuild/tests').stdout.decode().split('\n')
P=[('rebuild/include/engine/CMemoryDataInputStream.h',R+'inc/engine/CMemoryDataInputStream.h')]
for a in open(R+'in.txt').read().split():
    P.append(([f for f in fl if f.startswith('rebuild/src') and f.endswith('_%s.cpp'%a)][0],R+'e/%s.cpp'%a))
    if os.path.exists(R+'et/%s.cpp'%a): P.append(([f for f in fl if f.startswith('rebuild/tests') and f.endswith('_%s_test.cpp'%a)][0],R+'et/%s.cpp'%a))
shutil.rmtree(D,ignore_errors=True); os.makedirs(D+'stage'); o=['staged_path\tsha1\tlines\tscratch_location\tkind\thead_sha1']; n=0
for p,s in sorted(P):
    b=open(s,'rb').read(); h=g('show','HEAD:'+p).stdout
    if b==h or b.replace(b'\r\n',b'\n')==h.replace(b'\r\n',b'\n'): continue
    if b'\r\n' in h and b'\r\n' not in b: print('CRLF at HEAD',p); b=b.replace(b'\n',b'\r\n')
    os.makedirs(os.path.dirname(D+'stage/'+p),exist_ok=True); open(D+'stage/'+p,'wb').write(b); n+=1
    o.append('\t'.join([p,hashlib.sha1(b).hexdigest(),str(len(b.splitlines())),'stage/'+p,'replace',hashlib.sha1(h).hexdigest()]))
open(D+'FILES.tsv','w').write('\n'.join(o)+'\n'); shutil.copytree(X,D,dirs_exist_ok=True); shutil.copy(R+'in.txt',D+'rows.txt'); print(n,'files')
