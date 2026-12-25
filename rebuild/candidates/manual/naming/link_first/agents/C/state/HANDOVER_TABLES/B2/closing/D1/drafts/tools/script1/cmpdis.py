"""dis.py OUT ROW: own function of the trial object beside Fable.exe, mnemonics, first differences (unified)"""
import sys,difflib; O_,R_=sys.argv[1:3]; sys.argv=['x','c']
exec(open('SDIR/lanes/CB3/d1/leaf.py').read().split("V=S+'/lanes")[0]); import capstone
P=S+'/lanes/CB3/script1/'; lf=re.search(r'^// Leaf: *(\S+)',open(P+f'src/{R_}.cpp').read(),re.M)[1]; sy,SC=load(P+f'try/{O_}/n/{R_}.obj'); y=[z for z in filter(None,sy) if z[0]==lf and z[2]>0][0]; code,R,_,_=SC[y[2]]; rel={a:n for a,n,_ in R}
md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32); A=int(R_,16); N=len(b_(A,4)) and next(int(l.split('\t')[2]) for f in('auto','manual') for l in open(H+f'rebuild/oracles/{f}-re-candidates.tsv') if l.startswith(R_+'\t'))
def f(c,base,rl):
    o=[]
    for i in md.disasm(c,base):
        t=i.op_str
        if i.mnemonic=='call' and 'dword' not in t:
            q=rl.get(i.address-base+1) if rl else (sorted(names[int(t,16)])[:1] or [t])[0]; t=re.sub(r'@@.*','',str(q))[:60]
        elif i.mnemonic[0]=='j': t=''
        else: t=re.sub(r'0x[01][0-9a-f]{6,7}','X',t); t=re.sub(r'(\b0\b|dword ptr \[0\])','0',t)
        o.append(i.mnemonic+' '+t)
    return o
print('\n'.join(list(difflib.unified_diff(f(b_(A,N),A,None),f(code,A,rel),'retail','ours',lineterm='',n=1))[:70]))
