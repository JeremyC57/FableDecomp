# // Flags: lines of every kit source against the catalog after CATALOG_EDITS.tsv (same reading as c32book flags); // Leaf: lines; EQUAL-to-HEAD files; header line in EXPECTED_ADD
import re,os
S='@S@/'; H='/home/user/FableDecomp/rebuild/'; ps=open(H+'build_candidates.ps1',encoding='utf-8-sig').read(); E={}
for b in re.findall(r"\[pscustomobject\]@\{(.*?)\n    \}",ps,re.S):
    kv=dict(re.findall(r"(\w+) = '([^']*)'",b)); E[kv.get('Address','').lower()]=kv
fl=lambda s:sorted(f for f in s.split() if f not in('/O2','/Oy','/W3','none','(none)','-'))
for l in open(S+'lanes/ahead/kits.txt'):
    k,L,_=l.split(); I=S+f'lanes/{L}/in/{k}/'; ed={}; anye=set()
    for x in open(I+'CATALOG_EDITS.tsv').read().split('\n')[1:]:
        q=x.split('\t'); q[0] and anye.add(q[0])
        if len(q)>3 and q[1]=='CompilerFlags':
            ed[q[0]]=q[3]
            if (E[q[0]].get('CompilerFlags') or '-')!=q[2]: print(k,'CATALOG_EDITS old value is not HEAD',q,E[q[0]].get('CompilerFlags'))
        elif len(q)>3 and (E[q[0]].get(q[1]) or '-')!=q[2]: print(k,'CATALOG_EDITS old value is not HEAD',q,'HEAD:',E[q[0]].get(q[1]))
    for f in sorted(os.listdir(I+'src')):
        a=f[:8]; t=open(I+'src/'+f,errors='replace').read(); m=re.search(r'^// Flags:(.*)$',t,re.M); c=ed.get(a,E[a].get('CompilerFlags','')); h=open(H+'src/compiled/'+E[a]['Source'],errors='replace').read(); mh=re.search(r'^// Flags:(.*)$',h,re.M)
        s=fl(m[1]) if m else []
        if s!=fl(c) and (a in anye or (fl(mh[1]) if mh else [])!=s): print('STOP' ,k,a,'Flags line',s,'catalog',fl(c),'| HEAD text',mh[1].strip() if mh else '-','same as HEAD' if (fl(mh[1]) if mh else [])==s else 'CHANGED')
    b=[d+'/'+f[:8] for d,z in(('src','Source'),('tests','TestSource')) for f in sorted(os.listdir(I+d)) if open(I+d+'/'+f,'rb').read().replace(b'\r\n',b'\n')==open(H+('src/compiled/' if d=='src' else 'tests/')+E[f[:8]][z],'rb').read().replace(b'\r\n',b'\n')]
    if b: print(k,'equal to HEAD',b)
    0 and None; ea=open(I+'EXPECTED_ADD.tsv').read().split('\n')[0] if os.path.exists(I+'EXPECTED_ADD.tsv') else '-'
    print(k,'EXPECTED_ADD first line:',ea[:40])
