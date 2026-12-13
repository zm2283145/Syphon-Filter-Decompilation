# LOSRotBoxV - retail SCUS_942.40 0x80077278, 1532 bytes. Name from the prototype SIPHON.MAP (shape 0.992 against
# its prototype counterpart at 0x80076C1C).
#
# Judged hand-written assembly: trapping add/addi/sub (14 instructions, e.g. addi at 0x80077344, 0x80077350,
# 0x8007735C); raw cop2 RTPT/NCLIP words and hand-placed GTE hazard nops; it writes its a2/a3 arguments into the
# text words gTestHit/gTestRay (0x80077270/0x80077274) and the face selector gLOSFace (0x800770F4) before twelve
# direct calls to the assembly helper SfLosTestBoxFace (0x800770F8), which takes its arguments in s0..s4.
# Trapping add/addi/sub occur in none of the calibrated C-matched SF1 MAIN functions
# (agents/_wip/integrator/asm/EVIDENCE.md); gcc 2.7.2 cannot emit cop2.
# Transforms the eight corners of an HMD box with the LOS matrix and runs the face test on its twelve triangles;
# keeps its state in s-registers and the scratchpad (0x1F800010) instead of a C frame.
# The instruction stream is identical to the SF2 (SCUS_944.51 0x80099788) and SF3 matches of the same routine
# (SF2/SF3 src/asm/los_rot_box_v.s) apart from addresses: this file was adapted from the SF2 source, with data
# and call targets written as symbols, and verified byte-exact against US retail.
	.set	noreorder
	.set	noat
	.text
	.globl	LOSRotBoxV
	.ent	LOSRotBoxV
LOSRotBoxV:
	addiu	$sp, $sp, -72
	sw	$s1, 24($sp)
	sw	$s2, 28($sp)
	sw	$s3, 32($sp)
	sw	$s4, 36($sp)
	sw	$s5, 40($sp)
	sw	$ra, 44($sp)
	sw	$s0, 68($sp)
	lui	$at, 0x1f80
	sw	$a1, 12($at)
	lui	$at, %hi(gTestHit)
	sw	$a2, %lo(gTestHit)($at)
	lui	$at, %hi(gTestRay)
	sw	$a3, %lo(gTestRay)($at)
	addu	$s1, $zero, $zero
	addu	$s2, $zero, $zero
	lui	$s5, 0x1f80
	ori	$s5, $s5, 0x10
	lwc2	$0, 4($a0)
	lwc2	$1, 8($a0)
	lwc2	$2, 12($a0)
	lwc2	$3, 16($a0)
	lwc2	$4, 20($a0)
	lwc2	$5, 24($a0)
	nop
	nop
	.word	0x4a280030		# RTPT
	mfc2	$t6, $17
	swc2	$12, 0($s5)
	mfc2	$t7, $18
	swc2	$13, 8($s5)
	mfc2	$t8, $19
	swc2	$14, 16($s5)
	bltz	$a1, .LLOSRotBoxV_7318
	lhu	$t9, 2($a0)
	ori	$at, $zero, 0xffff
	bne	$t9, $at, .LLOSRotBoxV_7318
	nop
	beq	$t6, $zero, .LLOSRotBoxV_754C
	nop
.LLOSRotBoxV_7318:
	lwc2	$0, 28($a0)
	lwc2	$1, 32($a0)
	lwc2	$2, 36($a0)
	lwc2	$3, 40($a0)
	lwc2	$4, 44($a0)
	lwc2	$5, 48($a0)
	nop
	nop
	.word	0x4a280030		# RTPT
	beq	$t6, $zero, .LLOSRotBoxV_7348
	sw	$t6, 4($s5)
	addi	$s2, $s2, 1
.LLOSRotBoxV_7348:
	beq	$t7, $zero, .LLOSRotBoxV_7354
	sw	$t7, 12($s5)
	addi	$s2, $s2, 1
.LLOSRotBoxV_7354:
	beq	$t8, $zero, .LLOSRotBoxV_7360
	sw	$t8, 20($s5)
	addi	$s2, $s2, 1
.LLOSRotBoxV_7360:
	mfc2	$t6, $17
	swc2	$12, 24($s5)
	mfc2	$t7, $18
	swc2	$13, 32($s5)
	mfc2	$t8, $19
	swc2	$14, 40($s5)
	lwc2	$0, 52($a0)
	lwc2	$1, 56($a0)
	lwc2	$2, 60($a0)
	lwc2	$3, 64($a0)
	nop
	nop
	.word	0x4a280030		# RTPT
	beq	$t6, $zero, .LLOSRotBoxV_73A0
	sw	$t6, 28($s5)
	addi	$s2, $s2, 1
