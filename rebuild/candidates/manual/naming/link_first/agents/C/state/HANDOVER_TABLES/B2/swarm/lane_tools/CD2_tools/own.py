"""own.py: own(path): the path, or an error when it leads outside this lane with all links resolved (C, 2026-12-27)"""
import os,sys
R=os.path.realpath('SCRATCH/lanes/CD2')+os.sep
def own(p):
    if not (os.path.realpath(p)+os.sep).startswith(R) or os.path.realpath(p)+os.sep==R: sys.exit('STOP: %s leads to %s, outside the lane'%(p,os.path.realpath(p)))
    return p
