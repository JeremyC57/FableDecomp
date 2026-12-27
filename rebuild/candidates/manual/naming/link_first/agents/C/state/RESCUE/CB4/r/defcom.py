"""defcom.py KIT ROW=table...: short head comments of the DEF constructor rows (title, Leaf, Retail, Names, Class)"""
import re,sys,os,glob
L='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB4/'; K=sys.argv[1]; I=L+f'in/{K}/src/'
selfs={}
for l in open('rebuild/oracles/self_symbols.tsv'):
    p=l.split('\t'); selfs.setdefault(p[0],p[1])
PD={}
for f,n in (('egor_pdb_names.tsv','Ego_r.pdb'),('fablewin_pdb_names.tsv','FableWin.pdb'),('egod_carved_names.tsv','Ego_d.pdb')):
    for l in open('ghidra_out/'+f,errors='replace'):
        q=l.rstrip('\n').split('\t'); a=next((x for x in q if re.fullmatch(r'(0x)?[0-9A-Fa-f]{6,8}',x)),None)
        for x in q:
            if x[:3]=='??0' and x[3:4]!='?': PD.setdefault(x,{}).setdefault(n,a)
B={}
for l in open('rebuild/oracles/reloc_bindings.tsv'):
    p=l.rstrip('\n').split('\t')
    if p[0].startswith('??_7C') and '@@6B@' in p[0]: B[p[0][4:p[0].index('@')]]=p[1]
for f in sorted(glob.glob(I+'*.cpp')):
    r=os.path.basename(f)[:8]; t=open(f).read()
    m=re.search(r'^(C\w+)::(C\w+)\(',t,re.M)
    if not m or m.group(1)!=m.group(2): continue
    c=m.group(1); ls=t.split('\n'); i=next(k for k,l in enumerate(ls) if not l.startswith('//')); com=ls[:i]
    title=next((l for l in com if l.startswith('// '+c+'::')),None) or f'// {c}::{c}() -- default constructor'
    leaf=next((l.split()[2] for l in com if l.startswith('// Leaf: ')),selfs.get(r))
    if '@' not in leaf: leaf=selfs[r]
    j=' '.join(com); n=(re.search(r'(\d+) bytes[ ,.;(]',j[j.index('@ 0x'+r.upper()):] if '@ 0x'+r.upper() in j else j) or [0,'?'])[1]
    ev=', '.join(k+(' 0x'+v.upper().zfill(8) if v else '') for k,v in PD.get(leaf,{}).items()); one=len(PD.get(leaf,{}))==1
    new=[title,'// Leaf: '+leaf,f'// Retail: Fable.exe (TLC, VC7.1) @ 0x{r.upper()}, {n} bytes.',f'// Name: {ev}'+(' (one PDB).' if one else '.')+f' It stores the class table 0x{B[c].upper()} (RTTI name {c}).' if c not in ('CCutsceneDef',) else f'// Name: {ev}. It stores the class table 0x{B[c].upper()}.',
      f'// Class: engine/{c}.h with the members and the virtual functions of the PDB class record, so the table this unit writes has all 25 slots of Fable.exe.']
    if 'optimize("s"' in t: new.append('// Shape: the definition modules are compiled for size; the pragma stands behind the includes, so that inline functions of the headers keep the command line\'s setting.')
    if '\n    :' in t and r=='00670f70': new.append('// Shape: every member is zeroed in the initialiser list. InitialSheathedWeapon, ResetCombatTypeOnUnsheatheDefaultWeapons, HeroCombatDef, HeroCombatPCDef, DeferHitsIfBehindHitter,\n//   RecoverEvadeHitsPercent and DeadBodyDecayEffect stay unset, and UnsheatheWeaponsAutomatically keeps its value (`and 20h`), as in Fable.exe.')
    if r=='00f29d00': new.append('// Shape: compiled for speed; the constructors of CParentDefClassBase and CDefClassBase are expanded here, the call goes to CResource::CResource 0x009FBEC0.')
    open(f,'w').write('\n'.join(new+ls[i:])); print(r,n,leaf,ev)
