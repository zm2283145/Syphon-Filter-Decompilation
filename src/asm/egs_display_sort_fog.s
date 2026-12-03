# EGSDisplaySortFog - retail SCUS_942.40 0x800D6F50, 448 bytes (SIPHON.MAP name EGSDisplaySortFog)
#
# Ported from the Syphon Filter 3 match (iegs_display_800213c8.s); SF1 differs only in the address of GsOUT_PACKET_P (libgs packet pointer).
# Judged hand-written assembly: s-registers saved in s1..s7,s0,ra,fp order, raw cop2 commands; gcc 2.7.2 cannot emit cop2 code and never lays frames out this way.
# SF1 evidence (agents/_wip/integrator/asm/evid_sf1.py, calibrated over the C-matched SF1 functions): trap=3@0x800D6FA0,0x800D6FD8,0x800D70C4|at_arith=0|bgez0=0|t-no-v1=False|addi_sp=0|gte=10|calls=0|frame=True|nonABI_inputs=[]|first=addiu $29,$29,-108
# Matched as an assembly source file (user decision 2026-12-03 10:44, second).
# Register copies are written as addu rd, rs, $zero: the original assembler encoded move that way.

	.set	noreorder
	.set	noat
	.text
	.globl	EGSDisplaySortFog
	.ent	EGSDisplaySortFog
EGSDisplaySortFog:
	addiu	$sp, $sp, -108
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
	lui	$s3, %hi(GsOUT_PACKET_P)
	lw	$s3, %lo(GsOUT_PACKET_P)($s3)
	addiu	$s0, $zero, 8
	lui	$v1, 0x1f80
	lw	$t4, 4($a0)
	lw	$t0, 0($a0)
	lw	$t1, 12($a0)
	addu	$t2, $v1, $zero
	srl	$t1, $t1, 0x10
	addi	$t1, $t1, 2
	addiu	$t3, $zero, 3
	div	$zero, $t1, $t3
	mflo	$t1
.LiegsDisplay_800213C8_1428:
	lwc2	$0, 0($t0)
	lwc2	$1, 4($t0)
	lwc2	$2, 8($t0)
	lwc2	$3, 12($t0)
	lwc2	$4, 16($t0)
	lwc2	$5, 20($t0)
	nop
	nop
	.word	0x4a280030		# RTPT
	addiu	$t0, $t0, 24
	addi	$t1, $t1, -1
	lw	$t5, 0($t4)
	lw	$t6, 4($t4)
	lw	$t7, 8($t4)
	swc2	$12, 0($t2)
	sw	$t5, 4($t2)
	swc2	$13, 8($t2)
	sw	$t6, 12($t2)
	swc2	$14, 16($t2)
	sw	$t7, 20($t2)
	addiu	$t4, $t4, 12
	bne	$t1, $zero, .LiegsDisplay_800213C8_1428
	addiu	$t2, $t2, 24
	lh	$s7, 12($a0)
	lw	$s1, 8($a0)
.LiegsDisplay_800213C8_148C:
	nop
	lw	$t4, 0($s1)
	nop
	andi	$t0, $t4, 0xff
	sll	$t0, $t0, 0x3
	srl	$t4, $t4, 0x8
	andi	$t1, $t4, 0xff
	sll	$t1, $t1, 0x3
	srl	$t4, $t4, 0x8
	andi	$t2, $t4, 0xff
	sll	$t2, $t2, 0x3
	srl	$t3, $t4, 0x8
	andi	$t3, $t3, 0xff
	sll	$t3, $t3, 0x3
	addu	$t0, $t0, $v1
	addu	$t1, $t1, $v1
	addu	$t2, $t2, $v1
	addu	$t3, $t3, $v1
	lw	$t5, 4($t0)
	lw	$t6, 0($t0)
	sw	$t5, 4($s3)
	sw	$t6, 8($s3)
	lw	$t5, 4($t1)
	lw	$t6, 0($t1)
	sw	$t5, 12($s3)
	sw	$t6, 16($s3)
	lw	$t5, 4($t2)
	lw	$t6, 0($t2)
	sw	$t5, 20($s3)
	sw	$t6, 24($s3)
	lw	$t5, 4($t3)
	lw	$t6, 0($t3)
	sw	$t5, 28($s3)
	sw	$t6, 32($s3)
	addu	$t0, $zero, $zero
	addu	$t1, $a1, $zero
	addu	$t0, $t0, $t1
	lw	$t1, 0($t0)
	nop
	sw	$t1, 0($s3)
	sb	$s0, 3($s3)
	sw	$s3, 0($t0)
	sb	$zero, 3($t0)
	addiu	$s3, $s3, 36
	addi	$s7, $s7, -1
	bgtz	$s7, .LiegsDisplay_800213C8_148C
	addiu	$s1, $s1, 4
	addu	$v0, $zero, $zero
	lui	$at, %hi(GsOUT_PACKET_P)
	sw	$s3, %lo(GsOUT_PACKET_P)($at)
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
	addiu	$sp, $sp, 108
	jr	$ra
	nop
	.end	EGSDisplaySortFog
