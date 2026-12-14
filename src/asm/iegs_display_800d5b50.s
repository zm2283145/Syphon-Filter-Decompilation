# iegsDisplay_800D5B50 - retail SCUS_942.40 0x800D5B50, 3600 bytes (AUTHORED name (prototype static, no SIPHON.MAP entry))
#
# Judged hand-written assembly: part of the hand-written GTE display module (the same module Syphon Filter 3 matched as
# hand-written assembly). SF1 evidence (agents/_wip/integrator/asm/evid_sf1.py, calibrated over the C-matched SF1
# functions; trapping add/addi/sub/neg occur in 0 of them): trap=131@0x800D5B9C,0x800D5BB0,0x800D5BFC,0x800D5C04|at_arith=27@0x800D5BB4,0x800D5E60,0x800D5E8C,0x800D5E94|bgez0=0|t-no-v1=False|addi_sp=0|gte=7|calls=3|frame=True|nonABI_inputs=['$19', '$20']|first=addiu $29,$29,-84
# Converted from the SF1 retail disassembly with a dis2s.py port (labels, ABI register names, GTE command names,
# named call targets); per-instruction commentary still to be added.
# Matched as an assembly source file (user decision 2026-12-03 10:44, second).
# SYMS: iegsDisplay_800D5824=0x800D5824 iegsDisplay_800D5B50=0x800D5B50 iegsDisplay_800D7110=0x800D7110
	.set	noreorder
	.set	noat
	.text
	.globl	iegsDisplay_800D5B50
	.ent	iegsDisplay_800D5B50
iegsDisplay_800D5B50:
	addiu	$sp, $sp, -84
	sw	$zero, 0($sp)
	sw	$zero, 4($sp)
	sw	$zero, 8($sp)
	sw	$zero, 12($sp)
	sw	$zero, 16($sp)
	sw	$s1, 24($sp)
	sw	$s2, 28($sp)
	sw	$s4, 36($sp)
	sw	$s5, 40($sp)
	sw	$s6, 44($sp)
	sw	$s7, 48($sp)
	sw	$s0, 52($sp)
	sw	$ra, 56($sp)
	sw	$fp, 60($sp)
	sw	$a0, 64($sp)
	sw	$a1, 68($sp)
	sw	$a2, 72($sp)
	sw	$v1, 76($sp)
	addi	$a3, $a3, -1
	sw	$a3, 80($sp)
	lui	$t0, 0x8011
	lw	$t0, 25760($t0)
	addu	$t1, $s3, $zero
	addi	$t1, $t1, 260
	slt	$at, $t0, $t1
	bne	$at, $zero, .LiegsDisplay_800D5B50_6950
	nop
	lbu	$a1, 7($a0)
	sb	$zero, 3($a0)
	andi	$a1, $a1, 0x8
	bne	$a1, $zero, .LiegsDisplay_800D5B50_5BD8
	addu	$v0, $zero, $zero
	addiu	$v0, $zero, 1
.LiegsDisplay_800D5B50_5BD8:
	mthi	$v0
	lhu	$t0, 12($a0)
	lhu	$t1, 24($a0)
	lhu	$t2, 36($a0)
	beq	$v0, $zero, .LiegsDisplay_800D5B50_5BF4
	lhu	$t3, 48($a0)
	lhu	$t3, 12($a0)
.LiegsDisplay_800D5B50_5BF4:
	andi	$a1, $t0, 0xff
	andi	$v0, $t1, 0xff
	sub	$a3, $a1, $v0
	sra	$a3, $a3, 0x1
	sub	$t4, $a1, $a3
	srl	$a1, $t0, 0x8
	srl	$v0, $t1, 0x8
	sub	$a3, $a1, $v0
	sra	$a3, $a3, 0x1
	sub	$a1, $a1, $a3
	sll	$a1, $a1, 0x8
	or	$t4, $t4, $a1
	andi	$a1, $t0, 0xff
	andi	$v0, $t2, 0xff
	sub	$a3, $a1, $v0
	sra	$a3, $a3, 0x1
	sub	$t5, $a1, $a3
	srl	$a1, $t0, 0x8
	srl	$v0, $t2, 0x8
	sub	$a3, $a1, $v0
	sra	$a3, $a3, 0x1
	sub	$a1, $a1, $a3
	sll	$a1, $a1, 0x8
	or	$t5, $t5, $a1
	andi	$a1, $t1, 0xff
	andi	$v0, $t3, 0xff
	sub	$a3, $a1, $v0
	sra	$a3, $a3, 0x1
	sub	$t6, $a1, $a3
	srl	$a1, $t1, 0x8
	srl	$v0, $t3, 0x8
	sub	$a3, $a1, $v0
	sra	$a3, $a3, 0x1
	sub	$a1, $a1, $a3
	sll	$a1, $a1, 0x8
	or	$t6, $t6, $a1
	andi	$a1, $t2, 0xff
	andi	$v0, $t3, 0xff
	sub	$a3, $a1, $v0
	sra	$a3, $a3, 0x1
	sub	$t7, $a1, $a3
	srl	$a1, $t2, 0x8
	srl	$v0, $t3, 0x8
	sub	$a3, $a1, $v0
	sra	$a3, $a3, 0x1
	sub	$a1, $a1, $a3
	sll	$a1, $a1, 0x8
	or	$t7, $t7, $a1
	mfhi	$a1
	beq	$a1, $zero, .LiegsDisplay_800D5B50_5CF8
	nop
	andi	$a1, $t1, 0xff
	andi	$v0, $t2, 0xff
	sub	$a3, $a1, $v0
	sra	$a3, $a3, 0x1
	sub	$t8, $a1, $a3
	srl	$a1, $t1, 0x8
	srl	$v0, $t2, 0x8
	sub	$a3, $a1, $v0
	sra	$a3, $a3, 0x1
	sub	$a1, $a1, $a3
	sll	$a1, $a1, 0x8
	or	$t8, $t8, $a1
	j	.LiegsDisplay_800D5B50_5D28
	nop
