"""whohas.py NAME.. : objects of lp5 (today's w/lo/hd over it) that define NAME: selection, size, equal to Fable.exe at ADDR when given as NAME=ADDR"""
import os,sys,glob
src=open(os.environ['S']+'/keep/ED6/survey.py').read(); a0=sys.argv[1:]; sys.argv=['x','/dev/null']; exec(src[:src.index("if __name__")])
who.clear(); who.update({A(x.split('=0x')[0]):x.split('=0x')[1] if '=0x' in x else '00401000' for x in a0}); want=set(who)
Q={os.path.basename(p):p for p in glob.glob(S+'/lanes/LK2/lp5/obj/*.obj')}; Q.update({os.path.basename(p):p for p in glob.glob('w/lo/hd/obj/*.obj')}); G=collections.defaultdict(list)
for p in Q.values():
    for r in one(p): G[r[1],r[2],r[3],r[4]].append(r[5])
for k,v in sorted(G.items()): print(k[0][:90],*k[1:],'x%d'%len(v),' '.join(sorted(v)[:12]))
