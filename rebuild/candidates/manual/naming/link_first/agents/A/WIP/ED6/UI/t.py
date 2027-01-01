"""t.py DIR u|p [-SWITCH ..] : 005ff190 with the head of 0060c900 (switches, includes); u = body as it is, p = with the sibling's pragmas; -X leaves a line with switch X out, +X adds one"""
import os,sys,glob,re
S=os.environ['S']; R=S+'/lanes/ED2/snap/rebuild/src/compiled/'; d,m=sys.argv[1:3]; out=[x[1:] for x in sys.argv[3:] if x[0]=='-']; add=[x[1:] for x in sys.argv[3:] if x[0]=='+']
A=glob.glob(R+'00/5f/*_005ff190.cpp')[0]; B=glob.glob(R+'00/60/*_0060c900.cpp')[0]; rd=lambda p:open(p,encoding='latin1',newline='').read().replace('\r\n','\n')
a,b=rd(A),rd(B); i=a.index('#define'); hb=b[b.index('#define'):b.index('// Ego_r.pdb / FableWin.pdb ?GetGuildSealRecallRegion')]; hb=hb.replace('#define FABLE_RETAIL_CTCINVENTORYMAP_MAPLIST\n','')
L=[l for l in hb.split('\n') if not any(re.match(r'#define %s\b'%x,l) for x in out)]; hb=''.join('#define %s\n'%x for x in add)+'\n'.join(L)
f='void CTCInventoryMap::CreateMapMarkers('; body=a[a.index(f):] if m=='u' else b[b.index(f):][:b[b.index(f):].index('\n}')+3]
p=d+'/rebuild/src/compiled/'+A[len(R):]; os.makedirs(os.path.dirname(p),exist_ok=True); open(p,'w',encoding='latin1',newline='').write(a[:i]+hb+body); open(d+'/rows','w').write('005ff190\n')
