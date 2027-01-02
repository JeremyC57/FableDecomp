"""grid.py : which of the forms that differ from the debug code are needed: bank_index, texture_index / morph_id, and the morph taken from the cache at the three uses"""
import itertools,sys; from sw import run,ALL; from pdbtext import HEAD,body
S=ALL+['CGRAPHICINFO_GETBANK_PRIVATE','STLP_DESTROY_FASTCALL']
for ti,bi,im,cr,cg in itertools.product((0,1,2,3),(0,1),(0,1),(0,1),(0,1)): print('texture_index/morph_id %s bank_index %d near %d render %d map %d |'%(('none','both','texture_index','morph_id')[ti],bi,im,cr,cg),run(S,'gr',HEAD+body(bl=1,rh=2,ti=ti,bi=bi,im=im,cr=cr,cg=cg)),flush=True)
