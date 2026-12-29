import sys,os,glob,re,collections
O,D,part,of,listed=sys.argv[1],sys.argv[2],int(sys.argv[3]),int(sys.argv[4]),sys.argv[5]=='1'; r=O+'/t'; os.chdir(r)
sys.path.insert(0,'tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit'); import harmless_copy as H
SYM='??_GCMemoryDataInputStream@@UAEPAXI@Z'; sha='01ce069deea023d405108990774195e2c60b8b84'
if listed: H.slot_list=lambda root:[['0123675c','0','00485420',SYM,'00993b50',sha,'x']]
ord_=H.Order(r); C=collections.Counter()
for i,a in enumerate(open(D+'/rows.txt').read().split()):
    if i%of!=part: continue
    t=open(ord_.root+'/rebuild/src/compiled/'+ord_.src[a],errors='replace').read(); leaf=re.search(r'^// Leaf: (\S+)',t,re.M)
    leaf=leaf[1] if leaf else [l.split('\t')[1] for l in open('rebuild/oracles/self_symbols.tsv') if l.startswith(a)][0]
    x=H.check(D,a,'00485420',SYM,O+'/obj/%s.obj'%a,H.pk_all(r,O+'/obj/%s.obj'%a,a,leaf),O+'/obj/00485420.obj',r,ord_); C[x or 'ACCEPTED']+=1
    if x and listed: print(a,x[:300])
print(part,{k[:170]:v for k,v in C.items()})
