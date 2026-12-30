import re
t=open('old.sh').read(); a=''' || echo "STOP step 6b: clashes not 0 (brief point 10)"'''
o=a+'''; grep -q ' 0 pre-existing outside copies listed' $L/$K.sd.txt || echo "STOP step 6b: outside copies not 0 (brief point 11)"\n'''
assert t.count(o)==1; open('new.sh','w').write(t.replace(o,a+'\n'+open('part.txt').read()))
S='SCRATCH/lanes/'; st=S+'ahead/6b/out/C_NCURE_6'; o=[]; rows=[]
Q=dict((x.split()[0][-8:].lower(),i+1) for i,x in enumerate(open('/home/user/FableDecomp/rebuild/oracles/link_order.txt')) if x.split())
for l in open(st+'/OUTSIDE_COPIES.txt'):
    m=re.search(r'0x(\w{8}) new self \(pickany\) v 0x(\w{8}) \(pickany\): (\S+)',l)
    z=re.search(r'^size\t(\d+)\t',open(st+'/COMDAT_CMP_head_%s_%s.txt'%(m[1].lower(),m[2].lower())).read(),re.M)[1]
    o.append('- home 0x%s %s: 0x%s, %s bytes\n'%(m[1],m[3],m[2],z)); rows.append(m[2].lower())
print(len(o),sorted(rows)==sorted(open(S+'CB3/nc6/out33.txt').read().split()),'home line',Q.get('00660dd8'),'copies not behind it',[(r,Q.get(r)) for r in rows if not Q.get(r) or Q[r]<Q['00660dd8']])
open('OK33.txt','w').write("Copies that nothing in their row's object refers to and that stand there at HEAD with the same bytes (owner's decision of 2026-12-23, \"Allow unused copies\"). One line per row; the home has 75 bytes. Open work of HEAD, not of this kit.\n"+''.join(o))
