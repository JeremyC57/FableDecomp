# p/ and A.txt, HAND.tsv, KIT.tsv lines of the 22 funclet rows (rerun after mkkit.py): only the first comment line changes
source /opt/fable_lane/p9_b7/env2; python3 - <<'P'
import re,os,glob
K='/opt/fable_lane/p9_b7/krw/'; W=os.environ['W']
C='CFloatReverbDspEngine::CFloatReverbDspEngine()'; D='CFloatReverbDspEngine::~CFloatReverbDspEngine()'
F={a:('00c6a650',C) for a in '012165b0 012165b8 012165c3 012165ce 012165dc 012165ea 012165f8 01216606 0121661e'.split()}
F.update({a:('00c6a780',D) for a in '01216640 01216648 01216653 0121665e 0121666c 0121667a 01216688 01216696 012166ae 012166bc'.split()})
F['01216588']=('00c6a340','CFloatLongReverb::~CFloatLongReverb()'); F['01216818']=('00c75980','CFloatLongReverb::CFloatLongReverb()'); F['01216710']=('00c6afc0','CSoundOutput00c6afc0::CSoundOutput00c6afc0')
for f,q,c in (('012164e0','00c698d0','CFloatShortReverbModule::CFloatShortReverbModule()'),('01216500','00c69930','CFloatShortReverbModule::~CFloatShortReverbModule()'),('01216520','00c69990','CFloatLongReverbModule::~CFloatLongReverbModule()'),('01216540','00c6a280','CFloatShortReverb::CFloatShortReverb()'),('01216560','00c6a2e0','CFloatShortReverb::~CFloatShortReverb()'),('01216580','00c6a340','CFloatLongReverb::~CFloatLongReverb()'),('012167f0','00c75530','CFloatLongReverbModule::CFloatLongReverbModule()'),('01216810','00c75980','CFloatLongReverb::CFloatLongReverb()')): F[f]=(q,c)
A=[a for a in open(K+'A.txt').read().split() if not a.startswith('012')]
H=[l for l in open(K+'HAND.tsv').read().splitlines() if l and not l.startswith('012')]; T=[l for l in open(K+'KIT.tsv').read().splitlines() if l and not l.split('\t')[6].startswith('012')]
for a,(p,n) in F.items():
    s=glob.glob(W+'/rebuild/src/compiled/*/*/*_%s.cpp'%a); assert len(s)==1; k_='/opt/fable_lane/p9_b7/krv/p/%s.cpp'%a; t=open(k_ if os.path.exists(k_) else s[0],encoding='utf-8',newline='').read()   # krv/p = HEAD once B_REVERB_2 has landed
    u,k=re.subn(r'^(// EH unwind funclet @ 0x\w+ of )[^\n(]*?(?:\(\))?( \(parent @ 0x%s\))'%p.upper(),r'\g<1>%s\2'%n,t); assert k==1,a
    open(K+'p/%s.cpp'%a,'w',encoding='utf-8',newline='').write(u)
    for l in [l.split('\t') for l in H if l.startswith(p+'\t')]: H.append('\t'.join([a]+l[1:])); T.append('%s\tB7\tbinder\tbinder\thand_port\t%s\t%s\t'%(l[3],l[2],a))
open(K+'HAND.tsv','w').write('\n'.join(H)+'\n'); open(K+'KIT.tsv','w').write('\n'.join(T)+'\n'); open(K+'A.txt','w').write('\n'.join(A+sorted(F))+'\n')
print(len(A),len(F),len(H),len(T))
P
python3 /opt/fable_lane/p9_b7/tools2/ehhand.py /opt/fable_lane/p9_b7/krw
