"""cmp.py OBJ : the template functions of the spike against the slots of lists.tsv"""
import os,subprocess,sys
W=os.environ['W'];K=os.environ['KEEP']; D={l.split('\t')[0]:l.rstrip('\n').split('\t') for l in open(W+'/rebuild/candidates/manual/naming/link_first/agents/A/WIP/GEN6/lists.tsv')}
MAP=eval(open(sys.argv[2]).read()); S=subprocess.run([sys.executable,os.path.dirname(os.path.abspath(__file__))+'/syms.py',sys.argv[1]],capture_output=True,text=True).stdout.split()
for tag,(con,keyed) in MAP.items():
    for n,i in dict(IsEqual=0,IsLess=1,IsKeyEqual=2,IsKeyLess=3,TransferAllFrom=16,FindByKey=17).items():
        s=[x for x in S if x.startswith('?%s@?$PKCTR'%n) and tag in x and 'KeyedList' in x.split('@')[1]]
        if s and D[con][2+i]!='-': print(subprocess.run([sys.executable,K+'/dcmp.py',sys.argv[1],s[0],D[con][2+i]],capture_output=True,text=True).stdout.strip()[-60:],n,tag)
    s=[x for x in S if x.startswith('??_G?$PKCTR') and 'KeyedList' in x and tag in x]
    if s: print(subprocess.run([sys.executable,K+'/dcmp.py',sys.argv[1],s[0],D[keyed][6]],capture_output=True,text=True).stdout.strip()[-60:],'??_G',tag)