.LiegsDisplay_800D5B50_5CF8:
	andi	$a1, $t0, 0xff
	andi	$v0, $t3, 0xff
	sub	$a3, $a1, $v0
	sra	$a3, $a3, 0x1
	sub	$t8, $a1, $a3
	srl	$a1, $t0, 0x8
	srl	$v0, $t3, 0x8
	sub	$a3, $a1, $v0
	sra	$a3, $a3, 0x1
	sub	$a1, $a1, $a3
	sll	$a1, $a1, 0x8
	or	$t8, $t8, $a1
.LiegsDisplay_800D5B50_5D28:
	addu	$a2, $s3, $zero
	lw	$v0, 12($a0)
	lw	$a3, 24($a0)
	lui	$t9, 0xffff
	and	$a1, $v0, $t9
	or	$a1, $a1, $t0
	sw	$a1, 12($a2)
	and	$a1, $a3, $t9
	or	$a1, $a1, $t4
	sw	$a1, 24($a2)
	sw	$t5, 36($a2)
	sw	$t8, 48($a2)
	addiu	$a2, $a2, 52
	lui	$t9, 0xffff
	and	$a1, $v0, $t9
	or	$a1, $a1, $t4
	sw	$a1, 12($a2)
	and	$a1, $a3, $t9
	or	$a1, $a1, $t1
	sw	$a1, 24($a2)
	sw	$t8, 36($a2)
	sw	$t6, 48($a2)
	mfhi	$a1
	bne	$a1, $zero, .LiegsDisplay_800D5B50_5D90
	addiu	$a2, $a2, 40
	addiu	$a2, $a2, 12
.LiegsDisplay_800D5B50_5D90:
	lui	$t9, 0xffff
	and	$a1, $v0, $t9
	or	$a1, $a1, $t5
	sw	$a1, 12($a2)
	and	$a1, $a3, $t9
	or	$a1, $a1, $t8
	sw	$a1, 24($a2)
	sw	$t2, 36($a2)
	sw	$t7, 48($a2)
	mfhi	$a1
	bne	$a1, $zero, .LiegsDisplay_800D5B50_5DC4
	addiu	$a2, $a2, 40
	addiu	$a2, $a2, 12
.LiegsDisplay_800D5B50_5DC4:
	lui	$t9, 0xffff
	and	$a1, $v0, $t9
	or	$a1, $a1, $t8
	sw	$a1, 12($a2)
	and	$a1, $a3, $t9
	or	$a1, $a1, $t6
	sw	$a1, 24($a2)
	sw	$t7, 36($a2)
	sw	$t3, 48($a2)
	lw	$t0, 8($a0)
	lw	$t1, 20($a0)
	lw	$t2, 32($a0)
	mfhi	$a1
	beq	$a1, $zero, .LiegsDisplay_800D5B50_5E04
	lw	$t3, 44($a0)
	lw	$t3, 8($a0)
.LiegsDisplay_800D5B50_5E04:
	sll	$a1, $t0, 0x10
	sra	$a1, $a1, 0x10
	sll	$v0, $t1, 0x10
	sra	$v0, $v0, 0x10
	sub	$a3, $v0, $a1
	sra	$a3, $a3, 0x1
	add	$t4, $a1, $a3
	sra	$a1, $t0, 0x10
	sra	$v0, $t1, 0x10
	sub	$v0, $v0, $a1
	beq	$v0, $zero, .LiegsDisplay_800D5B50_5E4C
	nop
	bgtz	$v0, .LiegsDisplay_800D5B50_5E44
	nop
	j	.LiegsDisplay_800D5B50_5E4C
	addi	$t4, $t4, -1
.LiegsDisplay_800D5B50_5E44:
	j	.LiegsDisplay_800D5B50_5E4C
	addi	$t4, $t4, 1
.LiegsDisplay_800D5B50_5E4C:
	andi	$t4, $t4, 0xffff
	sra	$a1, $t0, 0x10
	sra	$v0, $t1, 0x10
	sub	$a3, $v0, $a1
	sra	$a3, $a3, 0x1
	add	$at, $a1, $a3
	sll	$a1, $t0, 0x10
	sra	$a1, $a1, 0x10
	sll	$v0, $t1, 0x10
	sra	$v0, $v0, 0x10
	sub	$v0, $v0, $a1
	beq	$v0, $zero, .LiegsDisplay_800D5B50_5E98
	nop
	bgtz	$v0, .LiegsDisplay_800D5B50_5E90
	nop
	j	.LiegsDisplay_800D5B50_5E98
	addi	$at, $at, 1
