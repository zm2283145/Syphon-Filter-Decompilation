# EGSDisplayFindAnimBoneVertexNearAndFacing - retail SCUS_942.40 0x800D2DD4, 632 bytes (SIPHON.MAP name EGSDisplayFindAnimBoneVertexNearAndFacing)
#
# Ported from the Syphon Filter 3 match (egs_display_find_anim_bone_vertex_near_and_facing.s); SF1 differs only in two data addresses (gEGSIdentityMatrix and the light record); the word after it (0x800D304C) is gSortInfo.
# Judged hand-written assembly: s-registers saved in s1..s7,s0,ra,fp order, raw cop2 commands with pipeline nops; gcc 2.7.2 cannot emit cop2 code and never lays frames out this way.
# SF1 evidence (agents/_wip/integrator/asm/evid_sf1.py, calibrated over the C-matched SF1 functions): trap=11@0x800D2E74,0x800D2ED4,0x800D2EF0,0x800D2F7C|at_arith=2@0x800D2E00,0x800D2FDC|bgez0=0|t-no-v1=False|addi_sp=0|gte=23|calls=4|frame=True|nonABI_inputs=[]|first=addiu $29,$29,-80
# Matched as an assembly source file (user decision 2026-12-03 10:44, second).
# Register copies are written as addu rd, rs, $zero: the original assembler encoded move that way.

# SYMS: EGSDisplaySetupGTE=0x8001084C GsSetFlatLight=0x800F2A50
	.set	noreorder
	.set	noat
	.text
	.globl	EGSDisplayFindAnimBoneVertexNearAndFacing
	.ent	EGSDisplayFindAnimBoneVertexNearAndFacing
EGSDisplayFindAnimBoneVertexNearAndFacing:
	addiu	$sp, $sp, -80
	sw	$s1, 24($sp)
	sw	$s2, 28($sp)
	sw	$s3, 32($sp)
	sw	$s4, 36($sp)
	sw	$s5, 40($sp)
	sw	$s6, 44($sp)
	sw	$s7, 48($sp)
	sw	$s0, 52($sp)
	sw	$ra, 56($sp)
	sw	$fp, 60($sp)
	slti	$at, $a1, 15
	beq	$at, $zero, .LEGSDisplayFindAnimBoneVertexNearAndFacing_C860
	addu	$v0, $zero, $zero
	bltz	$a1, .LEGSDisplayFindAnimBoneVertexNearAndFacing_C860
	addiu	$t1, $zero, 255
	sw	$t1, 12($a2)
	addu	$s0, $a0, $zero
	addu	$s1, $a1, $zero
	addu	$s2, $a2, $zero
	addu	$s3, $a3, $zero
	addu	$a1, $a2, $zero
	jal	GsSetFlatLight
	addiu	$a0, $zero, 2
	lui	$a0, %hi(gEGSIdentityMatrix)
	addiu	$a0, $a0, %lo(gEGSIdentityMatrix)
	jal	EGSDisplaySetupGTE
	nop
	addu	$a0, $s0, $zero
	addu	$a1, $s1, $zero
	addu	$a2, $s2, $zero
	addu	$a3, $s3, $zero
	lw	$t0, 16($a0)
	addu	$v1, $a3, $zero
	lw	$t0, 32($t0)
	addu	$a3, $a0, $zero
	addu	$a0, $t0, $zero
	lw	$t0, 0($v1)
	lw	$t1, 4($v1)
	lwc2	$1, 8($v1)
	neg	$t1, $t1
	sll	$t1, $t1, 0x10
	andi	$t0, $t0, 0xffff
	or	$t0, $t0, $t1
	mtc2	$t0, $0
	nop
	nop
	.word	0x4a180001		# RTPS
	mfc2	$v1, $14
	cfc2	$t0, $17
	nop
	andi	$t0, $t0, 0xffff
	ctc2	$zero, $13
	ctc2	$zero, $14
	ctc2	$zero, $15
	ctc2	$zero, $16
	ctc2	$t0, $17
	ctc2	$zero, $18
	ctc2	$zero, $19
	ctc2	$zero, $20
	addiu	$s1, $a0, 36
	lw	$t1, 8($a0)
	addiu	$s2, $a0, 36
	sll	$t2, $t1, 0x2
	add	$s2, $s2, $t2
	lw	$t1, 24($a3)
	lw	$s3, 4($a0)
