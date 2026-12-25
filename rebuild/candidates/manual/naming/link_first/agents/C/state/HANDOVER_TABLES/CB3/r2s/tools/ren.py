"""ren.py: rows in the retail tables of my classes whose own name is not the name FableWin.pdb / Ego_r.pdb gives the slot -> work/ren.pkl {addr:(old,new,sets,why)}"""
import pickle,os,collections,csv,re,glob
S=os.environ['S']; R=S+'/research/RS2/work/'; B=S+'/research/B_plans/'
BL=lambda s:re.sub(r'\?A0x[0-9a-f]{8}','?A0x',s.replace('??_E','??_G'))
def load():
    db=pickle.load(open(R+'db.pkl','rb')); tr=pickle.load(open(R+'truth.pkl','rb')); slf=db['self']
    fin={}; 
    for l in open(B+'FINISHED.tsv',errors='replace').read().split('\n')[1:]:
        w=l.split('\t')
        if len(w)>5: fin[w[0]]=w[5]
    lines={}
    for f in glob.glob(B+'lines/*.tsv'):
        for r in csv.DictReader(open(f,errors='replace'),delimiter='\t',quoting=csv.QUOTE_NONE): lines.setdefault(r['row'],set()).add(os.path.basename(f)[:-4])
    d=collections.OrderedDict(); tabs=collections.defaultdict(set)
    for t,x in tr.items():
        for i,(a,l,p,s) in enumerate(x['slots']):
            if p and l and BL(p)!=BL(l): d.setdefault(a,(l,p,s)); tabs[a].add((t,i))
    return db,tr,slf,fin,lines,d,tabs
if __name__=='__main__':
    db,tr,slf,fin,lines,d,tabs=load()
    have=collections.defaultdict(set); [have[v].add(k) for k,v in slf.items()]
    c=collections.Counter()
    for a,(l,p,s) in d.items():
        k=[]
        k.append('E/G only' if l.replace('??_E','??_G')==p.replace('??_E','??_G') else 'name')
        k.append('B lines' if a in lines else '')
        k.append('B finished same' if fin.get(a)==p else 'B finished other' if a in fin else '')
        k.append('taken' if have[p]-{a} else '')
        k.append('C' if 0x980000<=int(a,16)<0xc00000 or 0xcd0000<=int(a,16)<0xf40000 else '')
        c[tuple(k)]+=1
    for k,n in c.most_common(): print(n,k)
    print(len(lines))
    n=0
    for a,(l,p,s) in d.items():
        if l.replace('??_E','??_G')!=p: print(a,l,'->',p,s,len(tabs[a]),have[p]-{a}); n+=1
        if n>45: break
