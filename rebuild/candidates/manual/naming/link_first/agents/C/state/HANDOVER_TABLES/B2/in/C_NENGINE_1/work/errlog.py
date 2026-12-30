import re,sys
X='SCRATCH/lanes/CB3/ne1/'; I='SCRATCH/lanes/CB3/in/C_NENGINE_1/'
E={};r=None;K=set(sys.argv[1].split(',')) if len(sys.argv)>1 else set()
for f in('alltests.1.log','again.log','again2.log','again3.log','again4.log','again5.log','again6.log','again7.log'):
    try: L=open(X+f)
    except OSError: continue
    for l in L:
        m=re.match('([0-9a-f]{8}) (.*)',l)
        if m: r=m[1]; ok=m[2].startswith('PASS'); own='without the object NO EXE' in l; continue
        m=re.match(r'\s+errors (\d+) noticed (\d+) ?(\[.*\])?',l)
        if m and ok and own: E[r]=(int(m[1]),int(m[2]),eval(m[3]) if m[3] else [])
SL='the address of a result that nobody reads (the slot is dead after the call)'; TAG='the address of an empty tag that the callee never reads'; TRUE='another number than 1 for `true`; it is only tested for zero'
MAP='the end of the component map is only compared with the entry that was found, and the entry is always there, because the bit of the component was tested first'
W='overwritten by a later store before anything reads it'
R={('005bbc4e',0x2b):SL,('005f83d7',0x21):TAG,('005f8c0a',0x5):TAG,('005fa3a5',0x27):TAG,('005fa3a5',0x23):TRUE,('005f847f',0x28):'the next store at +2Fh writes the new pointer to the same place in every case',('005fa10a',0x36):'the slot holds the old number of elements, which is 0 on this path already',
('0065b854',0x38):MAP,('0065b854',0x388):MAP,('0065b854',0x425):MAP,('0065b854',0x4a0):MAP,('0065b854',0x3f):MAP.replace('the end of the component map is only compared with the entry that was found, and','the kind of the found entry is compared with a number that is larger still;'),('0065b854',0x4b):'the path for a thing without a village component; every thing that comes here has one, as the read of [ebp+8] after it shows no test',
('0065b854',0x546):'the last reference to the definition; the village itself holds one, so the count never gets to 0 here',('0065b854',0x552):'the last reference to the definition; the village itself holds one, so the count never gets to 0 here',
('0065f943',0x19):TAG,('0065ff5e',0x1a):SL,('00660ae2',0x63):SL,('00660cce',0x63):SL,('00660d49',0x63):SL,
('00706b50',0xdc):W+' (+F4h)',('0070a570',0x2e):W+' (+37h)',('0070a570',0x1ec):'the counter of the local map, which ends here',
('00706d10',0x13):W+' (+28h)',('00706d10',0x43):W+' (+4Bh)',('00706d10',0x65):W+' (+7Bh)',('00706d10',0x68):W+' (+7Eh)',('00706d10',0x6d):W+' (+81h)',('00706d10',0x7e):W+' (+BEh)',('00706d10',0x8c):'the end of the capacity of an empty list; the copy constructor reads begin and end only',
('00709090',0x5):'the last bit of the multiplier for the division by 12; the quotient is the same for ranges of up to a few hundred million bytes',('007094d0',0xa):'a filler instruction before the loop',
('007093c0',0x11):W+' (+36h)',('007093c0',0x13):W+' (+38h)',('007093c0',0x16):W+' (+3Bh)',('007093c0',0x38):W+' (+67h)',('007093c0',0x46):'the end of the capacity of an empty list; the copy constructor reads begin and end only',
('0070aaf0',0x32):W+' (+54h)',('0070aaf0',0x35):W+' (+57h)',('0070aaf0',0x37):W+' (+59h)',('0070aaf0',0x57):W+' (+68h)',('0075f860',0x4f):'the slot holds the argument n, which is 0 on this path already',('0075faa0',0x25):TRUE,
('00a4b1d0',0x10):'the end of the capacity of an empty frame; copies read begin and end only',('00b2f5e0',0x8e):'the release of the blends of an empty record: it has no block, so the place is not reached',('00b2f5e0',0x41):'the first number of the default record; its 0 is copied as a constant, the slot is never read',('00b2f5e0',0x45):'the second number of the default record; its 0 is copied as a constant, the slot is never read',('00b2f5e0',0x51):'the end of the capacity of an empty list; the copy constructor reads begin and end only',
('007066a0',0xc2):'the back link of a new list node; the list is only read forwards and freed',('007066a0',0x141):'the head of the local list, which is freed next',('007066a0',0x144):'the head of the local list, which is freed next',('00706b50',0x121):'the head of the local list, which is freed next',('00706b50',0x124):'the head of the local list, which is freed next'}
for a in('00660240','00660298','006602f0','00660348'): R[a,0x42]=SL
for a in('00660787','00660894','0066090a','00660980','006609f6','00660a6c'): R[a,0x5f]=SL
for a in('00660ae2','00660cce','00660d49'): R[a,0x48]='the end of the search range; the search stops before it, because the task is in the list'
for a in('0065ead6','0065eb30','0065eb8a','0065ebe4','0065ec3e','0065ec98'): R[a,0x2f]=TRUE
R['0065ea75',0x36]=TRUE
for a in('0065f9e0','0065fa0a','0065fa34','0065fa5e','0065fa88','0065fab2'): R[a,0x19]=TAG
for a in('00660b5d','00660bd8','00660c53'): R[a,0x63]=SL; R[a,0x48]=R['00660ae2',0x48]
R['0075f130',0x7]='the last bit of the multiplier for the division by 56; the quotient is the same for ranges of up to a few hundred million bytes'
for o in(0x4c,0x58): R['0065be6c',o]=R['0065b854',0x546]
for o in(0x3b9,0x3f7,0x5c7): R['0065b854',o]=TRUE
exec(open(X+'reasons2.py').read()) if len(sys.argv)<0 else None
for o in(0x18e,0x1a3,0x1ae,0x1b9,0x1c4,0x1cf,0x1da,0x1e5,0x1f0,0x1f8,0x200,0x208,0x210): R['0075e4c0',o]='the default value of a field in the branch for saving; only the modes that load or clear read a default'
T=set(re.findall(r'^([0-9a-f]{8})',open(X+'testrows.txt').read(),re.M)); e=n=0; out=[]; bad=[]
for r in sorted(E):
    if r not in T: continue
    a,b,m=E[r]; e+=a;n+=b; out.append('%s errors %d noticed %d'%(r,a,b))
    if b==0: bad.append((r,'NONE NOTICED'))
    for x in m:
        o=int(re.search(r' at \+([0-9a-f]+)',x)[1],16); w=R.get((r,o))
        if not w: bad.append((r,x))
        out.append('    %s: %s'%(x,w))
print('rows',len(out and [x for x in out if x[0]!=' ']),'errors',e,'noticed',n,'not noticed',e-n); print('missing rows',sorted(T-set(E))); print('no reason:',bad)
open(I+'logs/error_control.txt','w').write('Each line: how many errors were made in the own function of the row, one at a time, and how many the test noticed. jump = condition turned round, store / field / number / mask = one bit of the displacement or number changed, without = the store taken out.\n%d rows, %d errors, %d noticed\n\n'%(len([x for x in out if x[0]!=' ']),e,n)+'\n'.join(out)+'\n')