.LEGSDisplayFindAnimBoneVertexNearAndFacing_C740:
	beq	$a1, $zero, .LEGSDisplayFindAnimBoneVertexNearAndFacing_C75C
	addiu	$s3, $s3, -1
	lw	$t0, 0($s2)
	addiu	$t1, $t1, 4
	addi	$a1, $a1, -1
	j	.LEGSDisplayFindAnimBoneVertexNearAndFacing_C740
	addu	$s2, $s2, $t0
.LEGSDisplayFindAnimBoneVertexNearAndFacing_C75C:
	lw	$a0, 0($t1)
	jal	EGSDisplaySetupGTE
	nop
	sll	$t5, $v1, 0x10
	sra	$t5, $t5, 0x10
	sra	$t6, $v1, 0x10
	lw	$s7, 52($s2)
	addiu	$fp, $s2, 68
	beq	$s7, $zero, .LEGSDisplayFindAnimBoneVertexNearAndFacing_C860
	addu	$v0, $zero, $zero
	lw	$s7, 8($s2)
	addu	$t7, $fp, $zero
.LEGSDisplayFindAnimBoneVertexNearAndFacing_C78C:
	addiu	$s7, $s7, -1
	bne	$s7, $zero, .LEGSDisplayFindAnimBoneVertexNearAndFacing_C78C
	addiu	$fp, $fp, 24
	addu	$t8, $fp, $zero
	lh	$s7, 52($s2)
	lui	$t0, 0x34ff
	ori	$t0, $t0, 0xffff
	mtc2	$t0, $6
	mtc2	$zero, $8
	addiu	$t3, $zero, 32767
	addu	$t4, $zero, $zero
.LEGSDisplayFindAnimBoneVertexNearAndFacing_C7B8:
	lwc2	$0, 0($fp)
	lwc2	$1, 4($fp)
	nop
	nop
	.word	0x4ae80413		# NCDS
	mfc2	$t0, $22
	nop
	andi	$t0, $t0, 0xff
	beq	$t0, $zero, .LEGSDisplayFindAnimBoneVertexNearAndFacing_C850
	addi	$s7, $s7, -1
	sub	$t0, $fp, $t8
	add	$t0, $t0, $t7
	lwc2	$0, 0($t0)
	lwc2	$1, 4($t0)
	nop
	nop
	.word	0x4a180001		# RTPS
	mfc2	$t0, $14
	nop
	sra	$t1, $t0, 0x10
	sll	$t0, $t0, 0x10
	sra	$t0, $t0, 0x10
	addu	$t2, $zero, $zero
	sub	$t0, $t0, $t5
	bgez	$t0, .LEGSDisplayFindAnimBoneVertexNearAndFacing_C824
	addu	$t0, $t0, $zero
	neg	$t0, $t0
.LEGSDisplayFindAnimBoneVertexNearAndFacing_C824:
	addu	$t2, $t0, $zero
	sub	$t1, $t1, $t6
	bgez	$t1, .LEGSDisplayFindAnimBoneVertexNearAndFacing_C838
	addu	$t1, $t1, $zero
	neg	$t1, $t1
.LEGSDisplayFindAnimBoneVertexNearAndFacing_C838:
	add	$t2, $t2, $t1
	slt	$at, $t3, $t2
	bne	$at, $zero, .LEGSDisplayFindAnimBoneVertexNearAndFacing_C850
	nop
	addu	$t4, $fp, $zero
	addu	$t3, $t2, $zero
.LEGSDisplayFindAnimBoneVertexNearAndFacing_C850:
	addiu	$fp, $fp, 8
	bne	$s7, $zero, .LEGSDisplayFindAnimBoneVertexNearAndFacing_C7B8
	nop
	addu	$v0, $t4, $zero
.LEGSDisplayFindAnimBoneVertexNearAndFacing_C860:
	addu	$s0, $v0, $zero
	lui	$a1, 0x800d		# a1 = 0x800D2BD4: SfFlatLightOff, the zero GsF_LIGHT kept in .text before EGSDisplayFindHMDBoneNormalFacing
	addiu	$a1, $a1, 11220
	jal	GsSetFlatLight
	addiu	$a0, $zero, 2
	addu	$v0, $s0, $zero
	lw	$fp, 60($sp)
	lw	$ra, 56($sp)
	lw	$s0, 52($sp)
	lw	$s7, 48($sp)
	lw	$s6, 44($sp)
	lw	$s5, 40($sp)
	lw	$s4, 36($sp)
	lw	$s3, 32($sp)
	lw	$s2, 28($sp)
	lw	$s1, 24($sp)
	addiu	$sp, $sp, 80
	jr	$ra
	nop
	.end	EGSDisplayFindAnimBoneVertexNearAndFacing
