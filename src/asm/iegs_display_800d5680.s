# iegsDisplay_800D5680 - retail SCUS_942.40 0x800D5680, 292 bytes (AUTHORED name (prototype static, no SIPHON.MAP entry))
#
# Judged hand-written assembly: same routine as the Syphon Filter 3 hand-written match iegs_display_8001f9bc.s (SF3 320 bytes, 94% similar), which was judged
# hand-written (raw cop2 commands with pipeline nops, non-ABI register interfaces, trapping add/sub, frames without the
# argument home area gcc 2.7.2 always reserves). SF1 evidence (agents/_wip/integrator/asm/evid_sf1.py, calibrated over the
# C-matched SF1 functions): trap=2@0x800D56E8,0x800D5784|at_arith=13@0x800D56A8,0x800D56B8,0x800D56C8,0x800D56D8|bgez0=0|t-no-v1=False|addi_sp=0|gte=3|calls=1|frame=False|nonABI_inputs=['$15', '$25', '$24']|first=bne $15,$0,0x800d568c
# Converted from the SF1 retail disassembly with a dis2s.py port (labels, ABI register names, GTE command names,
# named call targets); per-instruction commentary still to be added.
# Matched as an assembly source file (user decision 2026-12-03 10:44, second).
	.set	noreorder
	.set	noat
	.text
	.globl	iegsDisplay_800D5680
	.ent	iegsDisplay_800D5680
iegsDisplay_800D5680:
	bne	$t7, $zero, .LiegsDisplay_800D5680_568C
	addu	$t3, $zero, $zero
	lw	$t3, 0($t9)
.LiegsDisplay_800D5680_568C:
	mfc2	$t4, $12
	mfc2	$t5, $13
	mfc2	$t6, $14
	sra	$t1, $t4, 0x10
	addu	$t2, $t1, $zero
	sra	$t5, $t5, 0x10
	sra	$t6, $t6, 0x10
	slt	$at, $t1, $t5
	beq	$at, $zero, .LiegsDisplay_800D5680_56B8
	nop
	addu	$t1, $t5, $zero
.LiegsDisplay_800D5680_56B8:
	slt	$at, $t5, $t2
	beq	$at, $zero, .LiegsDisplay_800D5680_56C8
	nop
	addu	$t2, $t5, $zero
.LiegsDisplay_800D5680_56C8:
	slt	$at, $t1, $t6
	beq	$at, $zero, .LiegsDisplay_800D5680_56D8
	nop
	addu	$t1, $t6, $zero
.LiegsDisplay_800D5680_56D8:
	slt	$at, $t6, $t2
	beq	$at, $zero, .LiegsDisplay_800D5680_56E8
	nop
	addu	$t2, $t6, $zero
.LiegsDisplay_800D5680_56E8:
	addi	$t3, $zero, -24
	slt	$at, $t1, $t3
	bne	$at, $zero, .LiegsDisplay_800D5680_579C
	nop
	slti	$at, $t2, 25
	beq	$at, $zero, .LiegsDisplay_800D5680_579C
	nop
	addu	$a3, $ra, $zero
	jal	iegsGetFaceUVs
	nop
	addu	$ra, $a3, $zero
	addu	$t1, $t4, $zero
	addu	$t2, $t4, $zero
	slt	$at, $t1, $t5
	beq	$at, $zero, .LiegsDisplay_800D5680_572C
	nop
	addu	$t1, $t5, $zero
.LiegsDisplay_800D5680_572C:
	slt	$at, $t5, $t2
	beq	$at, $zero, .LiegsDisplay_800D5680_573C
	nop
	addu	$t2, $t5, $zero
.LiegsDisplay_800D5680_573C:
	slt	$at, $t1, $t6
	beq	$at, $zero, .LiegsDisplay_800D5680_574C
	nop
	addu	$t1, $t6, $zero
.LiegsDisplay_800D5680_574C:
	slt	$at, $t6, $t2
	beq	$at, $zero, .LiegsDisplay_800D5680_575C
	nop
	addu	$t2, $t6, $zero
.LiegsDisplay_800D5680_575C:
	bgez	$t8, .LiegsDisplay_800D5680_5784
	nop
	slt	$at, $t1, $t7
	beq	$at, $zero, .LiegsDisplay_800D5680_5774
	nop
	addu	$t1, $t7, $zero
.LiegsDisplay_800D5680_5774:
	slt	$at, $t7, $t2
	beq	$at, $zero, .LiegsDisplay_800D5680_5784
	nop
	addu	$t2, $t7, $zero
.LiegsDisplay_800D5680_5784:
	sub	$t1, $t1, $t2
	slti	$at, $t1, 206
	bne	$at, $zero, .LiegsDisplay_800D5680_579C
	nop
	jr	$ra
	addiu	$v0, $zero, 1
.LiegsDisplay_800D5680_579C:
	jr	$ra
	addu	$v0, $zero, $zero
	.end	iegsDisplay_800D5680
