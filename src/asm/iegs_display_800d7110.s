# iegsDisplay_800D7110 - retail SCUS_942.40 0x800D7110, 1284 bytes (AUTHORED name (prototype static, no SIPHON.MAP entry))
#
# Judged hand-written assembly: part of the hand-written GTE display module (the same module Syphon Filter 3 matched as
# hand-written assembly). SF1 evidence (agents/_wip/integrator/asm/evid_sf1.py, calibrated over the C-matched SF1
# functions; trapping add/addi/sub/neg occur in 0 of them): trap=36@0x800D715C,0x800D7194,0x800D719C,0x800D71A8|at_arith=7@0x800D72B4,0x800D72E0,0x800D72E8,0x800D7350|bgez0=0|t-no-v1=False|addi_sp=0|gte=0|calls=1|frame=True|nonABI_inputs=['$19', '$20']|first=addiu $29,$29,-84
# Converted from the SF1 retail disassembly with a dis2s.py port (labels, ABI register names, GTE command names,
# named call targets); per-instruction commentary still to be added.
# Matched as an assembly source file (user decision 2026-12-03 10:44, second).
# SYMS: iegsDisplay_800D7110=0x800D7110
	.set	noreorder
	.set	noat
	.text
	.globl	iegsDisplay_800D7110
	.ent	iegsDisplay_800D7110
iegsDisplay_800D7110:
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
	lbu	$a1, 7($a0)
	nop
	andi	$a1, $a1, 0x8
	beq	$a1, $zero, .LiegsDisplay_800D7110_75D0
	nop
	sb	$zero, 3($a0)
	lhu	$t0, 12($a0)
	lhu	$t1, 24($a0)
	lhu	$t2, 36($a0)
	lhu	$t3, 48($a0)
	andi	$a1, $t2, 0xff
	andi	$v0, $t0, 0xff
	sub	$a3, $a1, $v0
	sra	$a3, $a3, 0x1
	sub	$t5, $a1, $a3
	srl	$a1, $t2, 0x8
	srl	$v0, $t0, 0x8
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
	addu	$a2, $s3, $zero
	lw	$v0, 12($a0)
	lw	$a3, 24($a0)
	lui	$t9, 0xffff
	and	$a1, $v0, $t9
	or	$a1, $a1, $t0
	sw	$a1, 12($a2)
	and	$a1, $a3, $t9
	or	$a1, $a1, $t1
	sw	$a1, 24($a2)
	sw	$t5, 36($a2)
	sw	$t6, 48($a2)
	addiu	$a2, $a2, 52
	lui	$t9, 0xffff
	and	$a1, $v0, $t9
	or	$a1, $a1, $t5
	sw	$a1, 12($a2)
	and	$a1, $a3, $t9
	or	$a1, $a1, $t6
	sw	$a1, 24($a2)
	sw	$t2, 36($a2)
	sw	$t3, 48($a2)
	addiu	$a2, $a2, 52
	lw	$t0, 8($a0)
	lw	$t1, 20($a0)
	lw	$t2, 32($a0)
	lw	$t3, 44($a0)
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
	beq	$v0, $zero, .LiegsDisplay_800D7110_72A0
	nop
	bgtz	$v0, .LiegsDisplay_800D7110_7298
	nop
	j	.LiegsDisplay_800D7110_72A0
	addi	$t5, $t5, -1
.LiegsDisplay_800D7110_7298:
	j	.LiegsDisplay_800D7110_72A0
	addi	$t5, $t5, 1
.LiegsDisplay_800D7110_72A0:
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
	beq	$v0, $zero, .LiegsDisplay_800D7110_72EC
	nop
	bgtz	$v0, .LiegsDisplay_800D7110_72E4
	nop
	j	.LiegsDisplay_800D7110_72EC
	addi	$at, $at, 1
.LiegsDisplay_800D7110_72E4:
	j	.LiegsDisplay_800D7110_72EC
	addi	$at, $at, -1
