# catalog modules / flags, manifest names, labels, descriptive lines of B_DSHOW_2, from the leaves of k_d4/src and HEAD's tables (run in w2)
import re,os,subprocess,sys
S='/opt/fable_lane/p9_b4/'; W=sys.argv[1]; rows=open(S+'k10/rows_d4.txt').read().split()
ps=open(W+'/rebuild/build_candidates.ps1',encoding='utf-8-sig').read(); man={l.split('\t')[0]:l.split('\t') for l in open(W+'/rebuild/manifest/functions.tsv',encoding='utf-8')}
EH='00ca48a0 00ca48c0 00ca53c0 00ca53f0 00ca5510 00ca4f40 00ca71e0 00ca7310 00ca7340 00ca73d0 00caaf90 00cab750 00cabc60 00ca6170 00ca6180 00ca6190 00caa720 00caa730 00caa740 00caa770'.split()
tab={}
for l in open('/opt/fable_lane/sr/sheets/DSHOW_MODEL/tables.tsv'):
    q=l.split('\t'); tab.setdefault(q[3],(q[0],q[2])) if q[0]!='table' else 0
tab.update({'00a3bd00':('0129d04c','0'),'00ca71e0':('012bf408','3'),'00ca53c0':('012bf3c0','0'),'00ca53f0':('012bf3c0','1'),'00ca5510':('012bf3c0','2'),'00ca8ec0':('012bf388','5'),'00ca8e70':('012bf3ac','3')})
C=[];M=[];L=[];D=[]
for a in rows:
    t=open(S+'k_d4/src/%s.cpp'%a).read(); leaf=re.search(r'^// Leaf: (\S+)',t,re.M)[1]
    m=re.match(r'\?\?_G(\w+)@@',leaf) or re.match(r'\?\?[01](\w+)@@',leaf) or re.match(r'\?\w+@(\w+)@@',leaf); c=m[1]
    n="`scalar deleting destructor'" if leaf.startswith('??_G') else '~'+c if leaf.startswith('??1') else c if leaf.startswith('??0') else re.match(r'\?(\w+)@',leaf)[1]
    i=ps.index("Address = '%s'"%a); b=ps[i:ps.index('    }',i)]; f=dict(re.findall(r"(\w+) = '([^']*)'",b))
    if f['Module']!=c: C.append((a,'Module',f['Module'],c))
    if a in EH: assert '/EHsc' not in f.get('CompilerFlags',''),a; C.append((a,'CompilerFlags',f.get('CompilerFlags','-'),'/O2 /Oy /W3 /EHsc'))
    q=man.get(a); n,c=(q[1],q[2]) if q and '@@W' in leaf else (n,c)   # adjustor thunks keep their manifest lines
    ev='DirectShow BaseClasses (dxsdk-sum2004)'+('; slot %s of the class table 0x%s'%(tab[a][1],tab[a][0].upper()) if a in tab else '; vendor-proof line of the row' if 'Vendor-proof' in t else '')
    if q and (q[1]!=n or q[2]!=c): M.append((a,c,n,q[1],q[2])); L.append((a,c+'::'+n,ev))
    elif not q: print('not in manifest',a)
    D.append((a,leaf,ev))
w=lambda f,h,R: open(S+'k_d4/'+f,'w').write(h+'\n'+''.join('\t'.join(x)+'\n' for x in R))
w('CATALOG_EDITS.tsv','address\tfield\told\tnew',C); w('MANIFEST_RELABEL.tsv','address\tmodule\tname\tmanifest_name_now\tmanifest_module_now',M); w('LABELS.tsv','address\tname\tevidence',L); w('NAMES.tsv','address\tleaf\tevidence',D); print(len(C),len(M),len(L))
