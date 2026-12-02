# GameCODA filter callees

Both GameCODA 2.10 archives identify the 235-byte CSalSwFilter::ProcessLP and the 269-byte ProcessEQ. Their release COFF bodies match the retail instructions after relocation masking. The same is true of the four-byte SalBufferBase::GetDesc accessor. SDK_CALLS.tsv records separate debug and release extents for all seven calls from the software voice update. Four other voice helpers contain genuine differences between the released SDK and Fable.

Both filter reconstructions now reproduce retail on VC7.1 RTM using the shared CSalSwFilter and CodaCaps headers. Each production object passed 2,496 individually linked scenarios covering coefficient selection, current and target state, partial fades, gain changes and clipping. Linking each fixture by itself leaves the tested method unresolved.

The physical fade callees still have incorrect legacy owner names at 00C6B8C0 and 00C6B7C0. The code uses the existing libpk/FtoL helper, which has an x87 matching path and a portable rounding twin. The stock purity checker assigns naked_asm to this helper path. Both reconstructions remain research. The full 1,330-byte voice update passes its production-linked fixtures in ../whole-voice. The owner corrections covering its other calls remain open.

The two fade owners were also reconstructed with the shared SDK types and strictly reproduce their native bodies and relocation operands. Each filter then passed all 2,496 scenarios again when linked to its real fade implementation. The fades remain research together with their existing callers and the older global binding.
