# bd1in.py: inputs of C_BASEDTOR_1 (in/C_BASEDTOR_1): one patch per row from bd1.py / bd1b.py, HAND.tsv with every changed called name, KIT.tsv
import os,sys,re,difflib,subprocess; L=os.environ['L']; I=L+'/in/C_BASEDTOR_1'; sys.path.insert(0,L+'/tools'); 
def mod(p):
    s=open(p).read(); d={'__name__':'x'}; a=sys.argv; exec(compile(s,p,'exec'),d); sys.argv=a; return d
C=mod(L+'/tools/bd2t.py'); A=mod(L+'/tools/bd1.py'); B=mod(L+'/tools/bd1b.py'); ent=A['ent']; S4=['00d408b0','00e11bb0','00e4a060','00ec46b0']; D2={'00a006e0':'CSharedOwner_00a006e0','00ba7f40':'CBase_0099a2e0_Derived_00ba7f40'}
E=['row\tedit\tfile'];H=['owner\told\tnew\ttarget'];K=['address\tfamily\tkind\tside\troute\ttarget_spelling\towner_rows\tflags']; R=sorted(S4+B['R']+list(D2)); os.makedirs(I+'/p4',exist_ok=True); BC='??1CBaseClass@@UAE@XZ'
PAR={'004cb780':'004c8cf0','005d9f50':'005d8d50','007a6be0':'007a69f0'}; VT={'00695540':'0125c11c','006955b0':'0125c13c'}
def pdbs(w): return [n for n,f in(('Ego_r.pdb','egor_pdb_names'),('FableWin.pdb','fablewin_pdb_names'),('Ego_d.pdb','egod_carved_names')) if any(w in l or w.replace('??_G','??_E') in l for l in open(f'ghidra_out/{f}.tsv',encoding='latin-1'))]
def thin(a):
    w=C['own'](a); q=PAR.get(a) or C['T'][a][0]; v=VT.get(a) or C['T'][a][2]; d=pdbs(w); dm=subprocess.run(['llvm-undname',w],capture_output=True,text=True).stdout.strip().splitlines()[-1]
    dm=re.sub(r'^public: virtual (void \*|void)? ?__thiscall ','',dm).rsplit('(',1)[0]; print(a,dm,d)
    dm=dm.replace('deleting dtor','deleting destructor')
    h=f"// {dm}(unsigned int flags) -- compiler-generated: calls the base destructor, then operator delete when bit 0 of flags is set; returns this\n// Leaf: {w}\n// Retail: Fable.exe (TLC, VC7.1) @ 0x{a.upper()}, 30 bytes, thiscall `ret 4`; slot 0 of the class table 0x{v.upper()} (RTTI). Callees: ~CBaseClass 0x0099A2E0, operator delete 0x00BFE9BC.\n// Name: {' and '.join(d) if d else 'the RTTI record of the class table gives the class (no PDB has it)'}.\n"
    if a in C['H']: return h+C['H'][a]
    return h+f"// TU: VC7.1 emits it beside the class table, in a file whose code stores that table: the row 0x{q.upper()}, included below (Option S).\n#include \"../src/compiled/{ent[q]['Source']}\"\n"
for a in R:
    t=open('rebuild/src/compiled/'+ent[a]['Source'],encoding='latin-1',newline='').read().replace('\r',''); u=A['text'](a) if a in S4 else  B['text'](a); s='rebuild/src/compiled/'+ent[a]['Source']
    if a in D2:
        u=u.replace('CBase_0099a2e0::~CBase_0099a2e0 by tail call','CBaseClass::~CBaseClass by tail call').replace('jmp CBase_0099a2e0::~CBase_0099a2e0','jmp CBaseClass::~CBaseClass')
        assert 'CBase_0099a2e0::' not in u,a
        c=D2[a]; K.append(f'{a}\tBASEDTOR\tself\tself\thand_port\t??1{c}@@UAE@XZ\t{a}\t'); H+=[f'{a}\t??1{c}@@QAE@XZ\t??1{c}@@UAE@XZ\t{a}',f'{a}\t??1CBase_0099a2e0@@QAE@XZ\t{BC}\t0099a2e0']; n='V_BASE_NOVTABLE'
    elif a in S4:
        H+=[f'{a}\t?InitializeCBaseObject@ScriptResource@@QAEXXZ\t??0CBaseObject@@IAE@XZ\t0099a380',f'{a}\t??1ScriptResource@@QAE@XZ\t??1CScriptGameResourceObjectScriptedThingBase@@UAE@XZ\t007e74d0',f'{a}\t?ResourceVTable@@3QBEB\t??_7CScriptGameResourceObjectScriptedThingBase@@6B@\t0127094c']; n='V_RESOURCE_HEADER'
    else:
        c=re.search(r'struct (\w+) \{ void Dtor',t)[1]; w=C['own'](a)
        H.append(f'{a}\t?Dtor@{c}@@QAEXXZ\t{BC}\t0099a2e0'); w=''; n='V_BASE'
    if a in C['T'] and w:
        H+=[f'{a}\t?ScalarDeletingDestructor@{c}@@QAEPAXI@Z\t{w}\t{a}',f'{a}\t?Dtor@{c}@@QAEXXZ\t{BC}\t0099a2e0']; K.append(f'{a}\tBASEDTOR\tself\tself\thand_port\t{w}\t{a}\t'); n='V_THIN' if a not in C['H'] else 'V_CLASS_HEADER'
    d=''.join(x if x.endswith('\n') else x+'\n\\ No newline at end of file\n' for x in difflib.unified_diff(t.splitlines(1),u.splitlines(1),'a/'+s,'b/'+s)); p=f'{I}/p4/{a}.{n}.patch'; open(p,'w',encoding='latin-1',newline='').write(d); E.append(f'{a}\t{n}\t{p}')
for f,x in(('EDITS',E),('HAND',H),('KIT',K),('rows',['row']+R)): open(I+'/'+f+('.txt' if f=='rows' else '.tsv'),'w').write('\n'.join(x)+'\n')
open(I+'/MODEL.tsv','w').write('') if 0 else None; print(len(R),'rows',len(H)-1,'names')
