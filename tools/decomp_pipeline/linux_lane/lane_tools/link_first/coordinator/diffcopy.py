import re,glob,os,subprocess,sys
S='/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad'; W=S+'/wt_coord'
t=open(W+'/rebuild/build_candidates.ps1',encoding='utf-8',errors='replace').read(); pos={}
for m in re.finditer(r'(?i)_([0-9a-f]{8})\.cpp',t): pos.setdefault(m[1].lower(),m.start())
q=subprocess.run(['python3',S+'/qedit.py','list'],capture_output=True,text=True).stdout.strip().split('\n')[-1].replace('queue: ','').split()
own={}
for k in q:
    for K in (f'{S}/codex_review/kits/{k}',f'{W}/rebuild/candidates/manual/naming/link_first/agents/B/kits/{k}'):
        if os.path.exists(K+'/SELF_SYMBOLS.tsv'):
            for l in open(K+'/SELF_SYMBOLS.tsv'):
                p=l.split('\t')
                if len(p)>1: own[(p[0].lower(),p[1])]=k
            break
seen=set(); out={}
for f in sys.argv[1:]:
    for l in open(f,errors='replace'):
        if 'OUTSIDE' not in l or 'DIFFERENT' not in l: continue
        m=re.search(r'0x([0-9A-F]{8}) new self \((\w+)\) v 0x([0-9A-F]{8}) \((\w+)\): (\S+) \[(.*)\]',l)
        if not m: print('?',l[:200]); continue
        h,c=m[1].lower(),m[3].lower(); k=own.get((h,m[5]))
        if not k or (h,c) in seen: continue
        seen.add((h,c)); out.setdefault(k,[]).append((h,c,'home first' if pos.get(h,9e9)<pos.get(c,-1) else 'COPY FIRST','unreferenced' if 'unreferenced' in m[6] else 'REFERENCED','HEAD copy' if "copy is HEAD's" in m[6] else 'KIT?',m[5][:70]))
for k in q:
    if k in out:
        ok=os.path.exists(glob.glob(W+f'/rebuild/candidates/manual/pending/*/{k}')[-1]+'/DIFFCOPY_OK.txt')
        print('==',k,len(out[k]),'reviewed' if ok else 'NOT REVIEWED')
        for r in out[k]: print('  ',*r)
