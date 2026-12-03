# EGSMathFIXMul - retail SCUS_942.40 0x800C6D4C, 68 bytes (SIPHON.MAP name: EGSMathFIXMul)
#
# Judged hand-written assembly: a 64-bit 20.12 fixed-point multiply that reads HI/LO directly, negates the 64-bit product by hand (nor/negu with carry) and uses the trapping 'neg' (sub); gcc 2.7.2 does not produce 64-bit products from int code.
# Matched as an assembly source file (user decision 2026-12-03 10:44, second).
# Register copies are written as addu rd, rs, $zero: the original assembler encoded move that way.
# Integrator evidence review 2026-12-03 (calibrated over 620 C-matched SF1 MAIN functions; agents/_wip/integrator/asm/EVIDENCE.md):
# - trapping neg at 0x800C6D8C - 0 of 620 C-matched functions; t-registers only, v1 never written; hand 64-bit negate.

	.set	noreorder
	.set	noat
	.text
	.globl	EGSMathFIXMul
	.ent	EGSMathFIXMul
EGSMathFIXMul:
	# int EGSMathFIXMul(int a /*a0*/, int b /*a1*/)
	# Returns (a * b) >> 12 using the full 64-bit product, rounding toward zero for
	# negative results (the product is negated, shifted, and negated back).
	mult	$a0, $a1
	mfhi	$t0			# t0 = high word
	bltz	$t0, .Lnegative
	mflo	$t1			# t1 = low word (delay slot)
	sll	$t0, $t0, 20		# positive: (hi << 20) | (lo >> 12)
	srl	$t1, $t1, 12
	jr	$ra
	addu	$v0, $t0, $t1
.Lnegative:
	subu	$t1, $zero, $t1		# 64-bit negate: lo = -lo
	bnez	$t1, .Lno_carry
	nor	$t0, $t0, $zero		# hi = ~hi (delay slot)
	addiu	$t0, $t0, 1		# lo was 0: carry into hi
.Lno_carry:
	sll	$t0, $t0, 20
	srl	$t1, $t1, 12
	addu	$v0, $t0, $t1		# |product| >> 12
	jr	$ra
	sub	$v0, $zero, $v0		# negate the result (delay slot)
	.end	EGSMathFIXMul