.LiegsDisplay_800D5B50_5E90:
	j	.LiegsDisplay_800D5B50_5E98
	addi	$at, $at, -1
.LiegsDisplay_800D5B50_5E98:
	sll	$a1, $at, 0x10
	or	$t4, $t4, $a1
	sll	$a1, $t2, 0x10
	sra	$a1, $a1, 0x10
	sll	$v0, $t0, 0x10
	sra	$v0, $v0, 0x10
	sub	$a3, $v0, $a1
	sra	$a3, $a3, 0x1
	add	$t5, $a1, $a3
	sra	$a1, $t2, 0x10
	sra	$v0, $t0, 0x10
	sub	$v0, $v0, $a1
	beq	$v0, $zero, .LiegsDisplay_800D5B50_5EE8
	nop
	bgtz	$v0, .LiegsDisplay_800D5B50_5EE0
	nop
	j	.LiegsDisplay_800D5B50_5EE8
	addi	$t5, $t5, -1
.LiegsDisplay_800D5B50_5EE0:
	j	.LiegsDisplay_800D5B50_5EE8
	addi	$t5, $t5, 1
.LiegsDisplay_800D5B50_5EE8:
	andi	$t5, $t5, 0xffff
	sra	$a1, $t2, 0x10
	sra	$v0, $t0, 0x10
	sub	$a3, $v0, $a1
	sra	$a3, $a3, 0x1
	add	$at, $a1, $a3
	sll	$a1, $t2, 0x10
	sra	$a1, $a1, 0x10
	sll	$v0, $t0, 0x10
	sra	$v0, $v0, 0x10
	sub	$v0, $v0, $a1
	beq	$v0, $zero, .LiegsDisplay_800D5B50_5F34
	nop
	bgtz	$v0, .LiegsDisplay_800D5B50_5F2C
	nop
	j	.LiegsDisplay_800D5B50_5F34
	addi	$at, $at, 1
.LiegsDisplay_800D5B50_5F2C:
	j	.LiegsDisplay_800D5B50_5F34
	addi	$at, $at, -1
.LiegsDisplay_800D5B50_5F34:
	sll	$a1, $at, 0x10
	or	$t5, $t5, $a1
	sll	$a1, $t1, 0x10
	sra	$a1, $a1, 0x10
	sll	$v0, $t3, 0x10
	sra	$v0, $v0, 0x10
	sub	$a3, $v0, $a1
	sra	$a3, $a3, 0x1
	add	$t6, $a1, $a3
	sra	$a1, $t1, 0x10
	sra	$v0, $t3, 0x10
	sub	$v0, $v0, $a1
	beq	$v0, $zero, .LiegsDisplay_800D5B50_5F84
	nop
	bgtz	$v0, .LiegsDisplay_800D5B50_5F7C
	nop
	j	.LiegsDisplay_800D5B50_5F84
	addi	$t6, $t6, -1
.LiegsDisplay_800D5B50_5F7C:
	j	.LiegsDisplay_800D5B50_5F84
	addi	$t6, $t6, 1
.LiegsDisplay_800D5B50_5F84:
	andi	$t6, $t6, 0xffff
	sra	$a1, $t1, 0x10
	sra	$v0, $t3, 0x10
	sub	$a3, $v0, $a1
	sra	$a3, $a3, 0x1
	add	$at, $a1, $a3
	sll	$a1, $t1, 0x10
	sra	$a1, $a1, 0x10
	sll	$v0, $t3, 0x10
	sra	$v0, $v0, 0x10
	sub	$v0, $v0, $a1
	beq	$v0, $zero, .LiegsDisplay_800D5B50_5FD0
	nop
	bgtz	$v0, .LiegsDisplay_800D5B50_5FC8
	nop
	j	.LiegsDisplay_800D5B50_5FD0
	addi	$at, $at, 1
.LiegsDisplay_800D5B50_5FC8:
	j	.LiegsDisplay_800D5B50_5FD0
	addi	$at, $at, -1
.LiegsDisplay_800D5B50_5FD0:
	sll	$a1, $at, 0x10
	or	$t6, $t6, $a1
	sll	$a1, $t3, 0x10
	sra	$a1, $a1, 0x10
	sll	$v0, $t2, 0x10
	sra	$v0, $v0, 0x10
	sub	$a3, $v0, $a1
	sra	$a3, $a3, 0x1
	add	$t7, $a1, $a3
	sra	$a1, $t3, 0x10
	sra	$v0, $t2, 0x10
	sub	$v0, $v0, $a1
	beq	$v0, $zero, .LiegsDisplay_800D5B50_6020
	nop
	bgtz	$v0, .LiegsDisplay_800D5B50_6018
	nop
	j	.LiegsDisplay_800D5B50_6020
	addi	$t7, $t7, -1
.LiegsDisplay_800D5B50_6018:
	j	.LiegsDisplay_800D5B50_6020
	addi	$t7, $t7, 1
