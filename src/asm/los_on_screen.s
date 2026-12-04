# LOSOnScreen - retail SCUS_942.40 0x80077B84, 120 bytes; prototype 0x80077510 (SIPHON.MAP).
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
# - 5 trapping sub/add (0x80077BB0, 0x80077BD8, 0x80077BDC, 0x80077BE8, 0x80077BEC) - 0 of 620 C functions;
# - leaf with t-registers only, v1 never written (0 of 620); GTE RTPS with hand-placed hazard nops.

	.set	noreorder
	.set	noat
	.text

# int LOSOnScreen(int maxz /*a0*/, int maxx /*a1*/)
# Projects the origin with the current GTE matrix: returns 0 when SZ3 <= 0, SZ3 > maxz or
# |SX2| >= maxx, otherwise SZ3 * 3 / 4.
	.globl	LOSOnScreen
	.ent	LOSOnScreen
LOSOnScreen:
	mtc2	$zero, $0		# V0 = (0, 0, 0)
	mtc2	$zero, $1
	nop
	nop
	c2	0x180001		# RTPS
	nop
	mfc2	$t1, $19		# SZ3
	nop
	addu	$t3, $t1, $zero
	blez	$t1, 7f
	addu	$v0, $zero, $zero
	sub	$t1, $t1, $a0
	bgtz	$t1, 7f
	addu	$v0, $zero, $zero
	mfc2	$t1, $14		# SXY2
	nop
	andi	$t2, $t1, 0xffff
	sll	$t2, $t2, 16
	sra	$t2, $t2, 16		# SX2
	bgez	$t2, 8f
	nop
	neg	$t2, $t2
8:	sub	$t2, $t2, $a1
	bgez	$t2, 7f
	addu	$v0, $zero, $zero
	add	$v0, $t3, $t3
	add	$v0, $v0, $t3
	srl	$v0, $v0, 2
7:	jr	$ra
	nop
	.end	LOSOnScreen
