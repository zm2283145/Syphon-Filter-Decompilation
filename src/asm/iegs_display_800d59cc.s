# iegsDisplay_800D59CC - retail SCUS_942.40 0x800D59CC, 388 bytes (AUTHORED name (SF3 guessed EGSDisplaySubdivideEMDPoly; no SIPHON.MAP entry here))
#
# Judged hand-written assembly: same routine as the Syphon Filter 3 hand-written match egs_display_subdivide_emd_poly.s (SF3 404 bytes, 84% similar), which was judged
# hand-written (raw cop2 commands with pipeline nops, non-ABI register interfaces, trapping add/sub, frames without the
# argument home area gcc 2.7.2 always reserves). SF1 evidence (agents/_wip/integrator/asm/evid_sf1.py, calibrated over the
# C-matched SF1 functions): trap=27@0x800D5A34,0x800D5A3C,0x800D5A44,0x800D5A4C|at_arith=5@0x800D5A70,0x800D5A88,0x800D5AA0,0x800D5AB8|bgez0=0|t-no-v1=False|addi_sp=0|gte=0|calls=2|frame=True|nonABI_inputs=[]|first=addiu $29,$29,-36
# Converted from the SF1 retail disassembly with a dis2s.py port (labels, ABI register names, GTE command names,
# named call targets); per-instruction commentary still to be added.
# Matched as an assembly source file (user decision 2026-12-03 10:44, second).
	.set	noreorder
	.set	noat
	.text
	.globl	iegsDisplay_800D59CC
	.ent	iegsDisplay_800D59CC
iegsDisplay_800D59CC:
	addiu	$sp, $sp, -36
	sw	$ra, 20($sp)
	sw	$s3, 24($sp)
	sw	$s4, 28($sp)
	sw	$s6, 32($sp)
	lw	$t2, 0($a0)
	lw	$t3, 4($a0)
	addu	$s4, $a1, $zero
	srl	$s6, $t3, 0x10
	lui	$s3, 0x8013
	lw	$s3, -14176($s3)
	andi	$a3, $t3, 0xffff
	lui	$t8, 0x1f80
	ori	$t8, $t8, 0x10
	sw	$s6, 0($t8)
	sw	$s6, 4($t8)
	sw	$s6, 8($t8)
	sw	$s6, 12($t8)
	lw	$t0, 8($a0)
	addu	$a1, $a0, $zero
	beq	$t0, $zero, .LiegsDisplay_800D59CC_5ADC
	addu	$a0, $t2, $zero
	srl	$t1, $t0, 0x10
	andi	$t0, $t0, 0xffff
	lh	$t2, 12($a1)
	lh	$t3, 14($a1)
	add	$t4, $t0, $t1
	srl	$t4, $t4, 0x1
	add	$t5, $t0, $t2
	srl	$t5, $t5, 0x1
	add	$t6, $t1, $t3
	srl	$t6, $t6, 0x1
	add	$t7, $t2, $t3
	srl	$t7, $t7, 0x1
	add	$t8, $t4, $t5
	add	$t8, $t8, $t6
	add	$t8, $t8, $t7
	srl	$t8, $t8, 0x2
	add	$t9, $t0, $t4
	add	$t9, $t9, $t2
	add	$t9, $t9, $t8
	add	$at, $t9, $t9
	add	$t9, $t9, $at
	srl	$t0, $t9, 0x4
	add	$t9, $t4, $t1
	add	$t9, $t9, $t6
	add	$t9, $t9, $t8
	add	$at, $t9, $t9
	add	$t9, $t9, $at
	srl	$t1, $t9, 0x4
	add	$t9, $t2, $t7
	add	$t9, $t9, $t5
	add	$t9, $t9, $t8
	add	$at, $t9, $t9
	add	$t9, $t9, $at
	srl	$t2, $t9, 0x4
	add	$t9, $t7, $t3
	add	$t9, $t9, $t6
	add	$t9, $t9, $t8
	add	$at, $t9, $t9
	add	$t9, $t9, $at
	srl	$t3, $t9, 0x4
	lui	$t8, 0x1f80
	ori	$t8, $t8, 0x10
	sw	$t0, 0($t8)
	sw	$t1, 4($t8)
	sw	$t2, 8($t8)
	sw	$t3, 12($t8)
.LiegsDisplay_800D59CC_5ADC:
	lb	$t0, 7($a0)
	nop
	andi	$t0, $t0, 0x8
	beq	$t0, $zero, .LiegsDisplay_800D59CC_5AFC
	nop
	addiu	$at, $zero, 8194
	beq	$a3, $at, .LiegsDisplay_800D59CC_5B2C
	nop
.LiegsDisplay_800D59CC_5AFC:
	jal	iegsDisplay_800D5B50
	nop
.LiegsDisplay_800D59CC_5B04:
	lui	$at, 0x8013
	sw	$s3, -14176($at)
	addiu	$v0, $zero, 1
.LiegsDisplay_800D59CC_5B10:
	lw	$s6, 32($sp)
	lw	$s4, 28($sp)
	lw	$s3, 24($sp)
	lw	$ra, 20($sp)
	addiu	$sp, $sp, 36
	jr	$ra
	nop
.LiegsDisplay_800D59CC_5B2C:
	jal	iegsDisplay_800D7110
	nop
	j	.LiegsDisplay_800D59CC_5B04
	nop
	addiu	$t0, $zero, 1
	lui	$at, 0x8011
	sw	$t0, 25756($at)
	j	.LiegsDisplay_800D59CC_5B10
	addu	$v0, $zero, $zero
	.end	iegsDisplay_800D59CC
