# iegsDisplay_800D5824 - retail SCUS_942.40 0x800D5824, 424 bytes (AUTHORED name (prototype static, no SIPHON.MAP entry))
#
# Ported from the Syphon Filter 3 match (iegs_display_8001fb90.s); the routine assembles byte-identical to SF1 retail.
# Judged hand-written assembly: part of the hand-written GTE display module between gCollidePolys and
# EGSDisplaySortDamage - non-ABI register interfaces (arguments/results in t-registers, $at used freely), raw cop2
# (GTE) commands with explicit pipeline nops, trapping add/sub, frames that save s-registers from 0($sp) without the
# argument home area gcc 2.7.2 always reserves, and unfilled delay slots.
# SF1 evidence (agents/_wip/integrator/asm/evid_sf1.py, calibrated over the C-matched SF1 functions): trap=6@0x800D58B8,0x800D58C0,0x800D58CC,0x800D5988|at_arith=14@0x800D5850,0x800D5860,0x800D5870,0x800D5880|bgez0=0|t-no-v1=True|addi_sp=0|gte=6|calls=0|frame=False|nonABI_inputs=['$11', '$15']|first=addu $2,$0,$0
# Matched as an assembly source file (user decision 2026-12-03 10:44, second).
# Register copies are written as addu rd, rs, $zero: the original assembler encoded move that way.

	.set	noreorder
	.set	noat
	.text
	.globl	iegsDisplay_800D5824
	.ent	iegsDisplay_800D5824
iegsDisplay_800D5824:
	addu	$v0, $zero, $zero
	mfc2	$t0, $12
	mfc2	$t1, $13
	mfc2	$t2, $14
	addu	$t8, $t3, $zero
	sra	$t0, $t0, 0x10
	sra	$t1, $t1, 0x10
	sra	$t2, $t2, 0x10
	sra	$t3, $t3, 0x10
	addu	$t4, $t0, $zero
	addu	$t5, $t0, $zero
	slt	$at, $t1, $t4
	bne	$at, $zero, .LiegsDisplay_8001FB90_FBCC
	nop
	addu	$t4, $t1, $zero
.LiegsDisplay_8001FB90_FBCC:
	slt	$at, $t5, $t1
	bne	$at, $zero, .LiegsDisplay_8001FB90_FBDC
	nop
	addu	$t5, $t1, $zero
.LiegsDisplay_8001FB90_FBDC:
	slt	$at, $t2, $t4
	bne	$at, $zero, .LiegsDisplay_8001FB90_FBEC
	nop
	addu	$t4, $t2, $zero
.LiegsDisplay_8001FB90_FBEC:
	slt	$at, $t5, $t2
	bne	$at, $zero, .LiegsDisplay_8001FB90_FBFC
	nop
	addu	$t5, $t2, $zero
.LiegsDisplay_8001FB90_FBFC:
	bne	$t7, $zero, .LiegsDisplay_8001FB90_FC24
	nop
	slt	$at, $t3, $t4
	bne	$at, $zero, .LiegsDisplay_8001FB90_FC14
	nop
	addu	$t4, $t3, $zero
.LiegsDisplay_8001FB90_FC14:
	slt	$at, $t5, $t3
	bne	$at, $zero, .LiegsDisplay_8001FB90_FC24
	nop
	addu	$t5, $t3, $zero
.LiegsDisplay_8001FB90_FC24:
	addi	$t6, $t5, -120
	bgtz	$t6, .LiegsDisplay_8001FB90_FD20
	addi	$t6, $t4, 120
	bltz	$t6, .LiegsDisplay_8001FB90_FD20
	nop
	sub	$t4, $t4, $t5
	slti	$at, $t4, 351
	bne	$at, $zero, .LiegsDisplay_8001FB90_FC4C
	nop
	addiu	$v0, $zero, 1
.LiegsDisplay_8001FB90_FC4C:
	mfc2	$t0, $12
	mfc2	$t1, $13
	mfc2	$t2, $14
	bne	$t7, $zero, .LiegsDisplay_8001FB90_FC64
	nop
	addu	$t3, $t8, $zero
.LiegsDisplay_8001FB90_FC64:
	sll	$t0, $t0, 0x10
	sra	$t0, $t0, 0x10
	sll	$t1, $t1, 0x10
	sra	$t1, $t1, 0x10
	sll	$t2, $t2, 0x10
	sra	$t2, $t2, 0x10
	sll	$t3, $t3, 0x10
	sra	$t3, $t3, 0x10
	addu	$t4, $t0, $zero
	addu	$t5, $t0, $zero
	slt	$at, $t1, $t4
	bne	$at, $zero, .LiegsDisplay_8001FB90_FC9C
	nop
	addu	$t4, $t1, $zero
.LiegsDisplay_8001FB90_FC9C:
	slt	$at, $t5, $t1
	bne	$at, $zero, .LiegsDisplay_8001FB90_FCAC
	nop
	addu	$t5, $t1, $zero
.LiegsDisplay_8001FB90_FCAC:
	slt	$at, $t2, $t4
	bne	$at, $zero, .LiegsDisplay_8001FB90_FCBC
	nop
	addu	$t4, $t2, $zero
.LiegsDisplay_8001FB90_FCBC:
	slt	$at, $t5, $t2
	bne	$at, $zero, .LiegsDisplay_8001FB90_FCCC
	nop
	addu	$t5, $t2, $zero
.LiegsDisplay_8001FB90_FCCC:
	bne	$t7, $zero, .LiegsDisplay_8001FB90_FCF4
	nop
	slt	$at, $t3, $t4
	bne	$at, $zero, .LiegsDisplay_8001FB90_FCE4
	nop
	addu	$t4, $t3, $zero
.LiegsDisplay_8001FB90_FCE4:
	slt	$at, $t5, $t3
	bne	$at, $zero, .LiegsDisplay_8001FB90_FCF4
	nop
	addu	$t5, $t3, $zero
.LiegsDisplay_8001FB90_FCF4:
	addi	$t6, $t5, -192
	bgtz	$t6, .LiegsDisplay_8001FB90_FD20
	addi	$t6, $t4, 192
	bltz	$t6, .LiegsDisplay_8001FB90_FD20
	nop
	sub	$t4, $t4, $t5
	slti	$at, $t4, 501
	beq	$at, $zero, .LiegsDisplay_8001FB90_FD28
	nop
	jr	$ra
	nop
.LiegsDisplay_8001FB90_FD20:
	jr	$ra
	addu	$v0, $zero, $zero
.LiegsDisplay_8001FB90_FD28:
	jr	$ra
	addiu	$v0, $zero, 1
	nop
	nop
	.end	iegsDisplay_800D5824
