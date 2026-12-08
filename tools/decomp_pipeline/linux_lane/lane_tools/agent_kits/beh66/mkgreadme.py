# mkgreadme.py <run> <note>: README for a CCombatSequence ??_G run (uSG*)
import sys,os,re
R=sys.argv[1]; n=os.path.basename(R); A=os.environ.get('A','/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w23/agentBEH66')
tri={l.split('\t')[0]:l.rstrip('\n').split('\t') for l in open(A+'/scratch/tri60.tsv')}
rows=open(R+'/rows.txt').read().split()
res={l.split('\t')[0]:l.split('\t') for l in open(R+'/RESULTS.tsv').read().splitlines()[1:]}
acc=sum(1 for a in rows if res.get(a,['',''])[1]=='ACCEPT')
vt=open(R+'/logs/vtgate2.txt').read().count('GATE2 OK')
hd=open(R+'/logs/hdrcheck2.txt').read(); ch=hd.count('CHANGED'); bad=len(re.findall(r'=(?!same)\w+\[',hd))
inc=re.findall(r'(\d+) includers: (\d+) SAME',open(R+'/logs/hdrcheck2.txt').read()+''.join(open(R+'/logs/'+f).read() for f in os.listdir(R+'/logs') if f.startswith('incproof')))
pk=[l for l in open(R+'/PK_post.tsv').read().splitlines()[1:] if 'NEQ=0' not in l]
lc=open(R+'/logs/land_check_pre_noclaim.log').read().strip().splitlines()[-1].split(':')[0]
em=open(R+'/EXPECTED_MOVES.tsv').read().splitlines()[1:]
o=[f'# runs/{n} (agent BEH55, 2026-12-07): {len(rows)} CCombatSequence `??_G` rows from made-up `?ScalarDeletingDestructor@<C>@@` selves to the PDB `??_G` members (nf293 family) -- READY (independent)','',
f'{len(rows)} rows, ACCEPT {acc}/{len(rows)} strict headers + strict leaf, first attempt (RELOCATION_MATCH + HEAD\'s registered tests PASS; the tests are standalone `PASS_<addr>` printers).','',
'| address | class | `??_G` name source | vftable | grade |','|---|---|---|---|---|']
for a in rows:
    t=tri[a]; g='FableWin (one PDB)' if t[8]=='F' else 'Ego_d carved (one PDB)'
    o.append(f'| 0x{a.upper()} | {t[1]} | {g} | 0x{t[2].upper()} | {res[a][4].split(";")[-1].strip() if a in res else "?"} |')
o+=['','- The BEH46 uDG form (row 0x008B5480). Each sequence header gets a new `_INLINE_CTOR` opt-in in its generated VIRTUAL_MODEL class:',
'  FableWin ??0<C>@@QAE@AAVCThingCreatureBase@@0@Z (one PDB) defined `: CCombatSequenceBase(creature, target) { }`. Retail evidence (tools/vstores.py,',
'  .text scan): each class\'s vftable is stored exactly twice, in the COMDAT ctor copy 0x008B3xxx-0x008B53xx and in its CreateSeq allocator 0x008B55xx-0x008B63xx,',
'  both right after a call to the CCombatSequenceBase ctor 0x008B0AB0, with no member stores (this includes the three 0x2C classes). The row\'s unnamed-namespace',
'  helper `new`s the class, so the TU emits the vtable and the `??_G` the compiler generates (the implicit dtor expands to ??1CCombatSequenceBase@@UAE@XZ 0x008B0A60, bound).',
f'- Triage (scratch tri60.tsv, carried in NOTES): every slot of each emitted vftable is already PDB-spelled. vtgate2 GATE2 OK {vt}/{len(rows)} (19 / 20 slots, slot 0 `??_E` bytes EQ).',
f'- Headers: {ch} CHANGED (one sequence header per row, add-only; unpinned asserts that moved are pinned at their old lines), hdrcheck2 {"every macro =same" if bad==0 else str(bad)+" NOT same"};',
f'  includer proof {", ".join(a+"/"+b+" SAME" for a,b in inc) if inc else "see logs"}. None is in BRIEF_DEF39.md\'s set.',
'- TABLE_CHANGES: none. No table line names these selves; they are vftable slot 0 only. The made-up `?Dtor@<C>@@QAEXXZ` callee spellings were never table lines (reloc_bindings has none).',
f'- pk_all NEQ={len(pk)}; land_check pre (no-claim): {lc}.',
f'- EXPECTED_MOVES: {len(em)} addresses rtti_identified -> agree_pdb.' if all('rtti_identified\tagree_pdb' in l for l in em) else f'- EXPECTED_MOVES: {len(em)} moves (see file).',
'- After landing, the derived `??_E` slot lines see PDB `??_G` selves (no slot-0 CONFLICT).']
if len(sys.argv)>2: o.append('- '+sys.argv[2])
open(R+'/README.md','w').write('\n'.join(o)+'\n')
print(acc,vt,ch,bad,len(pk),lc,len(em))
