# fixkit.py KITDIR : P4B_STL2 post-build items: tests print the catalog PassPattern; ORACLE_EDITS (names) and CATALOG_EDITS (Module) for the ported rows
import sys, os, hashlib, re
K=sys.argv[1]
PAT={'0045bce4':'PASS_0045bce4','0045c75b':'OK_0045c75b','00461eaf':'PASS_461eaf_OK','00462595':'OK_00462595','00462f42':'OK_462f42','00471f52':'PASS_00471f52'}
ELEM={'0045bce4':'unsigned long','0045c75b':'ECreatureGeneratorGenerateType','00461eaf':'EActionRegisteredType','00462595':'EWeaponClass',
      '00462f42':'bool','00471f52':'EOpinionAttitudeType','0076b1a0':'ParticleAndEndPoints','00f26110':'CArenaCreatureDef','00f26aa0':'CArenaWaveDef','00f273b0':'CHeroSoulsCreatureDef'}
OLDNAME={'0045bce4':'_global::FreeMember0_0045bce4','0045c75b':'_global::FreeMember0_0045c75b','00461eaf':'_global::FreeMember0_00461eaf',
         '00462595':'_global::FreeMember0_00462595','00471f52':'_global::FreeMember0_00471f52',
         '0076b1a0':'CRetailVector_SPairCMember_0099eae020::~CRetailVector_SPairCMember_0099eae020','00f26110':'CRetailVector_poly0x38::~CRetailVector_poly0x38',
         '00f26aa0':'CRetailVector_poly0x3c::~CRetailVector_poly0x3c','00f273b0':'CRetailVector_poly0x34::~CRetailVector_poly0x34'}
OLDMOD={'0045bce4':'_global','0045c75b':'_global','00461eaf':'_global','00462595':'_global','00462f42':'_global','00471f52':'_global',
        '0076b1a0':'CRetailVector_SPairCMember_0099eae020','00f26110':'CRetailVector_poly0x38','00f26aa0':'CRetailVector_poly0x3c','00f273b0':'CRetailVector_poly0x34'}
rows=[l.rstrip('\n').split('\t') for l in open(K+'/FILES.tsv')]
for r in rows[1:]:
    p=r[0]; m=re.search(r'_([0-9a-f]{8})_test\.cpp$',p)
    if not m or m.group(1) not in PAT: continue
    a=m.group(1); f=os.path.join(K,r[3]); t=open(f,encoding='utf-8',newline='').read()
    t2=t.replace('std::printf("%s_TEST FAIL %%d\\n", fail)'%a,'std::printf("FAIL_%s %%d\\n", fail)'%a).replace('std::printf("%s_TEST PASS\\n")'%a,'std::printf("%s\\n")'%PAT[a])
    assert t2!=t and PAT[a] in t2, a
    open(f,'w',encoding='utf-8',newline='').write(t2)
    b=open(f,'rb').read(); r[1]=hashlib.sha1(b).hexdigest(); r[2]=str(b.count(b'\n'))
open(K+'/FILES.tsv','w').write(''.join('\t'.join(r)+'\n' for r in rows))
with open(K+'/ORACLE_EDITS.tsv','w') as o:
    o.write('address\tfield\told\tnew\n')
    for a,old in OLDNAME.items(): o.write(f'{a}\tname\t{old}\tstd::vector<{ELEM[a]}, std::allocator<{ELEM[a]}>>::_M_clear\n')
with open(K+'/CATALOG_EDITS.tsv','w') as o:
    o.write('address\tfield\told\tnew\n')
    for a,old in OLDMOD.items(): o.write(f'{a}\tModule\t{old}\tstd::vector\n')
print('ok')
