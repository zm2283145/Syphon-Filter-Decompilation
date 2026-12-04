# GTEMath_VectorNormal - retail SCUS_942.40 0x800C720C, 304 bytes (SIPHON.MAP name GTEMath_VectorNormal)
#
# Ported from the Syphon Filter 3 match (gte_math_vector_normal.s); SF1 differs only in the libgte SQRT table address (SQRT+420 = 0x8010FF5C).
# Judged hand-written assembly: leaf GTE routine without a frame: raw cop2 commands with pipeline nops, branch-delay sign handling; gcc 2.7.2 cannot emit cop2 code and never lays frames out this way.
# SF1 evidence (agents/_wip/integrator/asm/evid_sf1.py, calibrated over the C-matched SF1 functions): trap=10@0x800C7220,0x800C722C,0x800C7238,0x800C7258|at_arith=1@0x800C72AC|bgez0=0|t-no-v1=False|addi_sp=0|gte=19|calls=0|frame=False|nonABI_inputs=[]|first=lw $8,0($4)
# Matched as an assembly source file (user decision 2026-12-03 10:44, second).
# Register copies are written as addu rd, rs, $zero: the original assembler encoded move that way.

	.set	noreorder
	.set	noat
	.text
	.globl	GTEMath_VectorNormal
	.ent	GTEMath_VectorNormal
GTEMath_VectorNormal:
	lw	$t0, 0($a0)
	lw	$t1, 4($a0)
	lw	$t2, 8($a0)
	bgez	$t0, .LGTEMath_VectorNormal_B2C
	addu	$t3, $t0, $zero
	neg	$t3, $t0
.LGTEMath_VectorNormal_B2C:
	bgez	$t1, .LGTEMath_VectorNormal_B38
	addu	$t4, $t1, $zero
	neg	$t4, $t1
.LGTEMath_VectorNormal_B38:
	bgez	$t2, .LGTEMath_VectorNormal_B44
	addu	$t5, $t2, $zero
	neg	$t5, $t2
.LGTEMath_VectorNormal_B44:
	or	$t3, $t3, $t4
	or	$t3, $t3, $t5
	mtc2	$t3, $30
	nop
	nop
	mfc2	$t3, $31
	addiu	$t4, $zero, 18
	sub	$t4, $t4, $t3
	blez	$t4, .LGTEMath_VectorNormal_B78
	nop
	srav	$t0, $t0, $t4
	srav	$t1, $t1, $t4
	srav	$t2, $t2, $t4
.LGTEMath_VectorNormal_B78:
	mtc2	$t0, $9
	mtc2	$t1, $10
	mtc2	$t2, $11
	nop
	nop
	.word	0x4aa00428		# SQR
	mfc2	$t3, $25
	mfc2	$t4, $26
	mfc2	$t5, $27
	add	$t3, $t3, $t4
	add	$v0, $t3, $t5
	mtc2	$v0, $30
	nop
	nop
	mfc2	$v1, $31
	addiu	$at, $zero, -2
	and	$v1, $v1, $at
	addiu	$t6, $zero, 31
	sub	$t6, $t6, $v1
	sra	$t6, $t6, 0x1
	addi	$t3, $v1, -24
	bltz	$t3, .LGTEMath_VectorNormal_BDC
	nop
	j	.LGTEMath_VectorNormal_BE8
	sllv	$t4, $v0, $t3
.LGTEMath_VectorNormal_BDC:
	addiu	$t3, $zero, 24
	sub	$t3, $t3, $v1
	srav	$t4, $v0, $t3
.LGTEMath_VectorNormal_BE8:
	addi	$t4, $t4, -64
	sll	$t4, $t4, 0x1
	lui	$at, 0x8011		# SQRT+420: libgte square-root table (main data 0x8010FDB8) + 420, as LOSVectorNormal
	addu	$at, $at, $t4
	lh	$t5, -164($at)
	nop
	mtc2	$t5, $8
	mtc2	$t0, $9
	mtc2	$t1, $10
	mtc2	$t2, $11
	nop
	nop
	.word	0x4b90003d		# GPF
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
	.end	GTEMath_VectorNormal
