"""objlog.py: objects.txt, one line per row of the kit, from objs.tsv (rows whose two objects objcmp.py finds the same) and objnorm.py's result for the rest"""
import os,re,subprocess
L=os.environ['L']; X=L+'/v12/kb2/'; al=open(X+'diff_all.rows').read().split(); O={}
for l in open(X+'objs.tsv'):
    q=l.rstrip('\n').split('\t'); O[q[0]]=(q[1],q[2])
bad={}
t=subprocess.run(['python3',L+'/t/objnorm.py',X+'obj'],capture_output=True,text=True).stdout
for l in t.splitlines():
    if re.match('[0-9a-f]{8} ',l): bad[l[:8]]=l[9:]
o=[]; n=[0,0,0]
for a in al:
    if a not in O: o.append(a+'\tNOT COMPILED'); n[2]+=1; continue
    s,d=O[a]
    if s=='EQUAL': o.append(a+'\tEQUAL\tall '+d.split()[1]+' sections: bytes, relocations, symbol names'); n[0]+=1
    elif d.startswith('FAIL') or a in bad: o.append('\t'.join((a,'DIFFERS',d[:200],bad.get(a,'')[:300]))); n[2]+=1
    else: o.append(a+'\tEQUAL\tall '+re.match(r'same \d+ of (\d+)',d)[1]+' named sections: bytes, relocations, symbol names; left out: the number the compiler makes for an unnamed namespace (?A0x........), and the handlers of .sxdata are compared by name, not by symbol number'); n[1]+=1
o.append('objects %d, equal %d, equal with these two marks left out %d, different %d'%(len(al),*n)); open(X+'objects.txt','w').write('\n'.join(o)+'\n'); print(o[-1]); print(t.splitlines()[-1])
