# EGSDisplaySectorLight - retail SCUS_942.40 0x800C6AC0, 528 bytes (SIPHON.MAP name EGSDisplaySectorLight (prototype 0x800C1B70, right after EGSDisplayGetSectorLightArray as here))
#
# Judged hand-written assembly: part of the hand-written GTE display module (the same module Syphon Filter 3 matched as
# hand-written assembly). SF1 evidence (agents/_wip/integrator/asm/evid_sf1.py, calibrated over the C-matched SF1
# functions; trapping add/addi/sub/neg occur in 0 of them): trap=13@0x800C6B28,0x800C6B38,0x800C6B44,0x800C6B60|at_arith=5@0x800C6B88,0x800C6BB0,0x800C6BC0,0x800C6BD8|bgez0=0|t-no-v1=True|addi_sp=0|gte=0|calls=0|frame=True|nonABI_inputs=['$18']|first=addiu $29,$29,-108
# Converted from the SF1 retail disassembly with a dis2s.py port (labels, ABI register names, GTE command names,
# named call targets); per-instruction commentary still to be added.
# Matched as an assembly source file (user decision 2026-12-03 10:44, second).
	.set	noreorder
	.set	noat
	.text
	.globl	EGSDisplaySectorLight
	.ent	EGSDisplaySectorLight
EGSDisplaySectorLight:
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
	blez	$a1, .LEGSDisplaySectorLight_6C8C
	addiu	$t0, $zero, -1
	beq	$t0, $a0, .LEGSDisplaySectorLight_6C8C
	nop
	lui	$t7, 0xff
	ori	$t7, $t7, 0xffff
	lw	$t0, 128($a0)
	nop
	addu	$t1, $t0, $zero
	addu	$a3, $t1, $zero
	addiu	$t2, $zero, 16
.LEGSDisplaySectorLight_6B18:
	beq	$t2, $zero, .LEGSDisplaySectorLight_6C8C
	nop
	lh	$t3, 0($t1)
	nop
	sub	$t3, $t3, $a1
	beq	$t3, $zero, .LEGSDisplaySectorLight_6B3C
	addiu	$t1, $t1, 4
	j	.LEGSDisplaySectorLight_6B18
	addi	$t2, $t2, -1
.LEGSDisplaySectorLight_6B3C:
	lhu	$t1, -2($t1)
	nop
	add	$t1, $a3, $t1
.LEGSDisplaySectorLight_6B48:
	lw	$t2, 0($t1)
	nop
	bltz	$t2, .LEGSDisplaySectorLight_6C58
	nop
	srl	$t5, $t2, 0x18
	sll	$t5, $t5, 0x3
	add	$t5, $t5, $s2
	lhu	$t6, 6($t5)
	and	$t2, $t2, $t7
	srl	$fp, $t6, 0xa
	andi	$fp, $fp, 0x1f
	srl	$s7, $t2, 0x13
	andi	$s7, $s7, 0x1f
	beq	$a2, $zero, .LEGSDisplaySectorLight_6BF8
	nop
	add	$fp, $fp, $s7
	slti	$at, $fp, 32
	bne	$at, $zero, .LEGSDisplaySectorLight_6B98
	nop
	addiu	$fp, $zero, 31
.LEGSDisplaySectorLight_6B98:
	sll	$t9, $fp, 0xa
	srl	$fp, $t6, 0x5
	andi	$fp, $fp, 0x1f
	srl	$s7, $t2, 0xb
	andi	$s7, $s7, 0x1f
	add	$fp, $fp, $s7
	slti	$at, $fp, 32
	bne	$at, $zero, .LEGSDisplaySectorLight_6BC0
	nop
	addiu	$fp, $zero, 31
.LEGSDisplaySectorLight_6BC0:
	sll	$at, $fp, 0x5
	or	$t9, $t9, $at
	andi	$fp, $t6, 0x1f
	srl	$s7, $t2, 0x3
	andi	$s7, $s7, 0x1f
	add	$fp, $fp, $s7
	slti	$at, $fp, 32
	bne	$at, $zero, .LEGSDisplaySectorLight_6BE8
	nop
	addiu	$fp, $zero, 31
.LEGSDisplaySectorLight_6BE8:
	or	$t9, $t9, $fp
	sh	$t9, 6($t5)
	j	.LEGSDisplaySectorLight_6B48
	addiu	$t1, $t1, 4
.LEGSDisplaySectorLight_6BF8:
	sub	$fp, $fp, $s7
	bgez	$fp, .LEGSDisplaySectorLight_6C08
	nop
	addu	$fp, $zero, $zero
.LEGSDisplaySectorLight_6C08:
	sll	$t9, $fp, 0xa
	srl	$fp, $t6, 0x5
	andi	$fp, $fp, 0x1f
	srl	$s7, $t2, 0xb
	andi	$s7, $s7, 0x1f
	sub	$fp, $fp, $s7
	bgez	$fp, .LEGSDisplaySectorLight_6C2C
	nop
	addu	$fp, $zero, $zero
.LEGSDisplaySectorLight_6C2C:
	sll	$at, $fp, 0x5
	or	$t9, $t9, $at
	andi	$fp, $t6, 0x1f
	srl	$s7, $t2, 0x3
	andi	$s7, $s7, 0x1f
	sub	$fp, $fp, $s7
	bgez	$fp, .LEGSDisplaySectorLight_6C50
	nop
	addu	$fp, $zero, $zero
.LEGSDisplaySectorLight_6C50:
	j	.LEGSDisplaySectorLight_6BE8
	nop
.LEGSDisplaySectorLight_6C58:
	andi	$t3, $t2, 0xff
	addi	$t8, $t3, -255
	beq	$t8, $zero, .LEGSDisplaySectorLight_6C98
	sll	$t3, $t3, 0x2
	addiu	$t4, $a0, 4
	add	$t4, $t4, $t3
	lw	$t4, 0($t4)
	nop
	lw	$s2, 36($t4)
	nop
	add	$s2, $s2, $t4
	j	.LEGSDisplaySectorLight_6B48
	addiu	$t1, $t1, 4
.LEGSDisplaySectorLight_6C8C:
	addiu	$v0, $zero, 1
	j	.LEGSDisplaySectorLight_6C9C
	nop
.LEGSDisplaySectorLight_6C98:
	addu	$v0, $zero, $zero
.LEGSDisplaySectorLight_6C9C:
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
	.end	EGSDisplaySectorLight
