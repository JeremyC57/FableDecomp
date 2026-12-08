# basevt.py: for each intermediate-base ctor address in isurvey (col 6 != 8fd255): the base's own vftable (from the ctor bytes), its diff vs
# CAIStateGroupBase 0x01288C60, then each derived row's diff vs the base vftable. Spellings: landed Leaf / self_symbols.
import os,re,subprocess,sys
exec(open(os.environ['A']+'/tools/vtdiff.py').read().split('sv={')[0])
sv=[l.rstrip('\n').split('\t') for l in open(os.environ['A']+'/isurvey.tsv')]
held={l.split('\t')[0] for l in open(os.environ['S']+'/w23/agentBEH7/HELD.tsv')}
groups={}
for r in sv:
    if r[5]!='8fd255' and r[0] in held: groups.setdefault((r[5],r[6]),[]).append(r)
b0=vt(0x01288C60)
for (ba,bn),rs in sorted(groups.items()):
    d=subprocess.run(['objdump','-d','-M','intel',f'--start-address=0x{ba}',f'--stop-address=0x{int(ba,16)+300:x}',os.environ['FABLE_EXE']],capture_output=True,text=True).stdout
    vts=[]
    for l in d.splitlines():
        m=re.search(r"mov\s+DWORD PTR \[(esi)\],0x([0-9a-f]+)",l)
        if m and int(m.group(2),16)>0x1200000: vts.append(int(m.group(2),16)); break
        if '\tret' in l: break
    bv=vts[0]; s=vt(bv)
    print(f'## {bn} ctor {ba} vft {bv:08x} n={len(s)} own:',' '.join(f'{k}={nm("%08x"%s[k])}' for k in range(1,len(s)) if k>=len(b0) or s[k]!=b0[k]))
    for r in rs:
        t=vt(int(r[7],16))
        print('  ',r[0],r[2][14:],'hdr' if r[3]!='-' else 'nohdr','n=',len(t),' '.join(f'{k}={nm("%08x"%t[k])}' for k in range(1,len(t)) if k>=len(s) or t[k]!=s[k]))
