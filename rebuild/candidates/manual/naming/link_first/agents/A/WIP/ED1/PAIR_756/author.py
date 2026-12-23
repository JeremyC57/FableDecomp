"""author.py : after doc.py: self lines, labels, descriptive lines and README parts for 007560c0 / 007563e0 / 00756d00; HAND lines of class table slots from RS6"""
import os,re,csv
K=os.environ['KEEP']+'/CALLS_1/'; rd=lambda p:open(p,errors='replace').read(); w=lambda p,s:open(p,'w').write(s)
T='?clear@?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@U?$pair@JJ@std@@@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@U?$pair@JJ@std@@@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@U?$pair@JJ@std@@@std@@@3@@std@@QAEXXZ'
M='?clear@?$map@VCCharString@@U?$pair@JJ@std@@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@U?$pair@JJ@std@@@std@@@3@@std@@QAEXXZ'
def add(f,ls):
    s=rd(K+f).rstrip('\n').split('\n'); s+=[l for l in ls if l not in s]; w(K+f,'\n'.join(s)+'\n')
add('E1_CALLS_1.tsv',['007560c0\tED1\tself\tself\thand_port\t%s\t007560c0\t'%T,'007563e0\tED1\tself\tself\thand_port\t%s\t007563e0\t'%M])
add('LABELS.tsv',['007560c0\tstd::_Rb_tree::clear\tdescriptive (STLport instance): callee 0x00755E80','007563e0\tstd::map::clear\tdescriptive (STLport instance): callee 0x00755E80, caller 0x00756D00'])
mf={}
for l in open('rebuild/manifest/functions.tsv',errors='replace'):
    q=l.split('\t')
    if q[0] in('007560c0','007563e0'): mf[q[0]]=(q[1],q[2])
add('MANIFEST_RELABEL.tsv',['007560c0\tstd::_Rb_tree\tclear\t%s\t%s'%mf['007560c0'],'007563e0\tstd::map\tclear\t%s\t%s'%mf['007563e0']])
w(K+'DESCRIPTIVE.tsv','action\taddress\tsymbol\tbasis\tnote\n'
 'replace\t007560c0\t%s\tone-source:callee-tree\t_Rb_tree::clear over the landed _M_erase 0x00755E80. Two 51-byte bodies over that callee: VC7.1 writes the called function first, so this lower one is the tree\'s and 0x007563E0 the container\'s. No PDB set lists this STLport instance; was:%s\n'%(T,M)+
 'replace\t007563e0\t%s\tone-source:callee-tree\tmap::clear over the landed _M_erase 0x00755E80, the higher of the two bodies (0x007560C0 is the tree\'s). CPersistContext::TransferMap 0x00756D00 calls it for map.clear(). No PDB set lists this STLport instance; was:%s\n'%(M,T))
s=rd(K+'README_draft.md')
if '0x007560C0 and 0x007563E0' not in s.split('## Per line')[0]:
    s=s.replace('## Per line',"**Three rows more (from account B's plan O2_CLEARA).** 0x007560C0 and 0x007563E0 are the two clear() bodies of `map<CCharString, pair<long, long> >`. VC7.1 writes a called function before its caller, so the lower one is `_Rb_tree::clear` and the higher one `map::clear`; the landed names stood the other way round. Fable.exe calls only 0x007563E0, from 0x00756D00 (CPersistContext::TransferMap); that row declares `map::clear` out of line now. The two names stay descriptive (DESCRIPTIVE.tsv).\n\n## Per line",1)
s=re.sub(r'\*\*Change\.\*\* \d+ rows',"**Change.** 73 rows",s); w(K+'README_draft.md',s)
h=rd(K+'HAND.tsv').rstrip('\n').split('\n')
for r in ('004ab210','0064dd4d'):
    for l in rd(os.environ['L']+'/hand_rs6_C1.tsv').split('\n'):
        if l.startswith(r) and l not in h: h.append(l)
w(K+'HAND.tsv','\n'.join(h)+'\n'); print(len(h)-1,'hand lines')