.LLOSRotBoxV_73A0:
	beq	$t7, $zero, .LLOSRotBoxV_73AC
	sw	$t7, 36($s5)
	addi	$s2, $s2, 1
.LLOSRotBoxV_73AC:
	beq	$t8, $zero, .LLOSRotBoxV_73B8
	sw	$t8, 44($s5)
	addi	$s2, $s2, 1
.LLOSRotBoxV_73B8:
	beq	$s2, $zero, .LLOSRotBoxV_754C
	nop
	mfc2	$t6, $17
	swc2	$12, 48($s5)
	mfc2	$t7, $18
	swc2	$13, 56($s5)
	beq	$t6, $zero, .LLOSRotBoxV_73DC
	sw	$t6, 52($s5)
	addi	$s2, $s2, 1
.LLOSRotBoxV_73DC:
	beq	$t7, $zero, .LLOSRotBoxV_73E8
	sw	$t7, 60($s5)
	addi	$s2, $s2, 1
.LLOSRotBoxV_73E8:
	bltz	$a1, .LLOSRotBoxV_73FC
	nop
	slti	$at, $s2, 3
	bne	$at, $zero, .LLOSRotBoxV_754C
	addiu	$s3, $s2, -1
.LLOSRotBoxV_73FC:
	addiu	$at, $zero, 8
	beq	$s2, $at, .LLOSRotBoxV_7514
	nop
	cfc2	$t0, $5
	cfc2	$t1, $6
	cfc2	$t2, $7
	sw	$t0, 48($sp)
	sw	$t1, 52($sp)
	sw	$t2, 56($sp)
	cfc2	$t0, $0
	cfc2	$t1, $1
	cfc2	$t2, $2
	cfc2	$t3, $3
	cfc2	$t4, $4
	lui	$t5, %hi(SfData_80116A34)
	lw	$t5, %lo(SfData_80116A34)($t5)
	nop
	lw	$t6, 0($t5)
	lw	$t7, 4($t5)
	lw	$t8, 8($t5)
	ctc2	$t6, $0
	ctc2	$t7, $1
	ctc2	$t8, $2
	lw	$t6, 12($t5)
	lw	$t7, 16($t5)
	ctc2	$t6, $3
	ctc2	$t7, $4
	lw	$t6, 20($t5)
	lw	$t7, 24($t5)
	lw	$t8, 28($t5)
	ctc2	$t6, $5
	ctc2	$t7, $6
	ctc2	$t8, $7
	lui	$s5, 0x1f80
	ori	$s5, $s5, 0x10
	addu	$t9, $s5, $zero
	addiu	$t6, $zero, 8
.LLOSRotBoxV_7490:
	lw	$t5, 4($s5)
	addi	$t6, $t6, -1
	bne	$t5, $zero, .LLOSRotBoxV_74DC
	sub	$t7, $s5, $t9
	add	$t7, $t7, $a0
	lwc2	$0, 4($t7)
	lwc2	$1, 8($t7)
	nop
	nop
	.word	0x4a180001		# RTPS
	nop
	mfc2	$t7, $19
	nop
	beq	$t7, $zero, .LLOSRotBoxV_74DC
	nop
	mfc2	$t7, $14
	nop
	xori	$t7, $t7, 0xffff
	sw	$t7, 0($s5)
.LLOSRotBoxV_74DC:
	addi	$s5, $s5, 8
	bne	$t6, $zero, .LLOSRotBoxV_7490
	nop
	ctc2	$t0, $0
	ctc2	$t1, $1
	ctc2	$t2, $2
	ctc2	$t3, $3
	ctc2	$t4, $4
	lw	$t0, 48($sp)
	lw	$t1, 52($sp)
	lw	$t2, 56($sp)
	ctc2	$t0, $5
	ctc2	$t1, $6
	ctc2	$t2, $7
.LLOSRotBoxV_7514:
	lui	$s5, 0x1f80
	ori	$s5, $s5, 0x10
	lh	$t0, 0($s5)
	addiu	$s3, $zero, 7
	beq	$t0, $zero, .LLOSRotBoxV_7554
	addiu	$s5, $s5, 8
