# EGSMath_VectorSubtract - retail SCUS_942.40 0x800C6CD0, 56 bytes (SIPHON.MAP name: EGSMath_VectorSubtract)
#
# Judged hand-written assembly: no compiler prologue, all six loads issued first into t0-t5, the trapping 'sub' (gcc only emits subu) and v0 cleared in the jr delay slot.
# Matched as an assembly source file (user decision 2026-12-03 10:44, second).
# Register copies are written as addu rd, rs, $zero: the original assembler encoded move that way.
# Integrator evidence review 2026-12-03 (calibrated over 620 C-matched SF1 MAIN functions; agents/_wip/integrator/asm/EVIDENCE.md):
# - 3 trapping sub (0x800C6CE8, 0x800C6CF0, 0x800C6CF8) - 0 of 620 C-matched functions; t0/t1 only, v1 never written.

	.set	noreorder
	.set	noat
	.text
	.globl	EGSMath_VectorSubtract
	.ent	EGSMath_VectorSubtract
EGSMath_VectorSubtract:
	# int EGSMath_VectorSubtract(const VECTOR *a /*a0*/, const VECTOR *b /*a1*/, VECTOR *out /*a2*/)
	# out = a - b (x, y, z words); returns 0.
	lw	$t0, 0($a0)		# a.x
	lw	$t1, 0($a1)		# b.x
	lw	$t2, 4($a0)		# a.y
	lw	$t3, 4($a1)		# b.y
	lw	$t4, 8($a0)		# a.z
	lw	$t5, 8($a1)		# b.z
	sub	$t6, $t0, $t1
	sw	$t6, 0($a2)		# out.x = a.x - b.x
	sub	$t6, $t2, $t3
	sw	$t6, 4($a2)		# out.y = a.y - b.y
	sub	$t6, $t4, $t5
	sw	$t6, 8($a2)		# out.z = a.z - b.z
	jr	$ra
	addu	$v0, $zero, $zero		# return 0
	.end	EGSMath_VectorSubtract
