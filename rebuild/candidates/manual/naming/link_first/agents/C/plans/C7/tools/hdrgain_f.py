import sys,os
from base import *
_c=os.getcwd(); os.chdir(W); sys.path[:0]=[W+'/tools/decomp_pipeline',W+'/tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit']
import hdr_gate as G
os.chdir(_c)
def gain(a,t):
    """landing-gate header warnings that text t of row a has and the landed text has not"""
    q='rebuild/src/compiled/'+ent[a]['Source'].replace('\\','/'); m=ent[a].get('Module',''); return G.warnings(t,q,m)-G.warnings(open(W+'/'+q,encoding='latin1').read(),q,m)