.LLOSRotBoxV_752C:
	lh	$t1, 0($s5)
	addiu	$s5, $s5, 8
	beq	$t1, $zero, .LLOSRotBoxV_7554
	xor	$t1, $t1, $t0
	bltz	$t1, .LLOSRotBoxV_7554
	addiu	$s3, $s3, -1
	bgtz	$s3, .LLOSRotBoxV_752C
	nop
.LLOSRotBoxV_754C:
	j	.LLOSRotBoxV_784C
	addu	$v0, $zero, $zero
.LLOSRotBoxV_7554:
	addiu	$s3, $zero, 7
	lui	$s5, 0x1f80
	ori	$s5, $s5, 0x10
	lw	$t0, 0($s5)
	addiu	$s5, $s5, 8
	srl	$at, $t0, 0x10
	beq	$at, $zero, .LLOSRotBoxV_759C
.LLOSRotBoxV_7570:
	lw	$t1, 0($s5)
	addiu	$s5, $s5, 8
	srl	$at, $t1, 0x10
	beq	$at, $zero, .LLOSRotBoxV_759C
	xor	$t1, $t1, $t0
	bltz	$t1, .LLOSRotBoxV_759C
	addiu	$s3, $s3, -1
	bgtz	$s3, .LLOSRotBoxV_7570
	nop
	j	.LLOSRotBoxV_784C
	addu	$v0, $zero, $zero
.LLOSRotBoxV_759C:
	addiu	$s3, $zero, 8
	lui	$s5, 0x1f80
	ori	$s5, $s5, 0x10
	addu	$s4, $zero, $zero
.LLOSRotBoxV_75AC:
	lw	$t9, 4($s5)
	addiu	$s5, $s5, 8
	sub	$t9, $t9, $a1
	bgtz	$t9, .LLOSRotBoxV_75C8
	nop
	add	$t8, $t9, $a1
	addiu	$s4, $s4, 1
.LLOSRotBoxV_75C8:
	addiu	$s3, $s3, -1
	bgtz	$s3, .LLOSRotBoxV_75AC
	nop
	slti	$at, $s4, 3
	beq	$at, $zero, .LLOSRotBoxV_75E4
	addiu	$v0, $zero, 1
	addu	$v0, $zero, $zero
