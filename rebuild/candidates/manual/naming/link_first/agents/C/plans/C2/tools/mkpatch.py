"""mkpatch.py GROUP... : patches/<GROUP>.patch (unified, -p1 from the repo root) = edits/<GROUP>.jsonl applied to W; checks each patch with patch --dry-run and that the patched text is byte-identical to the text that was proven (Leaf line aside)."""
import json,subprocess,glob,shutil
from common import *
I=src_index();os.makedirs(ME+'/patches',exist_ok=True);STRIP=lambda b:re.sub(rb'^// Leaf:[^\n]*\n?',b'',b,flags=re.M).replace(b'\r',b'')
for g in sys.argv[1:]:
    out=ME+'/tmp/final/'+g;shutil.rmtree(out,ignore_errors=True)
    r=subprocess.run(['python3','tools/apply_edits.py',W,'edits/%s.jsonl'%g,'--out',out],capture_output=True,text=True,cwd=ME);assert r.returncode==0,(g,r.stdout[-300:])
    P=b'';n=0;stale=[]
    fs=[(I[a],out+'/'+os.path.basename(I[a]),a) for a in sorted({json.loads(l)['row'] for l in open(ME+'/edits/%s.jsonl'%g)})]
    if g=='P10':fs=[(W+'/rebuild/include/engine/CQ_BanditCampBossBattleScript.h',ME+'/tmp/inc/engine/CQ_BanditCampBossBattleScript.h',None)]
    for o,nw,a in fs:
        rl=o[len(W)+1:];d=subprocess.run(['diff','-u','--label','a/'+rl,'--label','b/'+rl,o,nw],capture_output=True).stdout
        if d:P+=d;n+=1
        t=ME+'/tmp/p/%s_%s.cpp'%(a,g)
        if a and(not os.path.exists(t) or STRIP(open(t,'rb').read())!=STRIP(open(nw,'rb').read())):stale.append(a)
    open(ME+'/patches/%s.patch'%g,'wb').write(P)
    c=subprocess.run(['patch','--dry-run','-p1','-s','-f','-d',W,'-i',ME+'/patches/%s.patch'%g],capture_output=True,text=True)
    print(g,'files',n,'dry run',c.returncode,(c.stdout+c.stderr)[:200],'not yet proven with this text',len(stale),stale[:5])
