# EGSDisplayPointColor - retail SCUS_942.40 0x800D298C, 584 bytes (SIPHON.MAP name EGSDisplayPointColor)
#
# Judged hand-written assembly: part of the hand-written GTE display module (the same module Syphon Filter 3 matched as
# hand-written assembly). SF1 evidence (agents/_wip/integrator/asm/evid_sf1.py, calibrated over the C-matched SF1
# functions; trapping add/addi/sub/neg occur in 0 of them): trap=20@0x800D2A14,0x800D2A28,0x800D2A30,0x800D2A34|at_arith=0|bgez0=0|t-no-v1=True|addi_sp=0|gte=0|calls=0|frame=True|nonABI_inputs=[]|first=addiu $29,$29,-80
# Converted from the SF1 retail disassembly with a dis2s.py port (labels, ABI register names, GTE command names,
# named call targets); per-instruction commentary still to be added.
# Matched as an assembly source file (user decision 2026-12-03 10:44, second).
	.set	noreorder
	.set	noat
	.text
	.globl	EGSDisplayPointColor
	.ent	EGSDisplayPointColor
EGSDisplayPointColor:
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
	addiu	$a2, $zero, -4
	addu	$s5, $a0, $zero
	addu	$t9, $zero, $zero
	addu	$s6, $zero, $zero
	addu	$s7, $zero, $zero
	addu	$fp, $zero, $zero
	lh	$t5, 16($a1)
	lh	$t6, 20($a1)
	lh	$t7, 18($a1)
.LEGSDisplayPointColor_29DC:
	addiu	$a2, $a2, 4
	addu	$t3, $a2, $s5
	lw	$t2, 4($t3)
	addiu	$at, $zero, -1
	beq	$t2, $at, .LEGSDisplayPointColor_2B6C
	nop
	addu	$a0, $t2, $zero
	lh	$t1, 6($a0)
	nop
	addiu	$t1, $t1, 2
	addiu	$t2, $zero, 3
	div	$zero, $t1, $t2
	lw	$s2, 36($a0)
	nop
	add	$s2, $s2, $a0
	addu	$t0, $s2, $zero
	mflo	$t1
.LEGSDisplayPointColor_2A20:
	lh	$t3, 0($t0)
	lh	$t4, 4($t0)
	sub	$t3, $t3, $t5
	bgez	$t3, .LEGSDisplayPointColor_2A38
	sub	$t4, $t4, $t6
	neg	$t3, $t3
.LEGSDisplayPointColor_2A38:
	addi	$a3, $t3, -350
	bgtz	$a3, .LEGSDisplayPointColor_2A88
	nop
	bgez	$t4, .LEGSDisplayPointColor_2A50
	nop
	neg	$t4, $t4
.LEGSDisplayPointColor_2A50:
	addi	$a3, $t4, -350
	bgtz	$a3, .LEGSDisplayPointColor_2A88
	nop
	lhu	$t3, 6($t0)
	addiu	$t9, $t9, 1
	sll	$t2, $t3, 0x3
	andi	$t2, $t2, 0xf8
	addu	$s6, $s6, $t2
	srl	$t2, $t3, 0x2
	andi	$t2, $t2, 0xf8
	addu	$s7, $s7, $t2
	srl	$t2, $t3, 0x7
	andi	$t2, $t2, 0xf8
	addu	$fp, $fp, $t2
.LEGSDisplayPointColor_2A88:
	lh	$t3, 8($t0)
	lh	$t4, 12($t0)
	sub	$t3, $t3, $t5
	bgez	$t3, .LEGSDisplayPointColor_2AA0
	sub	$t4, $t4, $t6
	neg	$t3, $t3
.LEGSDisplayPointColor_2AA0:
	addi	$a3, $t3, -350
	bgtz	$a3, .LEGSDisplayPointColor_2AF0
	nop
	bgez	$t4, .LEGSDisplayPointColor_2AB8
	nop
	neg	$t4, $t4
.LEGSDisplayPointColor_2AB8:
	addi	$a3, $t4, -350
	bgtz	$a3, .LEGSDisplayPointColor_2AF0
	nop
	lhu	$t3, 14($t0)
	addiu	$t9, $t9, 1
	sll	$t2, $t3, 0x3
	andi	$t2, $t2, 0xf8
	addu	$s6, $s6, $t2
	srl	$t2, $t3, 0x2
	andi	$t2, $t2, 0xf8
	addu	$s7, $s7, $t2
	srl	$t2, $t3, 0x7
	andi	$t2, $t2, 0xf8
	addu	$fp, $fp, $t2
.LEGSDisplayPointColor_2AF0:
	lh	$t3, 16($t0)
	lh	$t4, 20($t0)
	sub	$t3, $t3, $t5
	bgez	$t3, .LEGSDisplayPointColor_2B08
	sub	$t4, $t4, $t6
	neg	$t3, $t3
.LEGSDisplayPointColor_2B08:
	addi	$a3, $t3, -350
	bgtz	$a3, .LEGSDisplayPointColor_2B58
	nop
	bgez	$t4, .LEGSDisplayPointColor_2B20
	nop
	neg	$t4, $t4
.LEGSDisplayPointColor_2B20:
	addi	$a3, $t4, -350
	bgtz	$a3, .LEGSDisplayPointColor_2B58
	nop
	lhu	$t3, 22($t0)
	addiu	$t9, $t9, 1
	sll	$t2, $t3, 0x3
	andi	$t2, $t2, 0xf8
	addu	$s6, $s6, $t2
	srl	$t2, $t3, 0x2
	andi	$t2, $t2, 0xf8
	addu	$s7, $s7, $t2
	srl	$t2, $t3, 0x7
	andi	$t2, $t2, 0xf8
	addu	$fp, $fp, $t2
.LEGSDisplayPointColor_2B58:
	addi	$t1, $t1, -1
	bne	$t1, $zero, .LEGSDisplayPointColor_2A20
	addiu	$t0, $t0, 24
	j	.LEGSDisplayPointColor_29DC
	nop
.LEGSDisplayPointColor_2B6C:
	lw	$t0, 24($a1)
	lw	$t1, 28($a1)
	lw	$t2, 32($a1)
	lw	$t3, 36($a1)
	addu	$t0, $t0, $t9
	addu	$t1, $t1, $s6
	addu	$t2, $t2, $s7
	addu	$t3, $t3, $fp
	sw	$t0, 24($a1)
	sw	$t1, 28($a1)
	sw	$t2, 32($a1)
	sw	$t3, 36($a1)
	addu	$v0, $zero, $zero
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
	.end	EGSDisplayPointColor
