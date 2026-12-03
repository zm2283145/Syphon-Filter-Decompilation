# iegsDisplay_800D3D50 - retail SCUS_942.40 0x800D3D50, 420 bytes (AUTHORED name (prototype static, no SIPHON.MAP entry))
#
# Ported from the Syphon Filter 3 match (iegs_display_8001dd04.s); SF1 has no 10-instruction range check of the SF3 version, keeps its word at offset 4 and sets extra bits before the halfword store.
# Judged hand-written assembly: part of the hand-written GTE display module between gCollidePolys and
# EGSDisplaySortDamage - non-ABI register interfaces (arguments/results in t-registers, $at used freely), raw cop2
# (GTE) commands with explicit pipeline nops, trapping add/sub, frames that save s-registers from 0($sp) without the
# argument home area gcc 2.7.2 always reserves, and unfilled delay slots.
# SF1 evidence (agents/_wip/integrator/asm/evid_sf1.py, calibrated over the C-matched SF1 functions): trap=9@0x800D3D84,0x800D3D98,0x800D3DAC,0x800D3DC0|at_arith=13@0x800D3D94,0x800D3DA8,0x800D3DBC,0x800D3E40|bgez0=0|t-no-v1=False|addi_sp=0|gte=0|calls=1|frame=False|nonABI_inputs=['$11', '$25', '$2', '$9', '$18']|first=lw $7,0($11)
# Matched as an assembly source file (user decision 2026-12-03 10:44, second).
# Register copies are written as addu rd, rs, $zero: the original assembler encoded move that way.

# SYMS: iegsAddColorSaturate=0x8001DC68
	.set	noreorder
	.set	noat
	.text
	.globl	iegsDisplay_800D3D50
	.ent	iegsDisplay_800D3D50
iegsDisplay_800D3D50:
	lw	$a3, 0($t3)
	lui	$t4, 0x4000
	srlv	$t4, $t4, $t9
	or	$a3, $a3, $t4
	sw	$a3, 0($t3)
	lw	$t4, 0($v0)
	nop
	lw	$a3, 40($t4)
	nop
	beq	$a3, $zero, .LiegsDisplay_8001DD04_DDAC
	lw	$a3, 24($t4)
	addiu	$sp, $sp, -4
	sw	$v0, 0($sp)
	addi	$a3, $a3, 1
	sw	$a3, 24($t4)
	lw	$v0, 4($t3)
	lw	$a3, 28($t4)
	andi	$at, $v0, 0xff
	add	$a3, $a3, $at
	sw	$a3, 28($t4)
	srl	$v0, $v0, 0x8
	lw	$a3, 32($t4)
	andi	$at, $v0, 0xff
	add	$a3, $a3, $at
	sw	$a3, 32($t4)
	lw	$a3, 36($t4)
	srl	$v0, $v0, 0x8
	andi	$at, $v0, 0xff
	add	$a3, $a3, $at
	sw	$a3, 36($t4)
.LiegsDisplay_8001DD04_DDA4:
	lw	$v0, 0($sp)
	addiu	$sp, $sp, 4
.LiegsDisplay_8001DD04_DDAC:
	lw	$t4, 12($t4)
	nop
	beq	$t4, $zero, .LiegsDisplay_8001DD04_DEC4
	nop
	addiu	$sp, $sp, -12
	sw	$v0, 0($sp)
	sw	$t3, 4($sp)
	sw	$ra, 8($sp)
	addu	$v0, $t4, $zero
	addiu	$t6, $zero, 255
	lw	$t5, 4($t3)
	jal	iegsAddColorSaturate
	nop
	lw	$t3, 4($sp)
	nop
	sw	$t5, 4($t3)
	bgez	$v0, .LiegsDisplay_8001DD04_DEA4
	nop
	addi	$t3, $t1, -1
	bne	$t3, $zero, .LiegsDisplay_8001DD04_DE28
	nop
	lh	$t0, 6($a0)
	lui	$t3, 0xff
	ori	$t3, $t3, 0xffff
	sll	$t0, $t0, 0x3
	add	$t0, $t0, $s2
	and	$t0, $t0, $t3
	and	$t3, $a2, $t3
	slt	$at, $t3, $t0
	beq	$at, $zero, .LiegsDisplay_8001DD04_DEA4
	nop
.LiegsDisplay_8001DD04_DE28:
	lhu	$t3, 6($a2)
	nop
	srl	$v0, $t3, 0x7
	andi	$v0, $v0, 0xf8
	slti	$at, $v0, 7
	bne	$at, $zero, .LiegsDisplay_8001DD04_DE48
	nop
	addiu	$v0, $zero, 7
.LiegsDisplay_8001DD04_DE48:
	addi	$at, $v0, 4
	srl	$t5, $at, 0x3
	sll	$t5, $t5, 0xa
	srl	$v0, $t3, 0x2
	andi	$v0, $v0, 0xf8
	slti	$at, $v0, 13
	bne	$at, $zero, .LiegsDisplay_8001DD04_DE6C
	nop
	addiu	$v0, $zero, 13
.LiegsDisplay_8001DD04_DE6C:
	addi	$at, $v0, 4
	srl	$at, $at, 0x3
	sll	$at, $at, 0x5
	or	$t5, $t5, $at
	sll	$v0, $t3, 0x3
	andi	$v0, $v0, 0xf8
	slti	$at, $v0, 18
	bne	$at, $zero, .LiegsDisplay_8001DD04_DE94
	nop
	addiu	$v0, $zero, 18
.LiegsDisplay_8001DD04_DE94:
	addi	$at, $v0, 4
	srl	$at, $at, 0x3
	or	$t5, $t5, $at
	ori	$t5, $t5, 0x8000
	sh	$t5, 6($a2)
.LiegsDisplay_8001DD04_DEA4:
	lw	$v0, 0($sp)
	nop
	lh	$t5, 4($v0)
	lh	$t7, 6($v0)
	lh	$t6, 8($v0)
	lh	$t8, 10($v0)
	lw	$ra, 8($sp)
	addiu	$sp, $sp, 12
.LiegsDisplay_8001DD04_DEC4:
	jr	$ra
	nop
	.end	iegsDisplay_800D3D50
