# iegsCheckScreenSplit - retail SCUS_942.40 0x800D57A4, 128 bytes (AUTHORED name (SF3 guess; prototype static, no SIPHON.MAP entry))
#
# Judged hand-written assembly: same routine as the Syphon Filter 3 hand-written match iegs_check_screen_split.s (SF3 148 bytes, 81% similar), which was judged
# hand-written (raw cop2 commands with pipeline nops, non-ABI register interfaces, trapping add/sub, frames without the
# argument home area gcc 2.7.2 always reserves). SF1 evidence (agents/_wip/integrator/asm/evid_sf1.py, calibrated over the
# C-matched SF1 functions): trap=0|at_arith=0|bgez0=0|t-no-v1=True|addi_sp=0|gte=3|calls=0|frame=False|nonABI_inputs=['$11', '$15']|first=addu $14,$0,$0
# Converted from the SF1 retail disassembly with a dis2s.py port (labels, ABI register names, GTE command names,
# named call targets); per-instruction commentary still to be added.
# Matched as an assembly source file (user decision 2026-12-03 10:44, second).
	.set	noreorder
	.set	noat
	.text
	.globl	iegsCheckScreenSplit
	.ent	iegsCheckScreenSplit
iegsCheckScreenSplit:
	addu	$t6, $zero, $zero
	mfc2	$t0, $12
	mfc2	$t1, $13
	mfc2	$t2, $14
	xor	$t4, $t0, $t1
	andi	$t4, $t4, 0x8000
	bne	$t4, $zero, .LiegsCheckScreenSplit_57E0
	xor	$t4, $t0, $t2
	andi	$t4, $t4, 0x8000
	bne	$t4, $zero, .LiegsCheckScreenSplit_57E0
	xor	$t4, $t0, $t3
	bne	$t7, $zero, .LiegsCheckScreenSplit_57E4
	andi	$t4, $t4, 0x8000
	beq	$t4, $zero, .LiegsCheckScreenSplit_57E4
	nop
.LiegsCheckScreenSplit_57E0:
	ori	$t6, $t6, 0x1
.LiegsCheckScreenSplit_57E4:
	lui	$t5, 0x8000
	xor	$t4, $t0, $t1
	and	$t4, $t4, $t5
	bne	$t4, $zero, .LiegsCheckScreenSplit_581C
	xor	$t4, $t0, $t2
	and	$t4, $t4, $t5
	bne	$t4, $zero, .LiegsCheckScreenSplit_581C
	xor	$t4, $t0, $t3
	bne	$t7, $zero, .LiegsCheckScreenSplit_5814
	and	$t4, $t4, $t5
	bne	$t4, $zero, .LiegsCheckScreenSplit_581C
	nop
.LiegsCheckScreenSplit_5814:
	jr	$ra
	nop
.LiegsCheckScreenSplit_581C:
	j	.LiegsCheckScreenSplit_5814
	ori	$t6, $t6, 0x2
	.end	iegsCheckScreenSplit
