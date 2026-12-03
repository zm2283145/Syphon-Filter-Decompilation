# EGSDisplaySectorOnScreen - retail SCUS_942.40 0x800D6B04, 272 bytes (SIPHON.MAP name EGSDisplaySectorOnScreen)
#
# Ported from the Syphon Filter 3 match (iegs_display_80020f9c.s); SF1 packs the screen word through t5 and reads SZ2/SZ3 instead of SZ1/SZ2; one less trailing pad nop.
# Judged hand-written assembly: part of the hand-written GTE display module between gCollidePolys and
# EGSDisplaySortDamage - non-ABI register interfaces (arguments/results in t-registers, $at used freely), raw cop2
# (GTE) commands with explicit pipeline nops, trapping add/sub, frames that save s-registers from 0($sp) without the
# argument home area gcc 2.7.2 always reserves, and unfilled delay slots.
# SF1 evidence (agents/_wip/integrator/asm/evid_sf1.py, calibrated over the C-matched SF1 functions): trap=5@0x800D6B6C,0x800D6B70,0x800D6BBC,0x800D6BC0|at_arith=0|bgez0=0|t-no-v1=True|addi_sp=0|gte=27|calls=0|frame=False|nonABI_inputs=[]|first=lw $8,0($4)
# Matched as an assembly source file (user decision 2026-12-03 10:44, second).
# Register copies are written as addu rd, rs, $zero: the original assembler encoded move that way.

	.set	noreorder
	.set	noat
	.text
	.globl	EGSDisplaySectorOnScreen
	.ent	EGSDisplaySectorOnScreen
EGSDisplaySectorOnScreen:
	lw	$t0, 0($a0)
	lw	$t1, 8($a0)
	lw	$t2, 16($a0)
	lw	$t3, 24($a0)
	lw	$t4, 4($a0)
	lw	$t5, 20($a0)
	andi	$t0, $t0, 0xffff
	andi	$t1, $t1, 0xffff
	andi	$t2, $t2, 0xffff
	andi	$t3, $t3, 0xffff
	sll	$t4, $t4, 0x10
	or	$t6, $t0, $t4
	mtc2	$t6, $0
	mtc2	$t1, $1
	mtc2	$t6, $2
	mtc2	$t3, $3
	or	$t6, $t2, $t4
	mtc2	$t6, $4
	mtc2	$t1, $5
	nop
	nop
	.word	0x4a280030		# RTPT
	nop
	mfc2	$t7, $17
	mfc2	$t8, $18
	mfc2	$t9, $19
	add	$t7, $t7, $t8
	add	$t7, $t7, $t9
	bne	$t7, $zero, .LiegsDisplay_80020F9C_109C
	addiu	$t9, $zero, 1
	mtc2	$t6, $0
	mtc2	$t3, $1
	andi	$t6, $t6, 0xffff
	sll	$t5, $t5, 0x10
	or	$t6, $t6, $t5
	mtc2	$t6, $2
	mtc2	$t3, $3
	mtc2	$t6, $4
	mtc2	$t1, $5
	nop
	nop
	.word	0x4a280030		# RTPT
	nop
	mfc2	$t7, $17
	mfc2	$t8, $18
	mfc2	$t9, $19
	add	$t7, $t7, $t8
	add	$t7, $t7, $t9
	bne	$t7, $zero, .LiegsDisplay_80020F9C_109C
	addiu	$t9, $zero, 1
	sll	$t6, $t5, 0x10
	or	$t6, $t6, $t0
	mtc2	$t6, $0
	mtc2	$t3, $1
	mtc2	$t6, $2
	mtc2	$t1, $3
	nop
	nop
	.word	0x4a280030		# RTPT
	nop
	mfc2	$t9, $18
	mfc2	$t8, $19
	nop
	add	$t9, $t9, $t8
.LiegsDisplay_80020F9C_109C:
	jr	$ra
	addu	$v0, $t9, $zero
	nop
	nop
	.end	EGSDisplaySectorOnScreen
