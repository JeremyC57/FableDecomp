# combo.py ROW BASETEXT VARIANTS: BASETEXT holds the line `@@DEFS@@`; VARIANTS: one variant per line, macros separated by blanks; compiles each and compares the row's own function (bytes, references) and all copies
from lib import *
import neqx,struct,io,contextlib
import eqall2 as E
