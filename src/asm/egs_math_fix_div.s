# EGSMathFIXDiv - retail SCUS_942.40 0x800C6D90, 148 bytes (SIPHON.MAP name EGSMathFIXDiv)
#
# Ported from the Syphon Filter 3 match (egs_math_fix_div.s); the routine assembles byte-identical to SF1 retail.
# Judged hand-written assembly: 20.12 fixed-point divide built from two divu steps with the divide-by-zero checks
# written out by hand (divu $zero form, bne/break 7), an unconditional 'bgez $zero' branch, trapping-free negation
# with neg, and a leaf word copy with the loop test in the delay-slot pattern; not gcc 2.7.2 output.
# int EGSMathFIXDiv(int a, int b): returns (a << 12) / b with saturation to 0x7fffffff for b == 0.
# EGSMiscCopyWords (0x8001072C), which follows in the same retail object, stays a C target.
# SF1 evidence (agents/_wip/integrator/asm/evid_sf1.py, calibrated over the C-matched SF1 functions): trap=3@0x800C6DB0,0x800C6DBC,0x800C6E18|at_arith=0|bgez0=1@0x800C6DA0|t-no-v1=True|addi_sp=0|gte=0|calls=0|frame=False|nonABI_inputs=[]|first=bne $5,$0,0x800c6da8
# Matched as an assembly source file (user decision 2026-12-03 10:44, second).
# Register copies are written as addu rd, rs, $zero: the original assembler encoded move that way.

	.set	noreorder
	.set	noat
	.text
	.globl	EGSMathFIXDiv
	.ent	EGSMathFIXDiv
EGSMathFIXDiv:
	# --- b == 0: saturate. t0 keeps the sign of the result (a ^ b).
	bne	$a1, $zero, .LEGSMathFIXDiv_6B0
	xor	$t0, $a0, $a1
	lui	$v0, 0x7fff			# v0 = 0x7fffffff
	ori	$v0, $v0, 0xffff
	bgez	$zero, .LEGSMathFIXDiv_718	# 'b' encoded as bgez zero (never gcc)
	nop
.LEGSMathFIXDiv_6B0:
	# --- work on |a| and |b| (trapping neg, never emitted by gcc)
	bgez	$a0, .LEGSMathFIXDiv_6BC
	nop
	neg	$a0, $a0
.LEGSMathFIXDiv_6BC:
	bgez	$a1, .LEGSMathFIXDiv_6C8
	sll	$t1, $a0, 0xc			# t1 = |a| << 12 (low 32 bits)
	neg	$a1, $a1
.LEGSMathFIXDiv_6C8:
	# --- first step: v0 = (|a| << 12) / |b| (divide-by-zero check written out)
	divu	$zero, $t1, $a1
	bne	$a1, $zero, .LEGSMathFIXDiv_6D8
	nop
	break	0x00000007
.LEGSMathFIXDiv_6D8:
	mflo	$zero
	mflo	$v0
	# --- bits of |a| shifted out above bit 31 (|a| >> 20): add their share
	srl	$t2, $a0, 0x14
	beq	$t2, $zero, .LEGSMathFIXDiv_718
	lui	$t3, 0x8000
	divu	$zero, $t3, $a1		# t4 = 0x80000000 / |b|
	bne	$a1, $zero, .LEGSMathFIXDiv_6FC
	nop
	break	0x00000007
.LEGSMathFIXDiv_6FC:
	mflo	$zero
	mflo	$t4
	sll	$t2, $t2, 0x1			# (|a| >> 20) * 2 * (2^31 / |b|) = high part / |b|
	nop
	multu	$t2, $t4
	mflo	$t3
	addu	$v0, $v0, $t3
.LEGSMathFIXDiv_718:
	# --- apply the sign
	bgez	$t0, .LEGSMathFIXDiv_724
	nop
	neg	$v0, $v0
.LEGSMathFIXDiv_724:
	jr	$ra
	nop

	.end	EGSMathFIXDiv
