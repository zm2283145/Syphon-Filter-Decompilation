# iegsDisplay_800D3B8C - retail SCUS_942.40 0x800D3B8C, 224 bytes (AUTHORED name (prototype static, no SIPHON.MAP entry))
#
# Ported from the Syphon Filter 3 match (iegs_display_8001db40.s); the routine assembles byte-identical to SF1 retail.
# Judged hand-written assembly: part of the hand-written GTE display module between gCollidePolys and
# EGSDisplaySortDamage - non-ABI register interfaces (arguments/results in t-registers, $at used freely), raw cop2
# (GTE) commands with explicit pipeline nops, trapping add/sub, frames that save s-registers from 0($sp) without the
# argument home area gcc 2.7.2 always reserves, and unfilled delay slots.
# SF1 evidence (agents/_wip/integrator/asm/evid_sf1.py, calibrated over the C-matched SF1 functions): trap=9@0x800D3BB0,0x800D3BC8,0x800D3BCC,0x800D3BD8|at_arith=5@0x800D3B94,0x800D3BD0,0x800D3BE8,0x800D3BF4|bgez0=0|t-no-v1=True|addi_sp=0|gte=0|calls=0|frame=False|nonABI_inputs=['$13', '$25', '$2', '$12', '$11', '$24', '$14']|first=bltz $13,0x800d3c64
# Matched as an assembly source file (user decision 2026-12-03 10:44, second).
# Register copies are written as addu rd, rs, $zero: the original assembler encoded move that way.

# SYMS: iegsAddColorSaturate=0x8001DC68
	.set	noreorder
	.set	noat
	.text
	.globl	iegsDisplay_800D3B8C
	.ent	iegsDisplay_800D3B8C
iegsDisplay_800D3B8C:
	bltz	$t5, .LiegsDisplay_8001DB40_DC18
	nop
	slti	$at, $t9, 256
	bne	$at, $zero, .LiegsDisplay_8001DB40_DBD0
	nop
	beq	$v0, $zero, .LiegsDisplay_8001DB40_DBB8
	srav	$t7, $t4, $v0
	bgtz	$t7, .LiegsDisplay_8001DB40_DB68
	nop
	neg	$t7, $t7
.LiegsDisplay_8001DB40_DB68:
	sll	$t4, $t4, 0x10
	srav	$t4, $t4, $v0
	sra	$t4, $t4, 0x1
	bgtz	$t4, .LiegsDisplay_8001DB40_DB80
	nop
	neg	$t4, $t4
.LiegsDisplay_8001DB40_DB80:
	sub	$t4, $t3, $t4
	srl	$at, $v0, 0x10
	srlv	$t9, $t9, $at
	sub	$t4, $t4, $t9
	sub	$t4, $t4, $t7
	bltz	$t4, .LiegsDisplay_8001DB40_DC18
	nop
	slt	$at, $t4, $t8
	bne	$at, $zero, .LiegsDisplay_8001DB40_DC18
	sll	$t4, $t4, 0x1
	slti	$at, $t4, 255
	bne	$at, $zero, .LiegsDisplay_8001DB40_DBB8
	nop
	addiu	$t4, $zero, 255
.LiegsDisplay_8001DB40_DBB8:
	sll	$t7, $t4, 0x8
	or	$t4, $t4, $t7
	sll	$t7, $t4, 0x8
	or	$t4, $t4, $t7
	j	iegsAddColorSaturate
	and	$t4, $t4, $t6
.LiegsDisplay_8001DB40_DBD0:
	beq	$t9, $zero, .LiegsDisplay_8001DB40_DC18
	andi	$t7, $v0, 0xff
	slti	$at, $t9, 128
	beq	$at, $zero, .LiegsDisplay_8001DB40_DBE8
	addi	$t7, $t7, 1
	addi	$t7, $t7, 1
.LiegsDisplay_8001DB40_DBE8:
	addu	$t9, $t7, $zero
	srav	$t7, $t4, $t9
	bgtz	$t7, .LiegsDisplay_8001DB40_DBFC
	nop
	neg	$t7, $t7
.LiegsDisplay_8001DB40_DBFC:
	sll	$t4, $t4, 0x10
	srav	$t4, $t4, $t9
	sra	$t4, $t4, 0x1
	bgtz	$t4, .LiegsDisplay_8001DB40_DB80
	nop
	j	.LiegsDisplay_8001DB40_DB80
	neg	$t4, $t4
.LiegsDisplay_8001DB40_DC18:
	jr	$ra
	nop
	.end	iegsDisplay_800D3B8C
