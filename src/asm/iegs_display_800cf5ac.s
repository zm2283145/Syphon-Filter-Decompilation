# iegsDisplay_800CF5AC - retail SCUS_942.40 0x800CF5AC, 464 bytes (AUTHORED name (prototype static, no SIPHON.MAP entry))
#
# Judged hand-written assembly: part of the hand-written GTE display module (the same module Syphon Filter 3 matched as
# hand-written assembly). SF1 evidence (agents/_wip/integrator/asm/evid_sf1.py, calibrated over the C-matched SF1
# functions; trapping add/addi/sub/neg occur in 0 of them): trap=9@0x800CF608,0x800CF614,0x800CF634,0x800CF6E0|at_arith=7@0x800CF650,0x800CF660,0x800CF67C,0x800CF68C|bgez0=0|t-no-v1=False|addi_sp=0|gte=0|calls=0|frame=True|nonABI_inputs=[]|first=addiu $29,$29,-108
# Converted from the SF1 retail disassembly with a dis2s.py port (labels, ABI register names, GTE command names,
# named call targets); per-instruction commentary still to be added.
# Matched as an assembly source file (user decision 2026-12-03 10:44, second).
	.set	noreorder
	.set	noat
	.text
	.globl	iegsDisplay_800CF5AC
	.ent	iegsDisplay_800CF5AC
iegsDisplay_800CF5AC:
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
	lhu	$s7, 4($a0)
	addiu	$s1, $a0, 24
	addu	$s0, $zero, $zero
	addu	$s2, $zero, $zero
	ori	$s3, $zero, 0xffff
	addu	$s4, $zero, $zero
.LiegsDisplay_800CF5AC_F5F0:
	lw	$v1, 0($s1)
	nop
	addu	$t0, $v1, $zero
	srl	$fp, $t0, 0x10
	andi	$fp, $fp, 0x1f
	andi	$t1, $fp, 0xf
	addi	$t1, $t1, -6
	bgez	$t1, .LiegsDisplay_800CF5AC_F618
	nop
	addi	$fp, $fp, 6
.LiegsDisplay_800CF5AC_F618:
	beq	$s2, $zero, .LiegsDisplay_800CF5AC_F628
	nop
	bne	$s2, $fp, .LiegsDisplay_800CF5AC_F76C
	nop
.LiegsDisplay_800CF5AC_F628:
	addu	$s2, $fp, $zero
	srl	$fp, $t0, 0x18
	andi	$fp, $fp, 0x7f
	addi	$fp, $fp, 480
	beq	$s0, $zero, .LiegsDisplay_800CF5AC_F648
	nop
	bne	$s0, $fp, .LiegsDisplay_800CF5AC_F774
	nop
.LiegsDisplay_800CF5AC_F648:
	addu	$s0, $fp, $zero
	andi	$t0, $t0, 0xffff
	slt	$at, $s4, $t0
	beq	$at, $zero, .LiegsDisplay_800CF5AC_F660
	nop
	addu	$s4, $t0, $zero
.LiegsDisplay_800CF5AC_F660:
	slt	$at, $s3, $t0
	bne	$at, $zero, .LiegsDisplay_800CF5AC_F670
	nop
	addu	$s3, $t0, $zero
.LiegsDisplay_800CF5AC_F670:
	lw	$t1, 4($s1)
	nop
	andi	$t0, $t1, 0xffff
	slt	$at, $s4, $t0
	beq	$at, $zero, .LiegsDisplay_800CF5AC_F68C
	nop
	addu	$s4, $t0, $zero
.LiegsDisplay_800CF5AC_F68C:
	slt	$at, $s3, $t0
	bne	$at, $zero, .LiegsDisplay_800CF5AC_F69C
	nop
	addu	$s3, $t0, $zero
.LiegsDisplay_800CF5AC_F69C:
	srl	$t1, $t1, 0x10
	andi	$t0, $t1, 0xffff
	slt	$at, $s4, $t0
	beq	$at, $zero, .LiegsDisplay_800CF5AC_F6B4
	nop
	addu	$s4, $t0, $zero
.LiegsDisplay_800CF5AC_F6B4:
	slt	$at, $s3, $t0
	bne	$at, $zero, .LiegsDisplay_800CF5AC_F6C4
	nop
	addu	$s3, $t0, $zero
.LiegsDisplay_800CF5AC_F6C4:
	addiu	$s7, $s7, -1
	bgtz	$s7, .LiegsDisplay_800CF5AC_F5F0
	addiu	$s1, $s1, 16
	addu	$v0, $zero, $zero
	sll	$t2, $s2, 0x6
	andi	$t0, $s3, 0xff
	srl	$t0, $t0, 0x1
	add	$t1, $t2, $t0
	sh	$t1, 0($a1)
	srl	$t0, $s3, 0x8
	slti	$at, $s2, 16
	bne	$at, $zero, .LiegsDisplay_800CF5AC_F6FC
	nop
	addi	$t0, $t0, 256
.LiegsDisplay_800CF5AC_F6FC:
	sh	$t0, 2($a1)
	andi	$t1, $s3, 0xff
	andi	$t2, $s4, 0xff
	sub	$t2, $t2, $t1
	addi	$t2, $t2, 1
	srl	$t2, $t2, 0x1
	sh	$t2, 4($a1)
	srl	$t0, $s3, 0x8
	srl	$t1, $s4, 0x8
	sub	$t1, $t1, $t0
	addi	$t1, $t1, 1
	sh	$t1, 6($a1)
	addiu	$t0, $zero, 768
	sh	$t0, 8($a1)
	sh	$s0, 10($a1)
.LiegsDisplay_800CF5AC_F738:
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
.LiegsDisplay_800CF5AC_F76C:
	j	.LiegsDisplay_800CF5AC_F738
	addiu	$v0, $zero, 1
.LiegsDisplay_800CF5AC_F774:
	j	.LiegsDisplay_800CF5AC_F738
	addiu	$v0, $zero, 2
	.end	iegsDisplay_800CF5AC
