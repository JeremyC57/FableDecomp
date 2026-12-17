# rename_pilot.py LINES OUT_DIR : clang-rename (frozen MSVC-compat flags) v whole-word code replace, per owner row source and test
import sys,subprocess,os,re,shutil
sys.path.insert(0,'tools/decomp_pipeline/linux_lane/lane_tools/naming_batch')
import census_pairs as CP
ent=CP.catalog('.'); VC=os.environ['S']+'/wine/vc71rtm'
F=['--target=i686-pc-windows-msvc','-fms-extensions','-fms-compatibility','-fms-compatibility-version=13.10','-fdelayed-template-parsing','-Xclang','-fno-wchar','-D_USE_ANSI_CPP','-DFABLE_PORTABLE','-w','-isystem',VC+'/include','-I',os.path.abspath('rebuild/include')]
G=re.compile(r'^\?(\w+)@@3')
print('owner\tX\tP\tkind\tfile\tclang_rc\tclang_edits\tsed_edits\tsame\tresidual_code_refs')
D=sys.argv[2]; os.makedirs(D,exist_ok=True)
for l in open(sys.argv[1]).read().splitlines()[1:]:
    o,t,X,P,fam=l.split('\t')[:5]
    mx,mp=G.match(X),G.match(P)
    if not (mx and mp): print(o,X,P,'not_a_plain_global','-','-','-','-','-','-',sep='\t'); continue
    old,new=mx.group(1),mp.group(1); kv=ent[o]
    for kind,p in (('src','rebuild/src/compiled/'+kv['Source']),('test','rebuild/tests/'+kv.get('TestSource','-'))):
        if not os.path.isfile(p): continue
        txt=open(p,encoding='utf-8',errors='replace',newline='').read()
        if not re.search(r'\b%s\b'%old,txt):
            if kind=='src': print(o,X,P,kind,p,'-','-','-','-','token_absent',sep='\t')
            continue
        tmp=os.path.join(D,o+'_'+kind+'.cpp'); shutil.copy(p,tmp)
        r=subprocess.run(['clang-rename-18','-qualified-name='+old,'-new-name='+new,tmp,'--']+F+['-I',os.path.abspath(os.path.dirname(p))],capture_output=True)
        r.stdout=r.stdout.decode('utf-8','replace')
        out=r.stdout if r.returncode==0 else txt
        def sub(line):
            i=line.find('//'); code,com=(line[:i],line[i:]) if i>=0 else (line,'')
            return re.sub(r'\b%s\b'%old,new,code)+com
        sedtxt='\n'.join(sub(x) for x in txt.split('\n'))
        ce=sum(1 for a,b in zip(txt.split('\n'),out.split('\n')) if a!=b); se=sum(1 for a,b in zip(txt.split('\n'),sedtxt.split('\n')) if a!=b)
        resid=sum(1 for x in out.split('\n') if re.search(r'\b%s\b'%old,x.split('//')[0]))
        print(o,X,P,kind,p,r.returncode,ce,se,'y' if out==sedtxt else 'n',resid,sep='\t')
