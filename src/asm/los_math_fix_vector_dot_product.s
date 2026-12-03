# LOSMathFIX_VectorDotProduct - retail SCUS_942.40 0x80077874, 136 bytes; prototype 0x80077200 (SIPHON.MAP).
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

	.set	noreorder
	.set	noat
	.text

# int LOSMathFIX_VectorDotProduct(int *a /*a0*/, int *b /*a1*/, int *out /*a2*/)
# *out = sum over x,y,z of (a[i] * b[i]) >> 12 (64-bit product, 20.12); returns 0.
	.globl	LOSMathFIX_VectorDotProduct
	.ent	LOSMathFIX_VectorDotProduct
LOSMathFIX_VectorDotProduct:
	addu	$t2, $zero, $zero	# sum = 0
	lw	$t0, 0($a0)
	lw	$t1, 0($a1)
	nop
	mult	$t0, $t1		# x
	mfhi	$t0
	mflo	$t1
	sll	$t0, $t0, 20
	srl	$t1, $t1, 12
	addu	$t0, $t0, $t1
	addu	$t2, $t2, $t0
	lw	$t0, 4($a0)
	lw	$t1, 4($a1)
	nop
	mult	$t0, $t1		# y
	mfhi	$t0
	mflo	$t1
	sll	$t0, $t0, 20
	srl	$t1, $t1, 12
	addu	$t0, $t0, $t1
	addu	$t2, $t2, $t0
	lw	$t0, 8($a0)
	lw	$t1, 8($a1)
	nop
	mult	$t0, $t1		# z
	mfhi	$t0
	mflo	$t1
	sll	$t0, $t0, 20
	srl	$t1, $t1, 12
	addu	$t0, $t0, $t1
	addu	$t2, $t2, $t0
	sw	$t2, 0($a2)
	jr	$ra
	addu	$v0, $zero, $zero
	.end	LOSMathFIX_VectorDotProduct
