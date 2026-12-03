# EGSDisplayGetSectorBox - retail SCUS_942.40 0x800D2850, 316 bytes (SIPHON.MAP name EGSDisplayGetSectorBox)
#
# Ported from the Syphon Filter 3 match (egs_display_get_sector_box.s); the routine assembles byte-identical to SF1 retail.
# Judged hand-written assembly: saves every s-register plus fp although it uses only s1-s6, compares with the
# trapping sub and an explicit $at constant, leaves all branch delay slots empty and walks the list with a
# pre-incremented byte offset; none of that is gcc 2.7.2 output.
# SF1 evidence (agents/_wip/integrator/asm/evid_sf1.py, calibrated over the C-matched SF1 functions): trap=6@0x800D28C8,0x800D28D8,0x800D28F4,0x800D2904|at_arith=0|bgez0=0|t-no-v1=True|addi_sp=0|gte=0|calls=0|frame=True|nonABI_inputs=[]|first=addiu $29,$29,-80
# Matched as an assembly source file (user decision 2026-12-03 10:44, second).
# Register copies are written as addu rd, rs, $zero: the original assembler encoded move that way.

	.set	noreorder
	.set	noat
	.text
	.globl	EGSDisplayGetSectorBox
	.ent	EGSDisplayGetSectorBox
EGSDisplayGetSectorBox:
	addiu	$sp, $sp, -80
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
	addiu	$t1, $zero, -4		# byte offset of the current entry (pre-incremented)
	lui	$s1, 0x0001
	ori	$s1, $s1, 0x86a0	# minimum corner starts at 100000
	addu	$s3, $s1, $zero
	lui	$s2, 0xfffe
	ori	$s2, $s2, 0x7960	# maximum corner starts at -100000
	addu	$s4, $s2, $zero
	addu	$s5, $s1, $zero
	addu	$s6, $s2, $zero
.Lnext:
	addiu	$t1, $t1, 4
	addu	$t5, $t1, $a0
	lw	$t2, 4($t5)		# next sector pointer
	addiu	$at, $zero, -1
	beq	$t2, $at, .Lstore	# -1 terminates the list
	nop
	addu	$t0, $t2, $zero
	lh	$t3, 8($t0)
	lh	$t4, 10($t0)
	lh	$t7, 16($t0)
	sub	$t6, $t3, $s1
	bgez	$t6, 1f
	nop
	addu	$s1, $t3, $zero		# min of +8
1:	sub	$t6, $t4, $s3
	bgez	$t6, 2f
	nop
	addu	$s3, $t4, $zero		# min of +10
2:	lh	$t3, 12($t0)
	lh	$t4, 14($t0)
	lh	$t8, 18($t0)
	sub	$t6, $t3, $s2
	blez	$t6, 3f
	nop
	addu	$s2, $t3, $zero		# max of +12
3:	sub	$t6, $t4, $s4
	blez	$t6, 4f
	nop
	addu	$s4, $t4, $zero		# max of +14
4:	sub	$t6, $t7, $s5
	bgez	$t6, 5f
	nop
	addu	$s5, $t7, $zero		# min of +16
5:	sub	$t6, $t8, $s6
	blez	$t6, 6f
	nop
	addu	$s6, $t8, $zero		# max of +18
6:	j	.Lnext
	nop
.Lstore:
	sw	$s1, 0($a1)
	sw	$s5, 4($a1)
	sw	$s3, 8($a1)
	sw	$s2, 16($a1)
	sw	$s6, 20($a1)
	sw	$s4, 24($a1)
	addu	$v0, $zero, $zero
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
	addiu	$sp, $sp, 80
	jr	$ra
	nop
	.end	EGSDisplayGetSectorBox
