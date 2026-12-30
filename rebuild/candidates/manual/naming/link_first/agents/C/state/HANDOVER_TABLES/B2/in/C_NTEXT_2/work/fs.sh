. ./env.sh; python3 - $1 <<'P'
import sys; L='SCRATCH/lanes/CD2/'; sys.path[:0]=[L+'tree/tools/decomp_pipeline/linux_lane/lane_tools/naming_batch',L+'tree/tools/decomp_pipeline/linux_lane/lane_tools/coordinator']
import decl_check as DC
r=sys.argv[1]; nm=dict(l.rstrip('\n').split('\t') for l in open(L+'nt2/names.tsv'))[r]
s,y=DC.read(L+f'nt2/obj/n/{r}.obj'); K=DC._key(s); i=[K[q] for q in K if q[2]==nm][0]; print(bytes(s[i]['raw'])[:7].hex())
P
