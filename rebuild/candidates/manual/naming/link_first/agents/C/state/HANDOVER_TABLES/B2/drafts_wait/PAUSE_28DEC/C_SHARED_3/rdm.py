"""rdm.py: selection, error and copy figures into the README draft of C_SHARED_3 (trial objects of s3/obj)"""
import re,subprocess
L='$S/lanes/CD2/'; t=open(L+'readme_shared3.md').read()
o=subprocess.run(['bash',L+'tools/homechk.sh','C_SHARED_3','s3',L+'in/C_SHARED_3',L+'s3/obj/n'],capture_output=True,text=True).stdout; a=sorted(set(re.findall(r'SELECTION_CHANGE (\w{8}) NODUPLICATES -> ANY',o))); m=re.search(r'(\d+) changed, (\d+) not measured',o); assert int(m[1])==len(a) and m[2]=='0',o[-600:]
print('pick-any',a); print('\n'.join(l for l in o.split('\n') if 'NOT STATED' in l)[:3000]); t=t.replace('ANYCOUNT',str(len(a))).replace('ANYLIST',', '.join('0x'+x.upper() for x in a))
e=re.findall(r'(\d+) of (\d+) errors caught',open(L+'s3/k1.log').read()); x,y=(sum(int(q[i]) for q in e) for i in(0,1)); assert y-x==1,(x,y); t=t.replace('ERRLINE',f'{y} deliberate errors in copies of the objects, {x} caught (the other one: section 3)')
open(L+'readme_shared3_v.md','w').write(t); print('errors',y,x)
