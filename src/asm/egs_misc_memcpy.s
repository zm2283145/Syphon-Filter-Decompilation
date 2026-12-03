# EGSMiscMemcpy - retail SCUS_942.40 0x800C6E48, 100 bytes (SIPHON.MAP name EGSMiscMemcpy)
#
# Ported from the Syphon Filter 3 match (egs_misc_memcpy.s); the routine assembles byte-identical to SF1 retail.
# Judged hand-written assembly: word copy unrolled by four with the trapping addi counter, a second tail loop entered
# by falling out of the first, two separate jr returns; not gcc 2.7.2 output.
# int EGSMiscMemcpy(u_long *dst /*a0*/, u_long *src /*a1*/, int words /*a2*/): copies words, returns 0.
# SF1 evidence (agents/_wip/integrator/asm/evid_sf1.py, calibrated over the C-matched SF1 functions): trap=3@0x800C6E48,0x800C6E88,0x800C6E98|at_arith=0|bgez0=0|t-no-v1=True|addi_sp=0|gte=0|calls=0|frame=False|nonABI_inputs=[]|first=addi $6,$6,-4
# Matched as an assembly source file (user decision 2026-12-03 10:44, second).
# Register copies are written as addu rd, rs, $zero: the original assembler encoded move that way.

	.set	noreorder
	.set	noat
	.text
	.globl	EGSMiscMemcpy
	.ent	EGSMiscMemcpy
EGSMiscMemcpy:
.LEGSMiscMemcpy_750:
	# --- main loop: 4 words per pass while at least 4 remain (trapping addi counter)
	addi	$a2, $a2, -4
	bltz	$a2, .LEGSMiscMemcpy_790		# fewer than 4 left -> tail loop
	nop
	lw	$t1, 0($a1)
	lw	$t2, 4($a1)
	lw	$t3, 8($a1)
	lw	$t4, 12($a1)
	sw	$t1, 0($a0)
	sw	$t2, 4($a0)
	sw	$t3, 8($a0)
	sw	$t4, 12($a0)
	addiu	$a0, $a0, 16
	bne	$a2, $zero, .LEGSMiscMemcpy_750		# exactly a multiple of 4 -> done here
	addiu	$a1, $a1, 16
	jr	$ra
	addu	$v0, $zero, $zero		# return 0
.LEGSMiscMemcpy_790:
	# --- tail: restore the count and copy the remaining 1..3 words one at a time
	addi	$a2, $a2, 4		# undo the last -4
.LEGSMiscMemcpy_794:
	lw	$t1, 0($a1)
	addiu	$a1, $a1, 4
	sw	$t1, 0($a0)
	addi	$a2, $a2, -1
	bne	$a2, $zero, .LEGSMiscMemcpy_794
	addiu	$a0, $a0, 4
	jr	$ra
	addu	$v0, $zero, $zero
	.end	EGSMiscMemcpy
