#!/usr/bin/env python3
"""syms.py OBJ [substr] : defined / undefined external symbols of a COFF object (section, selection)"""
import sys, os
sys.path.insert(0, os.path.join(os.environ['W'], 'tools/decomp_pipeline/linux_lane/lane_tools/coordinator'))
from objeq_rename import coff
o = coff(sys.argv[1]); flt = sys.argv[2] if len(sys.argv) > 2 else ''
print(type(o), list(o.keys())[:10] if isinstance(o, dict) else '')