.LLOSRotBoxV_75E4:
	sw	$t8, 4($a2)
	sw	$v0, 0($a2)
	lui	$s5, 0x1f80
	ori	$s5, $s5, 0x10
	addu	$s4, $a0, $zero
	addu	$s0, $a2, $zero
	addiu	$t0, $zero, 0
	lui	$at, %hi(gLOSFace)
	sw	$t0, %lo(gLOSFace)($at)
	lwc2	$12, 40($s5)
	lwc2	$13, 8($s5)
	lwc2	$14, 0($s5)
	addiu	$s1, $zero, 5
	addiu	$s2, $zero, 1
	jal	SfLosTestBoxFace
	addiu	$s3, $zero, 0
	bne	$v0, $zero, .LLOSRotBoxV_7848
	nop
	addiu	$t0, $zero, 1
	lui	$at, %hi(gLOSFace)
	sw	$t0, %lo(gLOSFace)($at)
	lwc2	$12, 56($s5)
	lwc2	$13, 24($s5)
	lwc2	$14, 8($s5)
	addiu	$s1, $zero, 7
	addiu	$s2, $zero, 3
	jal	SfLosTestBoxFace
	addiu	$s3, $zero, 1
	bne	$v0, $zero, .LLOSRotBoxV_7848
	nop
	addiu	$t0, $zero, 2
	lui	$at, %hi(gLOSFace)
	sw	$t0, %lo(gLOSFace)($at)
	lwc2	$12, 56($s5)
	lwc2	$13, 40($s5)
	lwc2	$14, 32($s5)
	addiu	$s1, $zero, 7
	addiu	$s2, $zero, 5
	jal	SfLosTestBoxFace
	addiu	$s3, $zero, 4
	bne	$v0, $zero, .LLOSRotBoxV_7848
	nop
	addiu	$t0, $zero, 3
	lui	$at, %hi(gLOSFace)
	sw	$t0, %lo(gLOSFace)($at)
	lwc2	$12, 32($s5)
	lwc2	$13, 0($s5)
	lwc2	$14, 16($s5)
	addiu	$s1, $zero, 4
	addiu	$s2, $zero, 0
	jal	SfLosTestBoxFace
	addiu	$s3, $zero, 2
	bne	$v0, $zero, .LLOSRotBoxV_7848
	nop
	addiu	$t0, $zero, 4
	lui	$at, %hi(gLOSFace)
	sw	$t0, %lo(gLOSFace)($at)
	lwc2	$12, 48($s5)
	lwc2	$13, 16($s5)
	lwc2	$14, 24($s5)
	addiu	$s1, $zero, 6
	addiu	$s2, $zero, 2
	jal	SfLosTestBoxFace
	addiu	$s3, $zero, 3
	bne	$v0, $zero, .LLOSRotBoxV_7848
	nop
	addiu	$t0, $zero, 5
	lui	$at, %hi(gLOSFace)
	sw	$t0, %lo(gLOSFace)($at)
	lwc2	$12, 24($s5)
	lwc2	$13, 16($s5)
	lwc2	$14, 0($s5)
	addiu	$s1, $zero, 3
	addiu	$s2, $zero, 2
	jal	SfLosTestBoxFace
	addiu	$s3, $zero, 0
	bne	$v0, $zero, .LLOSRotBoxV_7848
	nop
	addiu	$t0, $zero, 6
	lui	$at, %hi(gLOSFace)
	sw	$t0, %lo(gLOSFace)($at)
	lwc2	$12, 0($s5)
	lwc2	$13, 32($s5)
	lwc2	$14, 40($s5)
	addiu	$s1, $zero, 0
	addiu	$s2, $zero, 4
	jal	SfLosTestBoxFace
	addiu	$s3, $zero, 5
	bne	$v0, $zero, .LLOSRotBoxV_7848
	nop
	addiu	$t0, $zero, 7
	lui	$at, %hi(gLOSFace)
	sw	$t0, %lo(gLOSFace)($at)
	lwc2	$12, 8($s5)
	lwc2	$13, 40($s5)
	lwc2	$14, 56($s5)
	addiu	$s1, $zero, 1
	addiu	$s2, $zero, 5
	jal	SfLosTestBoxFace
	addiu	$s3, $zero, 7
	bne	$v0, $zero, .LLOSRotBoxV_7848
	nop
	addiu	$t0, $zero, 8
	lui	$at, %hi(gLOSFace)
	sw	$t0, %lo(gLOSFace)($at)
	lwc2	$12, 32($s5)
	lwc2	$13, 48($s5)
	lwc2	$14, 56($s5)
	addiu	$s1, $zero, 4
	addiu	$s2, $zero, 6
	jal	SfLosTestBoxFace
	addiu	$s3, $zero, 7
	bne	$v0, $zero, .LLOSRotBoxV_7848
	nop
	addiu	$t0, $zero, 9
	lui	$at, %hi(gLOSFace)
	sw	$t0, %lo(gLOSFace)($at)
	lwc2	$12, 16($s5)
	lwc2	$13, 48($s5)
	lwc2	$14, 32($s5)
	addiu	$s1, $zero, 2
	addiu	$s2, $zero, 6
	jal	SfLosTestBoxFace
	addiu	$s3, $zero, 4
	bne	$v0, $zero, .LLOSRotBoxV_7848
	nop
	addiu	$t0, $zero, 10
	lui	$at, %hi(gLOSFace)
	sw	$t0, %lo(gLOSFace)($at)
	lwc2	$12, 24($s5)
	lwc2	$13, 56($s5)
	lwc2	$14, 48($s5)
	addiu	$s1, $zero, 3
	addiu	$s2, $zero, 7
	jal	SfLosTestBoxFace
	addiu	$s3, $zero, 6
	bne	$v0, $zero, .LLOSRotBoxV_7848
	nop
	addiu	$t0, $zero, 11
	lui	$at, %hi(gLOSFace)
	sw	$t0, %lo(gLOSFace)($at)
	lwc2	$12, 0($s5)
	lwc2	$13, 8($s5)
	lwc2	$14, 24($s5)
	addiu	$s1, $zero, 0
	addiu	$s2, $zero, 1
	jal	SfLosTestBoxFace
	addiu	$s3, $zero, 3
	bne	$v0, $zero, .LLOSRotBoxV_7848
	nop
	nop
	j	.LLOSRotBoxV_754C
	nop
.LLOSRotBoxV_7848:
	addiu	$v0, $zero, 1
.LLOSRotBoxV_784C:
	lw	$s1, 24($sp)
	lw	$s2, 28($sp)
	lw	$s3, 32($sp)
	lw	$s4, 36($sp)
	lw	$s5, 40($sp)
	lw	$ra, 44($sp)
	lw	$s0, 68($sp)
	addiu	$sp, $sp, 72
	jr	$ra
	nop
	.end	LOSRotBoxV
