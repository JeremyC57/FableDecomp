"""desc3.py, then the table of each function in its note (desc3.py finds no table of the abstract bases, or a wrong one)"""
import os,re,subprocess,sys
L=os.environ['L']; D=L+'/v12/ld/'; subprocess.run([sys.executable,L+'/v12/pk/desc3.py','C_LISTDEL_1',D[:-1]],check=True)
g={}; exec(re.search(r'(?s)^R=\[.*?\]\n',open(D+'gen.py').read(),re.M)[0],g); W={}
for a,d,t,k,c,o in g['R']: W[a]='slot 4 of the class table 0x%s, whose other functions are landed as members of PKCTRList<%s>'%(t,c); W[d]='one caller, the deleting destructor 0x%s in slot 4 of the class table 0x%s'%(a.upper(),t)
for f,i in ((L+'/k/C_LISTDEL_1/DESCRIPTIVE.tsv',1),(L+'/k/C_LISTDEL_1.spec.tsv',0)):
    o=[]
    for l in open(f).read().splitlines():
        q=l.split('\t')
        if q[i] in W:
            l=re.sub(r' slot \d+ of table 0x[0-9A-F]{8};','',l); s='FableWin and Ego_d;'; assert l.count(s)==1; l=l.replace(s,s+' '+W[q[i]]+';')
        o.append(l)
    open(f,'w').write('\n'.join(o)+'\n')