.LiegsDisplay_800D5B50_6020:
	andi	$t7, $t7, 0xffff
	sra	$a1, $t3, 0x10
	sra	$v0, $t2, 0x10
	sub	$a3, $v0, $a1
	sra	$a3, $a3, 0x1
	add	$at, $a1, $a3
	sll	$a1, $t3, 0x10
	sra	$a1, $a1, 0x10
	sll	$v0, $t2, 0x10
	sra	$v0, $v0, 0x10
	sub	$v0, $v0, $a1
	beq	$v0, $zero, .LiegsDisplay_800D5B50_606C
	nop
	bgtz	$v0, .LiegsDisplay_800D5B50_6064
	nop
	j	.LiegsDisplay_800D5B50_606C
	addi	$at, $at, 1
.LiegsDisplay_800D5B50_6064:
	j	.LiegsDisplay_800D5B50_606C
	addi	$at, $at, -1
.LiegsDisplay_800D5B50_606C:
	sll	$a1, $at, 0x10
	or	$t7, $t7, $a1
	mfhi	$a1
	beq	$a1, $zero, .LiegsDisplay_800D5B50_6124
	nop
	sll	$a1, $t1, 0x10
	sra	$a1, $a1, 0x10
	sll	$v0, $t2, 0x10
	sra	$v0, $v0, 0x10
	sub	$a3, $v0, $a1
	sra	$a3, $a3, 0x1
	add	$t8, $a1, $a3
	sra	$a1, $t1, 0x10
	sra	$v0, $t2, 0x10
	sub	$v0, $v0, $a1
	beq	$v0, $zero, .LiegsDisplay_800D5B50_60C8
	nop
	bgtz	$v0, .LiegsDisplay_800D5B50_60C0
	nop
	j	.LiegsDisplay_800D5B50_60C8
	addi	$t8, $t8, -1
.LiegsDisplay_800D5B50_60C0:
	j	.LiegsDisplay_800D5B50_60C8
	addi	$t8, $t8, 1
.LiegsDisplay_800D5B50_60C8:
	andi	$t8, $t8, 0xffff
	sra	$a1, $t1, 0x10
	sra	$v0, $t2, 0x10
	sub	$a3, $v0, $a1
	sra	$a3, $a3, 0x1
	add	$at, $a1, $a3
	sll	$a1, $t1, 0x10
	sra	$a1, $a1, 0x10
	sll	$v0, $t2, 0x10
	sra	$v0, $v0, 0x10
	sub	$v0, $v0, $a1
	beq	$v0, $zero, .LiegsDisplay_800D5B50_6114
	nop
	bgtz	$v0, .LiegsDisplay_800D5B50_610C
	nop
	j	.LiegsDisplay_800D5B50_6114
	addi	$at, $at, 1
.LiegsDisplay_800D5B50_610C:
	j	.LiegsDisplay_800D5B50_6114
	addi	$at, $at, -1
.LiegsDisplay_800D5B50_6114:
	sll	$a1, $at, 0x10
	or	$t8, $t8, $a1
	j	.LiegsDisplay_800D5B50_62F8
	nop
.LiegsDisplay_800D5B50_6124:
	sll	$a1, $t0, 0x10
	sra	$a1, $a1, 0x10
	sll	$v0, $t3, 0x10
	sra	$v0, $v0, 0x10
	sub	$a3, $v0, $a1
	sra	$a3, $a3, 0x1
	add	$fp, $a1, $a3
	sra	$a1, $t0, 0x10
	sra	$v0, $t3, 0x10
	sub	$v0, $v0, $a1
	beq	$v0, $zero, .LiegsDisplay_800D5B50_616C
	nop
	bgtz	$v0, .LiegsDisplay_800D5B50_6164
	nop
	j	.LiegsDisplay_800D5B50_616C
	addi	$fp, $fp, -1
.LiegsDisplay_800D5B50_6164:
	j	.LiegsDisplay_800D5B50_616C
	addi	$fp, $fp, 1
.LiegsDisplay_800D5B50_616C:
	andi	$fp, $fp, 0xffff
	sra	$a1, $t0, 0x10
	sra	$v0, $t3, 0x10
	sub	$a3, $v0, $a1
	sra	$a3, $a3, 0x1
	add	$at, $a1, $a3
	sll	$a1, $t0, 0x10
	sra	$a1, $a1, 0x10
	sll	$v0, $t3, 0x10
	sra	$v0, $v0, 0x10
	sub	$v0, $v0, $a1
	beq	$v0, $zero, .LiegsDisplay_800D5B50_61B8
	nop
	bgtz	$v0, .LiegsDisplay_800D5B50_61B0
	nop
	j	.LiegsDisplay_800D5B50_61B8
	addi	$at, $at, 1
.LiegsDisplay_800D5B50_61B0:
	j	.LiegsDisplay_800D5B50_61B8
	addi	$at, $at, -1
