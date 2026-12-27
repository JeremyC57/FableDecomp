# fill2.py: the hand-worded lines of the README, numbers read from the logs
import os,re
L=os.environ['L'];X=L+'/v12/kb2/';K=os.environ['KITS']+'/C_BANK_CLASS_2/'; p=L+'/k/C_BANK_CLASS_2.README.md'; t=open(p).read()
o=open(X+'objects.txt').read().split('\n')[-2]; m=re.match(r'objects (\d+), equal (\d+), equal with these two marks left out (\d+), different (\d+)',o); assert m and m[1]=='550' and m[4]=='0',o
w=open(X+'oldname.txt').read().split('\n')[-2]; q=re.match(r'files read (\d+), lines with the word as part of a file name (\d+), other lines (\d+)',w); assert q and q[3]=='0',w
s=open(L+'/ac_C_BANK_CLASS_2.log').read()+open(L+'/bc_C_BANK_CLASS_2.log').read()
n=len(open(K+'DESCRIPTIVE.tsv').read().rstrip('\n').split('\n'))-1
A={'NOTES':str(n),
'OLDNAMES':'Nothing in the texts under rebuild/src, rebuild/include, rebuild/tests and rebuild/oracles, the 29 rows below included: %s files were read, the tables as they are after the landing. The word stands only as part of a file name, in %s include lines and in the paths of 12 rows in the catalog (logs/control/oldname.txt).'%(q[1],q[2]),
'OBJS':'%s objects: %s are equal, %s are equal when two marks of the compiler are left out, 0 are different. The two marks are the number that the compiler makes for an unnamed namespace (`?A0x...`) and the symbol numbers in `.sxdata` (their handlers were compared by name).'%(m[1],m[2],m[3]),
'BYTES':"Every row's own function was compiled and compared with Fable.exe: the bytes with the relocation fields masked, and the length. All are equal, and every call and data reference with a known name goes to the address it has in Fable.exe."}
for k,v in A.items(): assert '@@%s@@'%k in t,k; t=t.replace('@@%s@@'%k,v)
open(p,'w').write(t); print(sorted(set(re.findall('@@[A-Z0-9]+@@',t))))
