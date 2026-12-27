import re
L='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB4/'
H={}
for l in open(L+'r/mapt.txt'):
    q=l.split(); 
    m=re.match(r'([0-9a-f]{8}) \S+ ([0-9a-f]{8}) .*?\| ([0-9a-f]{8}) ',l)
    if m: H[m[2]]=('t',m[1],m[3]); H.setdefault(m[3],('b',m[2],m[1]))
H['0043019f']=('t','00430345','00430022')
for k in '12':
    T=set(x for f in('egor_pdb_names.tsv','fablewin_pdb_names.tsv','egod_carved_names.tsv') for l in open('/home/user/FableDecomp/ghidra_out/'+f,errors='replace') for x in l.rstrip('\n').split('\t'))
    o=["B=\"the PDB builds use another STL, so no PDB lists STLport's tree; \"","C='one-source:caller-binding'","D={"]
    for l in open(L+f'in/C_MAPCTOR_{k}/names.txt'):
        a,n=l.rstrip('\n').split('=',1)
        if n in T: continue
        s=open(L+f'in/C_MAPCTOR_{k}/src/{a}.cpp').read(); c=re.search(r'//.*? of (.*?): _Rb_tree',s)[1]; kd,x,y=H[a]
        o.append(f"'{a}':(C,B+\"STLport 4.6 _tree.h; "+(f"called by the default constructor 0x{x.upper()} of {c}, which FableWin.pdb names" if kd=='t' else f"called by the tree constructor 0x{x.upper()} of {c}")+(", and by multimap<CCharString, long> 0x0045433F" if a=='0043019f' else '')+"\"),")
    o.append('}'); open(L+f'in/C_MAPCTOR_{k}/desc.py','w').write('\n'.join(o)+'\n'); exec('\n'.join(o)); print(k,len(D))
