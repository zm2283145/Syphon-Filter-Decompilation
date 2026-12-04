# LOSCalculateZ - retail SCUS_942.40 0x80077B48, 60 bytes; prototype 0x800774D4 (SIPHON.MAP).
# One of six contiguous LOSMath routines (0x80077874..0x80077BFC) that are all hand-written:
#
# Judged hand-written assembly: no frames, only t-registers, raw HI/LO reads for 20.12
# fixed-point products, GTE (cop2) LZC/SQR/GPF/RTPS sequences with hand-placed hazard
# nops, trapping add/sub/neg forms and an absolute 'j' inside a leaf - none of this is
# gcc 2.7.2 output. Matched as an assembly source file (user decision 2026-12-03 10:44).
# Register copies are written as addu rd, rs, $zero: the original assembler encoded move that way.
# SQRT is the PsyQ libgte square-root table (main data, 0x8010FDB8); LOSVectorNormal indexes
# it as SQRT+420 + 2*(n-64), exactly as the prototype does (prototype SQRT+420).
# Verified byte-exact at its retail address by tools/matching.py (asm_source, GNU as R3000).
# Integrator evidence review 2026-12-03 (calibrated over 620 C-matched SF1 MAIN functions; agents/_wip/integrator/asm/EVIDENCE.md):
# - trapping neg (sub t0,zero,t0 at 0x80077B4C) right after a redundant copy (addu t0,a1,zero) - gcc emits negu (0 trapping ops in 620);
# - leaf with t-registers only, v1 never written (0 of 620); GTE RTPS core (mtc2 VXY0/VZ0, RTPS, mfc2 SZ3).

	.set	noreorder
	.set	noat
	.text

# int LOSCalculateZ(int x /*a0*/, int y /*a1*/, int z /*a2*/)
# Transforms (x, -y, z) with the current GTE rotation/translation (RTPS) and returns SZ3.
	.globl	LOSCalculateZ
	.ent	LOSCalculateZ
LOSCalculateZ:
	addu	$t0, $a1, $zero
	neg	$t0, $t0
	sll	$t0, $t0, 16
	andi	$a0, $a0, 0xffff
	or	$t0, $t0, $a0		# VXY0 = (-y << 16) | x
	mtc2	$t0, $0
	mtc2	$a2, $1			# VZ0 = z
	nop
	nop
	c2	0x180001		# RTPS
	nop
	mfc2	$t0, $19		# SZ3
	nop
	jr	$ra
	addu	$v0, $t0, $zero
	.end	LOSCalculateZ