.LiegsDisplay_800D5B50_61B8:
	sll	$a1, $at, 0x10
	or	$fp, $fp, $a1
	sll	$a1, $t1, 0x10
	sra	$a1, $a1, 0x10
	sll	$v0, $t2, 0x10
	sra	$v0, $v0, 0x10
	sub	$a3, $v0, $a1
	sra	$a3, $a3, 0x1
	add	$s7, $a1, $a3
	sra	$a1, $t1, 0x10
	sra	$v0, $t2, 0x10
	sub	$v0, $v0, $a1
	beq	$v0, $zero, .LiegsDisplay_800D5B50_6208
	nop
	bgtz	$v0, .LiegsDisplay_800D5B50_6200
	nop
	j	.LiegsDisplay_800D5B50_6208
	addi	$s7, $s7, -1
.LiegsDisplay_800D5B50_6200:
	j	.LiegsDisplay_800D5B50_6208
	addi	$s7, $s7, 1
.LiegsDisplay_800D5B50_6208:
	andi	$s7, $s7, 0xffff
	sra	$a1, $t1, 0x10
	sra	$v0, $t2, 0x10
	sub	$a3, $v0, $a1
	sra	$a3, $a3, 0x1
	add	$at, $a1, $a3
	sll	$a1, $t1, 0x10
	sra	$a1, $a1, 0x10
	sll	$v0, $t2, 0x10
	sra	$v0, $v0, 0x10
	sub	$v0, $v0, $a1
	beq	$v0, $zero, .LiegsDisplay_800D5B50_6254
	nop
	bgtz	$v0, .LiegsDisplay_800D5B50_624C
	nop
	j	.LiegsDisplay_800D5B50_6254
	addi	$at, $at, 1
.LiegsDisplay_800D5B50_624C:
	j	.LiegsDisplay_800D5B50_6254
	addi	$at, $at, -1
.LiegsDisplay_800D5B50_6254:
	sll	$a1, $at, 0x10
	or	$s7, $s7, $a1
	sll	$a1, $fp, 0x10
	sra	$a1, $a1, 0x10
	sll	$v0, $s7, 0x10
	sra	$v0, $v0, 0x10
	sub	$a3, $v0, $a1
	sra	$a3, $a3, 0x1
	add	$t8, $a1, $a3
	sra	$a1, $fp, 0x10
	sra	$v0, $s7, 0x10
	sub	$v0, $v0, $a1
	beq	$v0, $zero, .LiegsDisplay_800D5B50_62A4
	nop
	bgtz	$v0, .LiegsDisplay_800D5B50_629C
	nop
	j	.LiegsDisplay_800D5B50_62A4
	addi	$t8, $t8, -1
.LiegsDisplay_800D5B50_629C:
	j	.LiegsDisplay_800D5B50_62A4
	addi	$t8, $t8, 1
.LiegsDisplay_800D5B50_62A4:
	andi	$t8, $t8, 0xffff
	sra	$a1, $fp, 0x10
	sra	$v0, $s7, 0x10
	sub	$a3, $v0, $a1
	sra	$a3, $a3, 0x1
	add	$at, $a1, $a3
	sll	$a1, $fp, 0x10
	sra	$a1, $a1, 0x10
	sll	$v0, $s7, 0x10
	sra	$v0, $v0, 0x10
	sub	$v0, $v0, $a1
	beq	$v0, $zero, .LiegsDisplay_800D5B50_62F0
	nop
	bgtz	$v0, .LiegsDisplay_800D5B50_62E8
	nop
	j	.LiegsDisplay_800D5B50_62F0
	addi	$at, $at, 1
.LiegsDisplay_800D5B50_62E8:
	j	.LiegsDisplay_800D5B50_62F0
	addi	$at, $at, -1
.LiegsDisplay_800D5B50_62F0:
	sll	$a1, $at, 0x10
	or	$t8, $t8, $a1
.LiegsDisplay_800D5B50_62F8:
	lw	$s0, 4($a0)
	lw	$s1, 16($a0)
	lw	$s2, 28($a0)
	mfhi	$a1
	beq	$a1, $zero, .LiegsDisplay_800D5B50_6314
	lw	$a3, 40($a0)
	lw	$a3, 4($a0)
