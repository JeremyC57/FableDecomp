"""defthin.py: slot-0 homes of the DEF kit as thin rows on the constructor's unit"""
import subprocess,re,sys
sys.path.insert(0,'/tmp/claude-0/s/912842151751/scratchpad/lanes/CB4/r')
import vt
L='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB4/'; O=L+'in/C_DEFX/src/'
PD={}
for f,n in (('egor_pdb_names.tsv','Ego_r.pdb'),('fablewin_pdb_names.tsv','FableWin.pdb'),('egod_carved_names.tsv','Ego_d.pdb')):
    for l in open('ghidra_out/'+f,errors='replace'):
        q=l.rstrip('\n').split('\t'); a=next((x for x in q if re.fullmatch(r'(0x)?[0-9A-Fa-f]{6,8}',x)),None)
        for x in q:
            if x[:4] in ('??_G','??_E') : PD.setdefault(x,{})[n]=a
files={re.search(r'_([0-9a-f]{8})\.cpp$',p).group(1):p for p in subprocess.run(['git','ls-files','rebuild/src/compiled'],capture_output=True,text=True).stdout.split() if re.search(r'_([0-9a-f]{8})\.cpp$',p)}
C={}; exec(open(L+'r/defgen_x.py').read().split('X[')[0]) if 0 else None
T=eval(open(L+'r/defthin_t.py').read())
def dtor(a):
    b=b''.join(vt.rd(a+4*k).to_bytes(4,'little') for k in range(4)); i=b.index(0xe8); return a+i+5+int.from_bytes(b[i+1:i+5],'little',signed=True)
for r,(c,tab,h) in T.items():
    d=dtor(int(h,16)); y=c+'@'
    g=PD.get('??_G'+y+'@UAEPAXI@Z',{}); e=PD.get('??_E'+y+'@UAEPAXI@Z',{})
    ev=[]
    if g: ev.append(', '.join(k+(' 0x'+v.upper().zfill(8) if v else '') for k,v in g.items())+(' has it' if len(g)==1 else ' have it'))
    if e: ev.append(', '.join(k+(' 0x'+v.upper().zfill(8) if v else '') for k,v in e.items())+(' has' if len(e)==1 else ' have')+' the ??_E form')
    assert ev,(c,'no PDB')
    open(O+h+'.cpp','w').write(f'''// {c}::`scalar deleting destructor'(unsigned int) -- slot 0 of the class table 0x{tab.upper()}: run the destructor 0x{d:08X}, then free the object when flag bit 0 is set
// Leaf: ??_G{c}@@UAEPAXI@Z
// Name: written by the compiler; {', '.join(ev)}.
// TU: VC7.1 writes it beside the class table, in the unit of 0x{r.upper()}, included below with no code of its own (Option S).
#include "../{files[r][len('rebuild/'):]}"
''')
    print(h,c,hex(d),ev)
