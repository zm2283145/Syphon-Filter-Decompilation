# LOSMathFIX_VectorCrossProduct - retail SCUS_942.40 0x800778FC, 248 bytes; prototype 0x80077288 (SIPHON.MAP).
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
# - leaf using only t0-t2 with v0/v1 never written (0 of 620 C functions);
# - six copies of the same hand macro (mult; mfhi into the source register; mflo; sll 20; srl 12; addu) - gcc 2.7.2 lowers a 64-bit >>12 to paired mfhi/mflo + srl/sll/or + a dead sra (C experiment on the sibling DotProduct).

	.set	noreorder
	.set	noat
	.text

# int LOSMathFIX_VectorCrossProduct(int *a /*a0*/, int *b /*a1*/, int *out /*a2*/)
# out = a x b in 20.12 fixed point; returns 0.
	.globl	LOSMathFIX_VectorCrossProduct
	.ent	LOSMathFIX_VectorCrossProduct
LOSMathFIX_VectorCrossProduct:
	lw	$t0, 4($a0)		# out.x = a.y*b.z - a.z*b.y
	lw	$t1, 8($a1)
	nop
	mult	$t0, $t1
	mfhi	$t0
	mflo	$t1
	sll	$t0, $t0, 20
	srl	$t1, $t1, 12
	addu	$t0, $t0, $t1
	lw	$t2, 8($a0)
	lw	$t1, 4($a1)
	nop
	mult	$t2, $t1
	mfhi	$t2
	mflo	$t1
	sll	$t2, $t2, 20
	srl	$t1, $t1, 12
	addu	$t2, $t2, $t1
	subu	$t0, $t0, $t2
	sw	$t0, 0($a2)
	lw	$t0, 8($a0)		# out.y = a.z*b.x - a.x*b.z
	lw	$t1, 0($a1)
	nop
	mult	$t0, $t1
	mfhi	$t0
	mflo	$t1
	sll	$t0, $t0, 20
	srl	$t1, $t1, 12
	addu	$t0, $t0, $t1
	lw	$t2, 0($a0)
	lw	$t1, 8($a1)
	nop
	mult	$t2, $t1
	mfhi	$t2
	mflo	$t1
	sll	$t2, $t2, 20
	srl	$t1, $t1, 12
	addu	$t2, $t2, $t1
	subu	$t0, $t0, $t2
	sw	$t0, 4($a2)
	lw	$t0, 0($a0)		# out.z = a.x*b.y - a.y*b.x
	lw	$t1, 4($a1)
	nop
	mult	$t0, $t1
	mfhi	$t0
	mflo	$t1
	sll	$t0, $t0, 20
	srl	$t1, $t1, 12
	addu	$t0, $t0, $t1
	lw	$t2, 4($a0)
	lw	$t1, 0($a1)
	nop
	mult	$t2, $t1
	mfhi	$t2
	mflo	$t1
	sll	$t2, $t2, 20
	srl	$t1, $t1, 12
	addu	$t2, $t2, $t1
	subu	$t0, $t0, $t2
	sw	$t0, 8($a2)
	jr	$ra
	addu	$v0, $zero, $zero
	.end	LOSMathFIX_VectorCrossProduct