.LiegsDisplay_800D5B50_6314:
	lui	$s5, 0xff
	and	$a1, $s0, $s5
	and	$v0, $s1, $s5
	add	$a1, $a1, $v0
	srl	$a1, $a1, 0x1
	and	$s5, $a1, $s5
	lui	$at, 0xff00
	and	$v0, $s0, $at
	or	$s5, $s5, $v0
	andi	$a1, $s0, 0xff00
	andi	$v0, $s1, 0xff00
	add	$a1, $a1, $v0
	srl	$a1, $a1, 0x1
	andi	$a1, $a1, 0xff00
	or	$s5, $s5, $a1
	andi	$a1, $s0, 0xff
	andi	$v0, $s1, 0xff
	add	$a1, $a1, $v0
	srl	$a1, $a1, 0x1
	andi	$a1, $a1, 0xff
	or	$s5, $s5, $a1
	lui	$v1, 0xff
	and	$a1, $s0, $v1
	and	$v0, $s2, $v1
	add	$a1, $a1, $v0
	srl	$a1, $a1, 0x1
	and	$v1, $a1, $v1
	lui	$at, 0xff00
	and	$v0, $s0, $at
	or	$v1, $v1, $v0
	andi	$a1, $s0, 0xff00
	andi	$v0, $s2, 0xff00
	add	$a1, $a1, $v0
	srl	$a1, $a1, 0x1
	andi	$a1, $a1, 0xff00
	or	$v1, $v1, $a1
	andi	$a1, $s0, 0xff
	andi	$v0, $s2, 0xff
	add	$a1, $a1, $v0
	srl	$a1, $a1, 0x1
	andi	$a1, $a1, 0xff
	or	$v1, $v1, $a1
	lui	$s7, 0xff
	and	$a1, $s1, $s7
	and	$v0, $a3, $s7
	add	$a1, $a1, $v0
	srl	$a1, $a1, 0x1
	and	$s7, $a1, $s7
	lui	$at, 0xff00
	and	$v0, $s1, $at
	or	$s7, $s7, $v0
	andi	$a1, $s1, 0xff00
	andi	$v0, $a3, 0xff00
	add	$a1, $a1, $v0
	srl	$a1, $a1, 0x1
	andi	$a1, $a1, 0xff00
	or	$s7, $s7, $a1
	andi	$a1, $s1, 0xff
	andi	$v0, $a3, 0xff
	add	$a1, $a1, $v0
	srl	$a1, $a1, 0x1
	andi	$a1, $a1, 0xff
	or	$s7, $s7, $a1
	lui	$fp, 0xff
	and	$a1, $s2, $fp
	and	$v0, $a3, $fp
	add	$a1, $a1, $v0
	srl	$a1, $a1, 0x1
	and	$fp, $a1, $fp
	lui	$at, 0xff00
	and	$v0, $s2, $at
	or	$fp, $fp, $v0
	andi	$a1, $s2, 0xff00
	andi	$v0, $a3, 0xff00
	add	$a1, $a1, $v0
	srl	$a1, $a1, 0x1
	andi	$a1, $a1, 0xff00
	or	$fp, $fp, $a1
	andi	$a1, $s2, 0xff
	andi	$v0, $a3, 0xff
	add	$a1, $a1, $v0
	srl	$a1, $a1, 0x1
	andi	$a1, $a1, 0xff
	or	$fp, $fp, $a1
	mfhi	$a1
	beq	$a1, $zero, .LiegsDisplay_800D5B50_64CC
	nop
	lui	$t9, 0xff
	and	$a1, $s1, $t9
	and	$v0, $s2, $t9
	add	$a1, $a1, $v0
	srl	$a1, $a1, 0x1
	and	$t9, $a1, $t9
	lui	$at, 0xff00
	and	$v0, $s1, $at
	or	$t9, $t9, $v0
	andi	$a1, $s1, 0xff00
	andi	$v0, $s2, 0xff00
	add	$a1, $a1, $v0
	srl	$a1, $a1, 0x1
	andi	$a1, $a1, 0xff00
	or	$t9, $t9, $a1
	andi	$a1, $s1, 0xff
	andi	$v0, $s2, 0xff
	add	$a1, $a1, $v0
	srl	$a1, $a1, 0x1
	andi	$a1, $a1, 0xff
	or	$t9, $t9, $a1
	j	.LiegsDisplay_800D5B50_65D8
	nop
.LiegsDisplay_800D5B50_64CC:
	mtc2	$s5, $25
	mtc2	$v1, $26
	lui	$s5, 0xff
	and	$a1, $s0, $s5
	and	$v0, $a3, $s5
	add	$a1, $a1, $v0
	srl	$a1, $a1, 0x1
	and	$s5, $a1, $s5
	lui	$at, 0xff00
	and	$v0, $s0, $at
	or	$s5, $s5, $v0
	andi	$a1, $s0, 0xff00
	andi	$v0, $a3, 0xff00
	add	$a1, $a1, $v0
	srl	$a1, $a1, 0x1
	andi	$a1, $a1, 0xff00
	or	$s5, $s5, $a1
	andi	$a1, $s0, 0xff
	andi	$v0, $a3, 0xff
	add	$a1, $a1, $v0
	srl	$a1, $a1, 0x1
	andi	$a1, $a1, 0xff
	or	$s5, $s5, $a1
	lui	$v1, 0xff
	and	$a1, $s1, $v1
	and	$v0, $s2, $v1
	add	$a1, $a1, $v0
	srl	$a1, $a1, 0x1
	and	$v1, $a1, $v1
	lui	$at, 0xff00
	and	$v0, $s1, $at
	or	$v1, $v1, $v0
	andi	$a1, $s1, 0xff00
	andi	$v0, $s2, 0xff00
	add	$a1, $a1, $v0
	srl	$a1, $a1, 0x1
	andi	$a1, $a1, 0xff00
	or	$v1, $v1, $a1
	andi	$a1, $s1, 0xff
	andi	$v0, $s2, 0xff
	add	$a1, $a1, $v0
	srl	$a1, $a1, 0x1
	andi	$a1, $a1, 0xff
	or	$v1, $v1, $a1
	lui	$t9, 0xff
	and	$a1, $s5, $t9
	and	$v0, $v1, $t9
	add	$a1, $a1, $v0
	srl	$a1, $a1, 0x1
	and	$t9, $a1, $t9
	lui	$at, 0xff00
	and	$v0, $s5, $at
	or	$t9, $t9, $v0
	andi	$a1, $s5, 0xff00
	andi	$v0, $v1, 0xff00
	add	$a1, $a1, $v0
	srl	$a1, $a1, 0x1
	andi	$a1, $a1, 0xff00
	or	$t9, $t9, $a1
	andi	$a1, $s5, 0xff
	andi	$v0, $v1, 0xff
	add	$a1, $a1, $v0
	srl	$a1, $a1, 0x1
	andi	$a1, $a1, 0xff
	or	$t9, $t9, $a1
	mfc2	$s5, $25
	mfc2	$v1, $26
