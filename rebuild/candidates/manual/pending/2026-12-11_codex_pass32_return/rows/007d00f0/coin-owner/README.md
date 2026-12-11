# CTCTavernGameCoinBase::AddNewCoin at 008EFA00

The retail caller at 007D0458 passes the address of a three-float position. Ego_r 009153A0 and FableWin 02AEBAB0 both name the parameter `const C3DVector&`. FableWin AddNewCoin+2E6 calls `C2DVector::operator=(const C3DVector&)` at 0204F540 to set the held coin’s two-dimensional board position. The third input coordinate is present and the assignment only reads X and Y.

The corrected owner uses the existing C2DVector and C3DVector headers. Its primary has the same 250 bytes and all eight original physical operands. Both existing compiled callers use the 3D name. Rebuilding them reproduced all 22 and six emitted code symbols, respectively, and each retail call resolves to 008EFA00. The corrected owner also emits an unreferenced 17-byte copy of the assignment operator with no relocations. It has no independently established retail address and must stay unregistered.

The corrected packet already lists 008EFA00 as a T3 self/caller signature split. The staged patch replaces the 2D self spelling. Preserve the existing 3D caller binding to 008EFA00. This patch covers the companion owner. The assigned FrameUpdate at 007D00F0 remains open.

From the pass32 directory, use the configured 3077 environment and run `PYTHONPATH=. python rows/007d00f0/coin-owner/reproduce.py` to replay the patch and regenerate both tables.
