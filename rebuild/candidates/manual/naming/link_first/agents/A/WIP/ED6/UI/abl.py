"""abl.py BASE OUT what.. : leave-one-out on BASE/rebuild's text of 005ff190. what: switches | pairs | guards | dtor | all pairs"""
import os,sys,re,glob,shutil,subprocess
S=os.environ['S']; K=S+'/keep/ED6/'; base=sys.argv[1]; f=glob.glob(base+'/rebuild/src/compiled/*/*/*_005ff190.cpp')[0]; t=open(f,encoding='latin1',newline='').read().replace('\r\n','\n'); rel=f[len(base)+1:]
head=open(S+'/lanes/ED2/snap/'+rel,encoding='latin1').read().replace('\r\n','\n')
P='#ifdef _MSC_VER\n#pragma inline_depth(0)\n#endif\n'; Q='#ifdef _MSC_VER\n#pragma inline_depth()\n#endif\n'; V=[]
pos=[m.start() for m in re.finditer(re.escape(P),t)]; end=[m.start() for m in re.finditer(re.escape(Q),t)]; assert len(pos)==len(end)==7
def cut(t,ks):
    for k in sorted(ks,reverse=True): t=t[:end[k]]+t[end[k]+len(Q):]; t=t[:pos[k]]+t[pos[k]+len(P):]
    return t
w=sys.argv[3:]
if 'switches' in w:
    for s in dict.fromkeys(re.findall(r'(?m)^#define (\w+)',t)):
        if not re.search(r'(?m)^#define %s\b'%s,head): V.append(('without '+s,re.sub(r'(?m)^#define %s\b.*\n'%s,'',t)))
if 'pairs' in w: V+=[('without pair %d: %s'%(k+1,t[pos[k]+len(P):end[k]].strip()[:80]),cut(t,[k])) for k in range(7)]+[('without all seven',cut(t,range(7)))]
if 'guards' in w:
    g='    if (!cards.empty())\n'; n=len(re.findall(r'(?m)^ +if \(!cards\.empty\(\)\)\n',t)); V.append(('without the %d guards !cards.empty()'%n,re.sub(r'(?m)^ +if \(!cards\.empty\(\)\)\n','',t))); V.append(('without the guard of the regions loop',re.sub(r'(?m)^ +if \(i < regions\.size\(\)\)\n','',t))); V.append(('without all guards',re.sub(r'(?m)^ +if \((!cards\.empty\(\)|i < regions\.size\(\))\)\n','',t)))
if 'dtor' in w: V.append(('without DefineRegionQuestMapDestructor',re.sub(r'(?m)^inline void DefineRegionQuestMapDestructor.*\n','',t)))
o=open(sys.argv[2],'w')
for n,x in [('the text',t)]+V:
    assert n=='the text' or x!=t,n; d='w/UX'; shutil.rmtree(d,ignore_errors=True); os.makedirs(os.path.dirname(d+'/'+rel)); open(d+'/'+rel,'w',encoding='latin1').write(x); open(d+'/rows','w').write('005ff190\n')
    subprocess.run(['timeout','60','bash',K+'L1/tc.sh',d],capture_output=True); r=subprocess.run(['python3',K+'L3/own.py',d,'-v'],capture_output=True,text=True).stdout.splitlines()
    s=[l.split() for l in r if 'strong' in l]; bad=['%s(%s,%s)'%(q[4],q[3],q[2]) for q in map(str.split,(l for l in r if 'copy' in l and 'EQUAL targets ok' not in l))]
    z='%s: own %s; copies not equal: %s'%(n,' '.join(s[0][3:4]+s[0][5:6]+(['targets ok'] if 'targets ok' in ' '.join(s[0]) else ['other targets'])) if s else 'NO OBJECT (compiler error or hang)',' '.join(bad) or '-'); print(z[:230],flush=True); o.write(z+'\n'); o.flush()
