# vt.py: build vt.pkl, the class-table index used by vq2.py. Read-only on the images and the repo; run once (about one light scan).
# Input: retail RTTI class tables (slot_name_check.tables), every ??_7 table of Ego_r.exe and FableWin.exe with the PDB public names
# of each slot (symmap_cache/pub_*.pkl, incremental-link thunks followed), the tracker (trk.pkl). Needs FABLE_EXE, EGO_R_EXE,
# FABLEWIN_EXE and S in the environment (". env.sh"). Output vt.pkl = (class of table, slots of table, donor tables, slot index, sharing, PDB sets).
exec(open('idx.py').read().split("print({k")[0])
import csv
T={k:(v.get('self_leaf') or '',v.get('status'),v.get('source')) for k,v in json.load(open(S+'/census/out/trk/real.json')).items()}
pickle.dump(T,open('trk.pkl','wb'))
h=lambda a:'%08x'%a
sys.path.insert(0,W+'/tools/decomp_pipeline/linux_lane/lane_tools/link_first/coordinator'); os.chdir(W)
import slot_name_check as sc, naming_status as NS
ps=NS.pdb_sets()
vt,fn=sc.tables(os.environ['FABLE_EXE'])
os.chdir(N)
donors={}
for tag,exe,pk in (('E',os.environ['EGO_R_EXE'],'pub_EGO_R.pkl'),('W',os.environ['FABLEWIN_EXE'],'pub_FABLEWIN.pkl')):
    pub=pickle.load(open(S+'/symmap_cache/'+pk,'rb'))[0]; im=mb.Img(exe)
    def u(v):
        for lo,n,d,nm in im.secs:
            if lo<=v<lo+len(d)-3: return struct.unpack_from('<I',d,v-lo)[0]
        return 0
    names=lambda t:[x for x,_ in pub.get(t,[])]
    D={}
    for va,ns in pub.items():
        for n,_ in ns:
            if n.startswith('??_7'):
                l=[];k=0
                while k<400:
                    if k and any(x.startswith('??_') for x in names(va+4*k)): break
                    t=u(va+4*k)
                    if not (im.tlo<=t<im.thi): break
                    c=im.code(t,5); nn=names(t)
                    if not nn and c and c[0]==0xe9: nn=names(t+5+struct.unpack('<i',c[1:])[0])
                    l.append(nn);k+=1
                D[n]=l
    donors[tag]=D
at=collections.defaultdict(list); share=collections.defaultdict(set)
for a,l in fn.items():
    for k,f in enumerate(l): at[f].append((a,k)); share[k,f].add(a)
pickle.dump((vt,fn,donors,dict(at),dict(share),ps),open('vt.pkl','wb'))
print({k:len(v) for k,v in donors.items()},len(vt))