.LiegsDisplay_800D5B50_65D8:
	addu	$a1, $zero, $zero
	lui	$v0, 0x800
	nor	$at, $v0, $zero
	beq	$a1, $zero, .LiegsDisplay_800D5B50_65F0
	and	$s0, $s0, $at
	addu	$v0, $zero, $zero
.LiegsDisplay_800D5B50_65F0:
	or	$s0, $s0, $v0
	sw	$s0, 4($s3)
	sw	$t0, 8($s3)
	sw	$s5, 16($s3)
	sw	$t4, 20($s3)
	sw	$v1, 28($s3)
	sw	$t5, 32($s3)
	sw	$t9, 40($s3)
	sw	$t8, 44($s3)
	lui	$s6, 0x1f80
	lw	$s6, 16($s6)
	nop
	andi	$a1, $s6, 0xfffc
	addu	$a1, $a1, $s4
	lw	$v0, 0($a1)
	nop
	sw	$v0, 0($s3)
	addiu	$v0, $zero, 12
	sb	$v0, 3($s3)
	sw	$s3, 0($a1)
	sb	$zero, 3($a1)
	lw	$a1, 16($sp)
	nop
	addu	$v0, $a1, $sp
	sw	$s3, 0($v0)
	addiu	$a1, $a1, 4
	sw	$a1, 16($sp)
	lui	$a1, 0x800
	and	$a1, $a1, $s0
	bne	$a1, $zero, .LiegsDisplay_800D5B50_667C
	nop
	addiu	$a1, $zero, 9
	sb	$a1, 3($s3)
	j	.LiegsDisplay_800D5B50_6680
	addiu	$s3, $s3, 40
.LiegsDisplay_800D5B50_667C:
	addiu	$s3, $s3, 52
.LiegsDisplay_800D5B50_6680:
	mfhi	$a1
	lui	$v0, 0x800
	nor	$at, $v0, $zero
	beq	$a1, $zero, .LiegsDisplay_800D5B50_6698
	and	$s5, $s5, $at
	addu	$v0, $zero, $zero
.LiegsDisplay_800D5B50_6698:
	or	$s5, $s5, $v0
	sw	$s5, 4($s3)
	sw	$t4, 8($s3)
	sw	$s1, 16($s3)
	sw	$t1, 20($s3)
	sw	$t9, 28($s3)
	sw	$t8, 32($s3)
	sw	$s7, 40($s3)
	sw	$t6, 44($s3)
	lui	$s6, 0x1f80
	lw	$s6, 20($s6)
	nop
	andi	$a1, $s6, 0xfffc
	addu	$a1, $a1, $s4
	lw	$v0, 0($a1)
	nop
	sw	$v0, 0($s3)
	addiu	$v0, $zero, 12
	sb	$v0, 3($s3)
	sw	$s3, 0($a1)
	sb	$zero, 3($a1)
	lw	$a1, 16($sp)
	nop
	addu	$v0, $a1, $sp
	sw	$s3, 0($v0)
	addiu	$a1, $a1, 4
	sw	$a1, 16($sp)
	lui	$a1, 0x800
	and	$a1, $a1, $s5
	bne	$a1, $zero, .LiegsDisplay_800D5B50_6724
	nop
	addiu	$a1, $zero, 9
	sb	$a1, 3($s3)
	j	.LiegsDisplay_800D5B50_6728
	addiu	$s3, $s3, 40
.LiegsDisplay_800D5B50_6724:
	addiu	$s3, $s3, 52
.LiegsDisplay_800D5B50_6728:
	mfhi	$a1
	lui	$v0, 0x800
	nor	$at, $v0, $zero
	beq	$a1, $zero, .LiegsDisplay_800D5B50_6740
	and	$v1, $v1, $at
	addu	$v0, $zero, $zero
