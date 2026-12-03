# iegsDisplay_800D3EF4 - retail SCUS_942.40 0x800D3EF4, 432 bytes (AUTHORED name (prototype static, no SIPHON.MAP entry))
#
# Ported from the Syphon Filter 3 match (iegs_display_8001decc.s); SF1 differs in two vertex-record offsets (16/28 instead of 12/20) and the callee address (iegsDisplay_800D3D50, authored name).
# Judged hand-written assembly: part of the hand-written GTE display module between gCollidePolys and
# EGSDisplaySortDamage - non-ABI register interfaces (arguments/results in t-registers, $at used freely), raw cop2
# (GTE) commands with explicit pipeline nops, trapping add/sub, frames that save s-registers from 0($sp) without the
# argument home area gcc 2.7.2 always reserves, and unfilled delay slots.
# SF1 evidence (agents/_wip/integrator/asm/evid_sf1.py, calibrated over the C-matched SF1 functions): trap=34@0x800D3F18,0x800D3F24,0x800D3F28,0x800D3F3C|at_arith=0|bgez0=0|t-no-v1=False|addi_sp=6@0x800D3F74,0x800D3F8C,0x800D3FF4,0x800D400C|gte=0|calls=3|frame=False|nonABI_inputs=['$21', '$8', '$17', '$10', '$22', '$23', '$16']|first=addu $25,$0,$0
# Matched as an assembly source file (user decision 2026-12-03 10:44, second).
# Register copies are written as addu rd, rs, $zero: the original assembler encoded move that way.

# SYMS: iegsDisplay_800D3D50=0x8001DD04
	.set	noreorder
	.set	noat
	.text
	.globl	iegsDisplay_800D3EF4
	.ent	iegsDisplay_800D3EF4
iegsDisplay_800D3EF4:
	addu	$t9, $zero, $zero
	lui	$v0, 0x1f80
	ori	$v0, $v0, 0x3c0
.LiegsDisplay_8001DECC_DED8:
	lh	$t5, 4($v0)
	lh	$t7, 6($v0)
	lh	$t6, 8($v0)
	lh	$t8, 10($v0)
	sll	$t3, $s5, 0x10
	sra	$t3, $t3, 0x10
	sub	$t3, $t3, $t5
	bgez	$t3, .LiegsDisplay_8001DECC_DF00
	nop
	neg	$t3, $t3
.LiegsDisplay_8001DECC_DF00:
	sub	$a3, $t3, $t8
	bgtz	$a3, .LiegsDisplay_8001DECC_DF68
	nop
	lh	$t4, 4($t0)
	nop
	sub	$t4, $t4, $t6
	bgez	$t4, .LiegsDisplay_8001DECC_DF24
	sra	$t3, $s5, 0x10
	neg	$t4, $t4
.LiegsDisplay_8001DECC_DF24:
	sub	$a3, $t4, $t8
	bgtz	$a3, .LiegsDisplay_8001DECC_DF68
	nop
	sub	$t3, $t3, $t7
	bgez	$t3, .LiegsDisplay_8001DECC_DF40
	nop
	neg	$t3, $t3
.LiegsDisplay_8001DECC_DF40:
	sub	$a3, $t3, $s1
	bgtz	$a3, .LiegsDisplay_8001DECC_DF68
	addiu	$t3, $t2, 4
	addi	$sp, $sp, -4
	sw	$ra, 0($sp)
	addiu	$a2, $t0, 0
	jal	iegsDisplay_800D3D50
	nop
	lw	$ra, 0($sp)
	addi	$sp, $sp, 4
.LiegsDisplay_8001DECC_DF68:
	sll	$t3, $s6, 0x10
	sra	$t3, $t3, 0x10
	sub	$t3, $t3, $t5
	bgez	$t3, .LiegsDisplay_8001DECC_DF80
	nop
	neg	$t3, $t3
.LiegsDisplay_8001DECC_DF80:
	sub	$a3, $t3, $t8
	bgtz	$a3, .LiegsDisplay_8001DECC_DFE8
	nop
	lh	$t4, 12($t0)
	nop
	sub	$t4, $t4, $t6
	bgez	$t4, .LiegsDisplay_8001DECC_DFA4
	sra	$t3, $s6, 0x10
	neg	$t4, $t4
.LiegsDisplay_8001DECC_DFA4:
	sub	$a3, $t4, $t8
	bgtz	$a3, .LiegsDisplay_8001DECC_DFE8
	nop
	sub	$t3, $t3, $t7
	bgez	$t3, .LiegsDisplay_8001DECC_DFC0
	nop
	neg	$t3, $t3
.LiegsDisplay_8001DECC_DFC0:
	sub	$a3, $t3, $s1
	bgtz	$a3, .LiegsDisplay_8001DECC_DFE8
	addiu	$t3, $t2, 16
	addi	$sp, $sp, -4
	sw	$ra, 0($sp)
	addiu	$a2, $t0, 8
	jal	iegsDisplay_800D3D50
	nop
	lw	$ra, 0($sp)
	addi	$sp, $sp, 4
.LiegsDisplay_8001DECC_DFE8:
	sll	$t3, $s7, 0x10
	sra	$t3, $t3, 0x10
	sub	$t3, $t3, $t5
	bgez	$t3, .LiegsDisplay_8001DECC_E000
	nop
	neg	$t3, $t3
.LiegsDisplay_8001DECC_E000:
	sub	$a3, $t3, $t8
	bgtz	$a3, .LiegsDisplay_8001DECC_E068
	nop
	lh	$t4, 20($t0)
	nop
	sub	$t4, $t4, $t6
	bgez	$t4, .LiegsDisplay_8001DECC_E024
	sra	$t3, $s7, 0x10
	neg	$t4, $t4
.LiegsDisplay_8001DECC_E024:
	sub	$a3, $t4, $t8
	bgtz	$a3, .LiegsDisplay_8001DECC_E068
	nop
	sub	$t3, $t3, $t7
	bgez	$t3, .LiegsDisplay_8001DECC_E040
	nop
	neg	$t3, $t3
.LiegsDisplay_8001DECC_E040:
	sub	$a3, $t3, $s1
	bgtz	$a3, .LiegsDisplay_8001DECC_E068
	addiu	$t3, $t2, 28
	addi	$sp, $sp, -4
	sw	$ra, 0($sp)
	addiu	$a2, $t0, 16
	jal	iegsDisplay_800D3D50
	nop
	lw	$ra, 0($sp)
	addi	$sp, $sp, 4
.LiegsDisplay_8001DECC_E068:
	addi	$t9, $t9, 1
	bne	$t9, $s0, .LiegsDisplay_8001DECC_DED8
	addiu	$v0, $v0, 16
	jr	$ra
	nop
	.end	iegsDisplay_800D3EF4
