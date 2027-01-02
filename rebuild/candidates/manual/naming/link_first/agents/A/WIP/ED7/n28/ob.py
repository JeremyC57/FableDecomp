"""ob.py OBJ REGEX : the functions of an object in the PDBs (FableWin, Ego_r) whose decorated name matches, with the landed address of the same name"""
import sys,re,os
W=os.environ['W'].rstrip('/')+'/'
home={}
for l in open(W+'rebuild/oracles/self_symbols.tsv',errors='replace'):
    p=l.rstrip('\n').split('\t')
    for q in p[1:2]:
        if q.startswith(('?','@','_')): home.setdefault(re.sub(r'\?A0x[0-9a-f]{8}','?A0x',q),[]).append(p[0])
if __name__=='__main__':
    for t,f in (('F','fablewin'),('E','egor')):
        for l in open(W+'ghidra_out/%s_obj_functions.tsv'%f,errors='replace'):
            p=l.rstrip('\n').split('\t')
            if p[0].endswith(sys.argv[1]) or os.path.basename(p[0].replace('\\','/'))==sys.argv[1]:
                if re.search(sys.argv[2],p[-1] if len(p)>6 else ''): print(t,p[2],p[3],','.join(home.get(re.sub(r'\?A0x[0-9a-f]{8}','?A0x',p[-1]),['-'])),p[-1][:190])