.LiegsDisplay_800D7110_72EC:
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
	beq	$v0, $zero, .LiegsDisplay_800D7110_733C
	nop
	bgtz	$v0, .LiegsDisplay_800D7110_7334
	nop
	j	.LiegsDisplay_800D7110_733C
	addi	$t6, $t6, -1
.LiegsDisplay_800D7110_7334:
	j	.LiegsDisplay_800D7110_733C
	addi	$t6, $t6, 1
.LiegsDisplay_800D7110_733C:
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
	beq	$v0, $zero, .LiegsDisplay_800D7110_7388
	nop
	bgtz	$v0, .LiegsDisplay_800D7110_7380
	nop
	j	.LiegsDisplay_800D7110_7388
	addi	$at, $at, 1
.LiegsDisplay_800D7110_7380:
	j	.LiegsDisplay_800D7110_7388
	addi	$at, $at, -1
.LiegsDisplay_800D7110_7388:
	sll	$a1, $at, 0x10
	or	$t6, $t6, $a1
	lw	$s0, 4($a0)
	lw	$s1, 16($a0)
	lw	$s2, 28($a0)
	lw	$a3, 40($a0)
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
	addu	$a1, $zero, $zero
	lui	$v0, 0x800
	nor	$at, $v0, $zero
	beq	$a1, $zero, .LiegsDisplay_800D7110_7460
	and	$s0, $s0, $at
	addu	$v0, $zero, $zero
.LiegsDisplay_800D7110_7460:
	or	$s0, $s0, $v0
	sw	$s0, 4($s3)
	sw	$t0, 8($s3)
	sw	$s1, 16($s3)
	sw	$t1, 20($s3)
	sw	$v1, 28($s3)
	sw	$t5, 32($s3)
	sw	$s7, 40($s3)
	sw	$t6, 44($s3)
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
	bne	$a1, $zero, .LiegsDisplay_800D7110_74EC
	nop
	addiu	$a1, $zero, 9
	sb	$a1, 3($s3)
	j	.LiegsDisplay_800D7110_74F0
	addiu	$s3, $s3, 40
.LiegsDisplay_800D7110_74EC:
	addiu	$s3, $s3, 52
.LiegsDisplay_800D7110_74F0:
	addu	$a1, $zero, $zero
	lui	$v0, 0x800
	nor	$at, $v0, $zero
	beq	$a1, $zero, .LiegsDisplay_800D7110_7508
	and	$v1, $v1, $at
	addu	$v0, $zero, $zero
.LiegsDisplay_800D7110_7508:
	or	$v1, $v1, $v0
	sw	$v1, 4($s3)
	sw	$t5, 8($s3)
	sw	$s7, 16($s3)
	sw	$t6, 20($s3)
	sw	$s2, 28($s3)
	sw	$t2, 32($s3)
	sw	$a3, 40($s3)
	sw	$t3, 44($s3)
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
	and	$a1, $a1, $v1
	bne	$a1, $zero, .LiegsDisplay_800D7110_7594
	nop
	addiu	$a1, $zero, 9
	sb	$a1, 3($s3)
	j	.LiegsDisplay_800D7110_7598
	addiu	$s3, $s3, 40
.LiegsDisplay_800D7110_7594:
	addiu	$s3, $s3, 52
.LiegsDisplay_800D7110_7598:
	lw	$a3, 80($sp)
	lw	$a2, 16($sp)
	andi	$at, $a3, 0xff
	beq	$at, $zero, .LiegsDisplay_800D7110_75D0
	srl	$a2, $a2, 0x2
	addu	$v1, $sp, $zero
.LiegsDisplay_800D7110_75B0:
	beq	$a2, $zero, .LiegsDisplay_800D7110_75D0
	lw	$a0, 0($v1)
	jal	iegsDisplay_800D7110
	nop
	lw	$a3, 80($sp)
	addi	$a2, $a2, -1
	j	.LiegsDisplay_800D7110_75B0
	addiu	$v1, $v1, 4
.LiegsDisplay_800D7110_75D0:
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
	.end	iegsDisplay_800D7110
