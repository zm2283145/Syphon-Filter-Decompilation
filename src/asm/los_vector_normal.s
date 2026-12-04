# LOSVectorNormal - retail SCUS_942.40 0x80077A18, 304 bytes; prototype 0x800773A4 (SIPHON.MAP).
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
# - 10 trapping add/addi/sub/neg (e.g. sub at 0x80077A64, add at 0x80077AA0, addi at 0x80077ACC) - gcc emits addu/addiu/subu only (0 of 620);
# - $at used as a data register: addiu at,zero,-2 / and v1,v1,at (0x80077AB8) - 0 of 620;
# - 19 GTE operations (LZC/SQR/GPF) with hand-placed hazard nops, no frame, t0-t6 temps.

	.set	noreorder
	.set	noat
	.text

# int LOSVectorNormal(int *v /*a0*/, int *out /*a1*/)
# Normalises v to 4.12 with the GTE: scales v into 18 significant bits (LZC on |x|||y|||z|),
# squares it (SQR), takes 1/sqrt from the libgte SQRT table indexed by the normalised
# square (LZC again), multiplies back (GPF) and shifts. Returns |v|^2 of the scaled vector.
	.globl	LOSVectorNormal
	.ent	LOSVectorNormal
LOSVectorNormal:
	lw	$t0, 0($a0)
	lw	$t1, 4($a0)
	lw	$t2, 8($a0)
	bgez	$t0, 1f
	addu	$t3, $t0, $zero
	neg	$t3, $t0
1:	bgez	$t1, 2f
	addu	$t4, $t1, $zero
	neg	$t4, $t1
2:	bgez	$t2, 3f
	addu	$t5, $t2, $zero
	neg	$t5, $t2
3:	or	$t3, $t3, $t4
	or	$t3, $t3, $t5
	mtc2	$t3, $30		# LZCS = |x|||y|||z|
	nop
	nop
	mfc2	$t3, $31		# LZCR: leading zeros
	addiu	$t4, $zero, 18
	sub	$t4, $t4, $t3		# shift = 18 - lzc
	blez	$t4, 4f
	nop
	srav	$t0, $t0, $t4
	srav	$t1, $t1, $t4
	srav	$t2, $t2, $t4
4:	mtc2	$t0, $9			# IR1..IR3 = scaled vector
	mtc2	$t1, $10
	mtc2	$t2, $11
	nop
	nop
	c2	0x0a00428		# SQR (sf=0): MAC1..3 = IR^2
	mfc2	$t3, $25
	mfc2	$t4, $26
	mfc2	$t5, $27
	add	$t3, $t3, $t4
	add	$v0, $t3, $t5		# v0 = x^2 + y^2 + z^2
	mtc2	$v0, $30
	nop
	nop
	mfc2	$v1, $31		# LZCR of the square
	addiu	$at, $zero, -2
	and	$v1, $v1, $at		# even shift
	addiu	$t6, $zero, 31
	sub	$t6, $t6, $v1
	sra	$t6, $t6, 1		# final shift = (31 - lzc) / 2
	addi	$t3, $v1, -24
	bltz	$t3, 5f
	nop
	j	6f
	sllv	$t4, $v0, $t3
5:	addiu	$t3, $zero, 24
	sub	$t3, $t3, $v1
	srav	$t4, $v0, $t3
6:	addi	$t4, $t4, -64		# table index (64..255 -> 0..191)
	sll	$t4, $t4, 1
	lui	$at, %hi(SQRT+420)
	addu	$at, $at, $t4
	lh	$t5, %lo(SQRT+420)($at)
	nop
	mtc2	$t5, $8			# IR0 = 1/sqrt factor
	mtc2	$t0, $9
	mtc2	$t1, $10
	mtc2	$t2, $11
	nop
	nop
	c2	0x190003d		# GPF (sf=0): MAC = IR0 * IR
	mfc2	$t0, $25
	mfc2	$t1, $26
	mfc2	$t2, $27
	srav	$t0, $t0, $t6
	srav	$t1, $t1, $t6
	srav	$t2, $t2, $t6
	sw	$t0, 0($a1)
	sw	$t1, 4($a1)
	jr	$ra
	sw	$t2, 8($a1)
	.end	LOSVectorNormal
