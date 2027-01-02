"""mkdiff.py : DIFFCOPY_REF.tsv of the 13 copies in the nine changed rows and of the two in the object of the thin row 0x00676AD0, the proof that nothing in each object refers to its copy, and the table for the decision lines (numbers from emu/*.txt)"""
import os,re,sys,subprocess; sys.argv=['x','x','x']; from lib7 import funcs; W=os.environ['W'].rstrip('/')+'/'; K=os.environ['L']+'/kit_C_USED_4/'; H=W+'tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit/harmless_copy.py'
E='W4ETutorialCategory@@'; T={'long':('00431102','J'),'float':('00431061','M'),'bool':('0043314a','_N'),'category':('00452045',E)}
R='0074c5f0 0077ce00 007b1f10 007d0a40 00676ad0'.split(),'0077ce00 007b1f10 007d0070 007d0a40 00676ad0'.split(),'006773f0 006bc290 0077ce00 007b5740 007b7d20 007e81b0'.split(),['006773f0']
ref=['home\trow\tsymbol\treason']; tab=['home\trow\ttype\tcopy bytes\truns\tdifferent\tblocks home\tblocks copy\treads of the zero value\tmistakes found\tnot found\tplaces that refer to the copy\tsha1']; pairs=[]
for (t,(h,c)),rows in zip(T.items(),R):
    s='??$Transfer@%s@CPersistContext@@QAEXAA%s@Z'%(c,c)
    for a in rows:
        if a=='006773f0': continue   # kit C_USED_4B
        o=K+'o/%s.obj'%('00676be0' if a=='00676ad0' else a); F=funcs(o); use=sum(n==s for k in F for _,_,n in F[k][2]); x=subprocess.run(['objdump','-r',o],capture_output=True,text=True).stdout; use2=sum(l.split()[-1]==s for l in x.split('\n') if l.split())
        sha=subprocess.run(['python3',H,'hash',s,o],cwd=W,capture_output=True,text=True).stdout.split()[-1]; L=open(K+'emu/%s.txt'%a).read() if os.path.exists(K+'emu/%s.txt'%a) else ''; L=L[L.find('== Transfer<%s>'%t):] if '== Transfer<%s>'%t in L else ''; L=L[:L.find('mistakes found')+40]
        g=lambda p:(re.search(p,L) or [0,'?'])[1]
        tab.append('\t'.join([h,a,t,str(len(F[s][1])),g(r'different results: \d+ of (\d+)'),g(r'different results: (\d+) of'),g(r'home (\d+/\d+), copy'),g(r', copy (\d+/\d+)'),g(r'in all runs: (\d+)'),g(r'mistakes found (\d+ / \d+)'),'; '.join(' '.join(m.split()) for m in re.findall(r'mistake at (\+\w+ .*?)  the word.*NOT FOUND',L)),'%d'%(use+use2),sha]))
        ref.append('\t'.join([h,a,s,"the copy leaves out the store of 0 into the traits object, which nothing reads, because the body of the reader is in sight; nothing in the object refers to the copy. Cures tried: README"])); pairs.append(h+':'+a)
open(K+'extra/DIFFCOPY_REF.tsv','w').write('\n'.join(ref)+'\n'); open(K+'log/copies.tsv','w').write('\n'.join(tab)+'\n'); open(K+'log/pairs.txt','w').write(' '.join(pairs)+'\n'); print('\n'.join(tab))
# the proof lines for DIFFCOPY_OK.txt, as measured; the decision is not in them
LO={l.strip().lower():i+1 for i,l in enumerate(open(W+'rebuild/oracles/link_order.txt'))}; HB={'long':65,'float':70,'bool':67,'category':65}; RD={'long':'0x0040FE60','float':'0x0040EFB0','bool':'0x00403EB0','category':'0x0040FEF0'}; out=[]
for l in tab[1:]:
    h,a,t,n,runs,df,bh,bc,rz,mf,nf,use,sha=l.split('\t'); assert df=='0' and use=='0' and rz=='0' and nf.startswith('+'),l; x,c=T[t][0],T[t][1]
    out.append('- home 0x%s ??$Transfer@%s@CPersistContext@@QAEXAA%s@Z (%d bytes, link_order.txt line %d); copy in 0x%s (%s%s bytes, line %d). Same behaviour: %s runs, blocks run in home and copy %s %s, mistakes found %s. Copy sha1 %s. Not found, and why it changes nothing: %s: the address goes to the reader %s as its this, which the first instruction of the reader overwrites.'%(h.upper(),c,c,HB[t],LO[h],a.upper(),'the object is that of 0x00676BE0, whose copy was accepted in C_USED_1; ' if a=='00676ad0' else '',n,LO['00676be0' if a=='00676ad0' else a],runs,bh,bc,mf,sha,nf,RD[t]))
open(K+'log/DIFFCOPY_proof_lines.txt','w').write('\n'.join(out)+'\n'); print(len(out),'proof lines')
# DIFFCOPY_OK.txt : these lines with the decision of account A
head='Fifteen copies that nothing in their objects refers to; thirteen in nine rows, two in the object of the thin row 0x00676AD0. Decision: account A, 2027-01-02, under the owner\'s rule of 2026-12-23 (EXTRA_RULES, harmless copies); evidence in the log, 87d343e159. Program and output: logs/control/emu_transfer.py, logs/emu/<row>.txt.'
open(K+'harm/DIFFCOPY_OK.txt','w').write(head+'\n'+''.join(l+' Decision: account A, 2027-01-02.\n' for l in out)); open(K+'harm/DIFFCOPY_REF.tsv','w').write('\n'.join(ref)+'\n')
