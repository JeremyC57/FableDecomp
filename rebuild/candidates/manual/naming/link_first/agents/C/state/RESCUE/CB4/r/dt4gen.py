"""dt4gen.py: Copy and GetSizeofClass homes (slots 19, 20) of DEF tables with made-up names, as members of the shared header on Alloc's switches -> in/C_DEFTAB_4/src"""
import re,os,subprocess
L='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB4/'; O=L+'in/C_DEFTAB_4/src/'
fs=subprocess.run(['git','ls-files','rebuild/src/compiled'],capture_output=True,text=True).stdout.split(); F={os.path.basename(p)[-12:-4]:p for p in fs}
PD={}
for f,n in (('egor_pdb_names.tsv','Ego_r.pdb'),('fablewin_pdb_names.tsv','FableWin.pdb'),('egod_carved_names.tsv','Ego_d.pdb')):
    for l in open('ghidra_out/'+f,errors='replace'):
        q=l.rstrip('\n').split('\t'); a=next((x for x in q if re.fullmatch(r'(0x)?[0-9A-Fa-f]{6,8}',x)),None)
        for x in q:
            if x[:6]=='?Copy@' or x[:15]=='?GetSizeofClass': PD.setdefault(x,{}).setdefault(n,a)
n=0
for l in open(L+'r/defslots.tsv'):
    o,c,tab,s,a,have,want=l.rstrip('\n').split('\t')
    if o=='1' or s not in ('19','20'): continue
    al=[p for p in fs if os.path.basename(p).startswith(c+'_Alloc_')]; h='rebuild/include/engine/%s.h'%c
    if not al or not os.path.exists(h): print(a,c,s,'no alloc' if not al else 'no header'); continue
    t=open(al[0]).read(); ht=open(h).read()
    code=[x for x in t.split('\n') if x.startswith('#define ') or x.startswith('#include ')]
    if f'engine/{c}.h' not in t: print(a,c,s,'Alloc has its own class'); code=['#define FABLE_RETAIL_CCHARSTRING','#define FABLE_RETAIL_CDEFSTRINGTABLE','#define FABLE_RETAIL_DEF_CLASS_BASE']+['#define '+x for x in sorted(set(re.findall(r'\bFABLE_RETAIL_%s_(?:DEF_OVERRIDES|RTTI_DECLS|COPY_DECLS|VIRTUAL_MODEL|TRANSFER)\b'%c.upper(),ht)))]+['#include "fable_string.h"',f'#include "engine/{c}.h"']
    ev=', '.join(k+(' 0x'+v.upper().zfill(8) if v else '') for k,v in PD.get(want,{}).items())+(' (one PDB)' if len(PD.get(want,{}))==1 else '')
    old=open(F[a]).read(); ln=re.search(r'(\d+)[- ]byte',old)
    if s=='19': title=f'// {c}::Copy(const CDefClassBase* other) -- copy every member of another {c}'; body=f'void {c}::Copy(const CDefClassBase* other)\n{{\n    *this = *(const {c}*)other;\n}}\n'
    else: title=f'// {c}::GetSizeofClass() -- the size of the class'; body=f'unsigned long {c}::GetSizeofClass()\n{{\n    return sizeof({c});\n}}\n'
    open(O+a+'.cpp','w').write('\n'.join([title,'// Leaf: '+want,f'// Retail: Fable.exe (TLC, VC7.1) @ 0x{a.upper()}.',f'// Name: slot {s} of the class table 0x{tab.upper()}; {ev}.']+code)+'\n#pragma optimize("s", on)\n\n'+body); n+=1
print(n)
