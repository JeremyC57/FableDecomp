# vftable_ev.py <retail exe> <held5 scratch> : ??_7CSoundEvent@@6B@ as the unit object and the constructor row's object emit it, slot by slot, against
# the retail table at 0x012B3674 (libpk has no RTTI, so vtgate2 cannot find the table). A slot symbol the tables do not hold yet is bound to the
# retail slot address in the sandbox reloc_bindings.tsv (witness 00c213c0) and appended to TABLE_EDITS.
import sys,os,struct
sys.path.insert(0,'/home/user/FableDecomp/tools/decomp_pipeline'); import reloc_identity as R
H=sys.argv[2]; sys.path.insert(0,H+'/tools'); import pecut
img=pecut.load(sys.argv[1]); retail=struct.unpack('<12I',pecut.cut(img,0x12b3674,48))
bp=H+'/root_ev/rebuild/oracles/reloc_bindings.tsv'; BL=open(bp,encoding='utf-8',newline='').read().rstrip('\n').split('\n'); have={l.split('\t')[0]:l.split('\t')[1] for l in BL[1:]}
selfs={}
for l in open(H+'/root_ev/rebuild/oracles/self_symbols.tsv').read().splitlines()[1:]:
    q=l.split('\t'); selfs[q[1]]=q[0]
added=[]
print('# ??_7CSoundEvent@@6B@ slot by slot against the retail table at 0x012B3674 (libpk has no RTTI: vtgate2 reports "retail vftable not found")')
for a in ('00c213c0','00c21ba0'):
    o=f'{H}/lv_ev/00/c2/{a}/{a}.obj'; secs,syms=R.coff_read(o,relocation_types=True)
    for s in syms.values():
        if s['name']=='??_7CSoundEvent@@6B@' and s['sec']>0:
            sec=secs[s['sec']-1]; n=len(sec['data'])//4; bad=0; print(f'object {a}:')
            for i in range(n):
                nm=syms[sec['relocs'][i*4]]['name']; ad=selfs.get(nm) or have.get(nm)
                if not ad:
                    ad='%08x'%retail[i]; BL.append(f'{nm}\t{ad}\t00c213c0'); have[nm]=ad; src='new binding (slot)'
                    added.append(f'reloc_bindings\tadd\t{nm}\t{ad}\t00c213c0\tvftable slot {i} of 0x012B3674 (the function is not a row yet)')
                else: src='self' if nm in selfs else 'binding'
                v='OK' if int(ad,16)==retail[i] else 'DIFF'; bad+=v!='OK'
                print(f'   slot {i:2d}  retail {retail[i]:08x}  {v}  {src:18s} {nm}')
            print(f'   {n} slots (retail 12), {bad} differ')
open(bp,'w',encoding='utf-8',newline='').write('\n'.join(BL)+'\n'); open(H+'/TABLE_EDITS_ev.tsv','a').write('\n'.join(added)+'\n')
