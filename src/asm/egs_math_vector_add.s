# EGSMath_VectorAdd - retail SCUS_942.40 0x800C6D08, 68 bytes (SIPHON.MAP name: EGSMath_VectorAdd)
#
# Judged hand-written assembly (moderate; agents/_wip/integrator/asm/EVIDENCE.md): leaf using only t0/t1 with v0/v1
# never written (0 of 620 C-matched SF1 functions); the equivalent C compiled with gcc-2.7.2 psx and cdk has the same
# schedule but in v0/v1 (5/17 words in common). Twin of the trapping-sub EGSMath_VectorSubtract in the same object.
# Matched as an assembly source file (user decision 2026-12-03 10:44, second).
# Register copies are written as addu rd, rs, $zero: the original assembler encoded move that way.

	.set	noreorder
	.set	noat
	.text
	.globl	EGSMath_VectorAdd
	.ent	EGSMath_VectorAdd
EGSMath_VectorAdd:
	# int EGSMath_VectorAdd(const VECTOR *a /*a0*/, const VECTOR *b /*a1*/, VECTOR *out /*a2*/)
	# out = a + b (x, y, z words); returns 0.
	lw	$t0, 0($a0)		# a.x
	lw	$t1, 0($a1)		# b.x
	nop				# load delay
	addu	$t0, $t0, $t1
	sw	$t0, 0($a2)		# out.x
	lw	$t0, 4($a0)		# a.y
	lw	$t1, 4($a1)		# b.y
	nop
	addu	$t0, $t0, $t1
	sw	$t0, 4($a2)		# out.y
	lw	$t0, 8($a0)		# a.z
	lw	$t1, 8($a1)		# b.z
	nop
	addu	$t0, $t0, $t1
	sw	$t0, 8($a2)		# out.z
	jr	$ra
	addu	$v0, $zero, $zero		# return 0
	.end	EGSMath_VectorAdd
