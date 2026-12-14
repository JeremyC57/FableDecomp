# CActionInputControl.h

00446ef0 and 00446720 each need EControllerType and EMouseButtonControl.
Both use identical controller values and agree on the shared mouse values.
The merged header uses the complete mouse list when GetActionName is
enabled and preserves the older control scheme and redefiner paths otherwise.
The Xbox stick values are needed with the scheme. The redefiner needs KB_ESC.

All eight combinations compiled with 13.10.3077. INPUT_CHECKS.tsv records
the size and enum checks. The default size remains 28 bytes. Both production
and test pairs were recompiled in the merged include tree.
