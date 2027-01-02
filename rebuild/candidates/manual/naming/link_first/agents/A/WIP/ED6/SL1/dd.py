import sys,os,pickle,csv; sys.argv=['x']
D,REF,cn,rows=pickle.load(open('w/M/full.def.pkl','rb')); S=os.environ['S']; W=os.environ['W']
FW={}
for l in open(W+'/ghidra_out/fablewin_obj_functions.tsv',encoding='latin1'):
    p=l.rstrip('\n').split('\t')
    if len(p)>6 and p[6]: FW.setdefault(p[6],[]).append((p[0].split('\\')[-1],p[1],p[3]))
c=0
for l in open(S+'/keep/ED6/M/lists/SLOT_NAMES.tsv'):
    p=l.rstrip('\n').split('\t')
    if p[1]!='landed name is a made-up free function': continue
    n=p[3]; g=n.replace('??_E','??_G') if n.startswith('??_E') else n; d='??1'+g[4:].replace('@@UAEPAXI@Z','@@UAE@XZ') if g.startswith('??_G') else ''
    cp=D.get(g,[])+(D.get(n,[]) if n!=g else [])
    print(p[0],g[:60],'| copies',[(a,k[0],s,h) for a,k,s,h,_ in cp],'| FW ??_',[x[0]+'#'+x[1] for x in FW.get(g,FW.get(n,[]))][:2],'| ~',[x[0]+'#'+x[1]+' '+x[2] for x in FW.get(d,[])][:2],'| ~home',[(a,k,s,h) for a,k,s,h,_ in D.get(d,[])][:3])
