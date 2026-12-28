"""gen15.py: finished texts that belong to naming answers (conf.FINISHED): as they are, and with the other changes of ready/ laid over. Proof: compile."""
from gen8 import *
import glob
def main():
    H=how();CD={}
    for d in reversed(Q.FINISHED):
        for p in sorted(glob.glob(d+'*.cpp')):
            a=os.path.basename(p)[:8];f=SXF.get(a)
            if not f or f not in H:continue
            t=Q.rd(p);b=Q.wt(f) or '';C=CD.setdefault(f,[]);lf=lambda x:re.sub(r'(?m)^// Leaf:[ \t]*\S+',lambda m:'// Leaf: '+DEC[a],x,count=1) if a in DEC and LEAF.search(x) else x
            C.append(('finished text '+p.replace(Q.S,''),lf(t)))
            r=current(f)[0]
            if r and r!=b:
                x,n=Q.merge3(t,b,r) if hasattr(Q,'merge3') else (None,1)
                if not n and x not in(t,r):C.append(('finished text %s with the other edits of the file'%p.replace(Q.S,''),lf(x)))
    print(len(CD),'files');return H,CD
if __name__=='__main__':
    putsrc();H,CD=main();L=improve(CD,H,'finished texts',4);pickle.dump(dict(L),open(BD+'log15.pkl','wb'));tally(H)
