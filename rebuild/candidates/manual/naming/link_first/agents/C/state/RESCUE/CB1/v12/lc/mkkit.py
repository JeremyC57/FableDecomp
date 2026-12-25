"""mkkit.py: kit folder C_BANK_LISTS_2 (six new rows) from the drafts beside it; the empty tables have the header lines of the newest built kit"""
import os,re,hashlib,subprocess,struct,shutil
S=os.environ['S']; L=os.environ['L']; K=os.environ['KITS']; D=L+'/v12/lc/'; N='C_BANK_LISTS_2'; k=K+'/'+N; src=K+'/C_FILLN_1'
subprocess.run(['rm','-rf',k]); os.makedirs(k+'/stage/rebuild/src/compiled/00/c0'); os.makedirs(k+'/stage/rebuild/tests/00/c0'); os.makedirs(k+'/logs')
for f in os.listdir(src):
    if f.endswith('.tsv'): open(k+'/'+f,'w').write(open(src+'/'+f).readline())
for f in ('BOOK_EXTRA.txt','DEFINERS.txt','OWNER_DEFINERS.txt','HDR_AS_HEAD.txt'): open(k+'/'+f,'w').close()
shutil.copy(src+'/land_check.sh',k+'/land_check.sh')
for f in ('OWNERS.tsv','SELF_SYMBOLS.tsv'): print(f,open(k+'/'+f).read()[:80])
d=open(os.environ['FABLE_EXE'],'rb').read(); pe=struct.unpack_from('<I',d,60)[0]; n=struct.unpack_from('<H',d,pe+6)[0]; o=pe+24+struct.unpack_from('<H',d,pe+20)[0]
def retail(a,l):
    for i in range(n):
        vs,va,rs,rp=struct.unpack_from('<IIII',d,o+40*i+8)
        if 0x400000+va<=a<0x400000+va+rs: return d[rp+a-0x400000-va:][:l]
R=[]
for f in sorted(os.listdir(D)):
    m=re.match(r'(PKCTR\w+?)_(PKCTR\w+)_(00c0f\w{3})\.cpp$',f)
    if m: R.append((m[3],f,m[2]))
R.sort(); T={'00c0f290':'012B22C8','00c0f3a0':'012B2308','00c0fbe0':'012B2440','00c0fd30':'012B2488','00c0fd70':'012B24D0','00c0fdb0':'012B2518'}
H={}
def add(f,l): H.setdefault(f,[]).append(l)
import sys; ss=[]
for a,f,short in R:
    s=open(D+f).read(); leaf=re.search(r'// Leaf: (\S+)',s)[1]; cls=re.match(r'// (.*?)::PKCTR\w+\(PKCC',s)[1]; mod=re.sub(r', &.*>','>',cls)
    mod=re.sub(r'[ &]','',cls); fl='/EHsc' if '// Flags: /EHsc' in s else ''; b=retail(int(a,16),18)
    assert b[:2]==b'\x8b\xc1' and b[-3:]==b'\xc2\x04\x00' and struct.pack('<I',int(T[a],16)) in b
    t=f[:-4]+'_test.cpp'
    for p,x,kind in (('rebuild/src/compiled/00/c0/'+f,D+f,'new row source'),('rebuild/tests/00/c0/'+t,D+t,'new row test')):
        c=open(x,'rb').read(); open(k+'/stage/'+p,'wb').write(c); add('FILES.tsv','\t'.join((p,hashlib.sha1(c).hexdigest(),str(c.count(b'\n')),'stage/'+p,kind,'')))
    add('NEW_ROWS.tsv','\t'.join((a,mod,short,'18',b.hex(),'00/c0/'+f,'00/c0/'+t,'PASS_'+a,fl,'','add')))
    add('BOUNDS.tsv','\t'.join((a,'18',mod+'::'+short,'%s: the only code that stores the table 0x%s; int3 padding before and after'%(N,T[a]))))
    add('LABELS.tsv','\t'.join((a,mod+'::'+short,'the only code that stores the table 0x%s; the class of that table is landed (C_BANK_LISTS_1)'%T[a])))
    add('DESCRIPTIVE.tsv','\t'.join(('add',a,leaf,'one-source:libpk/PKCTR%sList.h constructor; the only code reference to %s'%('' if short=='PKCTRList' else 'Keyed',T[a].lower()),'libpk has no PDB or RTTI; not in the name lists of Ego_r, FableWin and Ego_d; same form as the landed 0x00C0F180 of CDriver')))
    add('SELF_SYMBOLS.tsv','\t'.join((a,leaf,'RELOCATION_MATCH',leaf))); add('TABLE_CHANGES.tsv','\t'.join(('add',leaf,a,a,N+': the address of the constructor, by the new row')))
    add('EXPECTED_MOVES.tsv','\t'.join((a,'-','agree_descriptive')))
for f,l in H.items():
    h=open(k+'/'+f).read(); h=h if not re.match(r'00',h) else ''; open(k+'/'+f,'w').write(h+'\n'.join(l)+'\n')
open(k+'/rows.txt','w').write(''.join(a+'\n' for a,_,_ in R)); open(k+'/ROWS.txt','w').write(''.join(a+'\n' for a,_,_ in R))