.LiegsDisplay_800D5B50_6740:
	or	$v1, $v1, $v0
	sw	$v1, 4($s3)
	sw	$t5, 8($s3)
	sw	$t9, 16($s3)
	sw	$t8, 20($s3)
	sw	$s2, 28($s3)
	sw	$t2, 32($s3)
	sw	$fp, 40($s3)
	sw	$t7, 44($s3)
	lui	$s6, 0x1f80
	lw	$s6, 24($s6)
	nop
	andi	$a1, $s6, 0xfffc
	addu	$a1, $a1, $s4
	lw	$v0, 0($a1)
	nop
	sw	$v0, 0($s3)
	addiu	$v0, $zero, 12
	sb	$v0, 3($s3)
	sw	$s3, 0($a1)
	sb	$zero, 3($a1)
	lw	$a1, 16($sp)
	nop
	addu	$v0, $a1, $sp
	sw	$s3, 0($v0)
	addiu	$a1, $a1, 4
	sw	$a1, 16($sp)
	lui	$a1, 0x800
	and	$a1, $a1, $v1
	bne	$a1, $zero, .LiegsDisplay_800D5B50_67CC
	nop
	addiu	$a1, $zero, 9
	sb	$a1, 3($s3)
	j	.LiegsDisplay_800D5B50_67D0
	addiu	$s3, $s3, 40
.LiegsDisplay_800D5B50_67CC:
	addiu	$s3, $s3, 52
.LiegsDisplay_800D5B50_67D0:
	mfhi	$a1
	bne	$a1, $zero, .LiegsDisplay_800D5B50_6880
	nop
	lui	$v0, 0x800
	nor	$at, $v0, $zero
	beq	$a1, $zero, .LiegsDisplay_800D5B50_67F0
	and	$t9, $t9, $at
	addu	$v0, $zero, $zero
.LiegsDisplay_800D5B50_67F0:
	or	$t9, $t9, $v0
	sw	$t9, 4($s3)
	sw	$t8, 8($s3)
	sw	$s7, 16($s3)
	sw	$t6, 20($s3)
	sw	$fp, 28($s3)
	sw	$t7, 32($s3)
	sw	$a3, 40($s3)
	sw	$t3, 44($s3)
	lui	$s6, 0x1f80
	lw	$s6, 28($s6)
	nop
	andi	$a1, $s6, 0xfffc
	addu	$a1, $a1, $s4
	lw	$v0, 0($a1)
	nop
	sw	$v0, 0($s3)
	addiu	$v0, $zero, 12
	sb	$v0, 3($s3)
	sw	$s3, 0($a1)
	sb	$zero, 3($a1)
	lw	$a1, 16($sp)
	nop
	addu	$v0, $a1, $sp
	sw	$s3, 0($v0)
	addiu	$a1, $a1, 4
	sw	$a1, 16($sp)
	lui	$a1, 0x800
	and	$a1, $a1, $t9
	bne	$a1, $zero, .LiegsDisplay_800D5B50_687C
	nop
	addiu	$a1, $zero, 9
	sb	$a1, 3($s3)
	j	.LiegsDisplay_800D5B50_6880
	addiu	$s3, $s3, 40
.LiegsDisplay_800D5B50_687C:
	addiu	$s3, $s3, 52
.LiegsDisplay_800D5B50_6880:
	lw	$a3, 80($sp)
	lw	$a2, 16($sp)
	andi	$at, $a3, 0xff
	beq	$at, $zero, .LiegsDisplay_800D5B50_690C
	srl	$a2, $a2, 0x2
	addu	$v1, $sp, $zero
.LiegsDisplay_800D5B50_6898:
	beq	$a2, $zero, .LiegsDisplay_800D5B50_690C
	lw	$a0, 0($v1)
	nop
	lw	$t7, 4($a0)
	lwc2	$12, 8($a0)
	lwc2	$13, 20($a0)
	lwc2	$14, 32($a0)
	lw	$t3, 44($a0)
	lui	$t6, 0x800
	and	$t7, $t7, $t6
	xor	$t7, $t7, $zero
	sltiu	$t7, $t7, 1
	jal	iegsDisplay_800D5824
	nop
	beq	$v0, $zero, .LiegsDisplay_800D5B50_68F0
	nop
	jal	iegsDisplay_800D5B50
	nop
.LiegsDisplay_800D5B50_68E0:
	lw	$a3, 80($sp)
	addi	$a2, $a2, -1
	j	.LiegsDisplay_800D5B50_6898
	addiu	$v1, $v1, 4
.LiegsDisplay_800D5B50_68F0:
	andi	$at, $a3, 0x2000
	beq	$at, $zero, .LiegsDisplay_800D5B50_68E0
	nop
	jal	iegsDisplay_800D7110
	nop
	j	.LiegsDisplay_800D5B50_68E0
	nop
.LiegsDisplay_800D5B50_690C:
	lw	$a3, 80($sp)
	lw	$v1, 76($sp)
	lw	$a2, 72($sp)
	lw	$a1, 68($sp)
	lw	$a0, 64($sp)
	lw	$fp, 60($sp)
	lw	$ra, 56($sp)
	lw	$s0, 52($sp)
	lw	$s7, 48($sp)
	lw	$s6, 44($sp)
	lw	$s5, 40($sp)
	lw	$s4, 36($sp)
	lw	$s2, 28($sp)
	lw	$s1, 24($sp)
	addiu	$sp, $sp, 84
	jr	$ra
	nop
.LiegsDisplay_800D5B50_6950:
	lui	$at, 0x8011
	sw	$s3, 25756($at)
	j	.LiegsDisplay_800D5B50_690C
	nop				# 0x800D695C: jump delay slot
	.end	iegsDisplay_800D5B50
