# LOSMathFIX_ValueMultiply - retail SCUS_942.40 0x800779F4, 36 bytes; prototype 0x80077380 (SIPHON.MAP).
# One of six contiguous LOSMath routines (0x80077874..0x80077BFC) that are all hand-written:
#
# Judged hand-written assembly: no frames, only t-registers, raw HI/LO reads for 20.12
# fixed-point products, GTE (cop2) LZC/SQR/GPF/RTPS sequences with hand-placed hazard
# nops, trapping add/sub/neg forms and an absolute 'j' inside a leaf - none of this is
# gcc 2.7.2 output. Matched as an assembly source file (user decision 2026-12-03 10:44).
# Register copies are written as addu rd, rs, $zero: the original assembler encoded move that way.
# SQRT is the PsyQ libgte square-root table (main data, 0x8010FDB8); LOSVectorNormal indexes
# it as SQRT+420 + 2*(n-64), exactly as the prototype does (prototype SQRT+420).
# Verified byte-exact at its retail address by tools/matching.py (asm_source, GNU as R3000).
# Integrator evidence review 2026-12-03 (calibrated over 620 C-matched SF1 MAIN functions; agents/_wip/integrator/asm/EVIDENCE.md):
# - mfhi/mflo are split around the shift (mfhi a0; sll; mflo a1) and written back into the argument registers, and the halves are combined with addu;
# - C experiments ((long long)a*b>>12, and an explicit hi<<20 + lo>>12 form) with gcc-2.7.2 psx and cdk give paired mfhi/mflo into t-registers, 'or' and a dead sra - 1/11 and 0/9 words in common;
# - same hand macro as DotProduct/CrossProduct and sits inside the contiguous hand-written group.

	.set	noreorder
	.set	noat
	.text

# int LOSMathFIX_ValueMultiply(int a /*a0*/, int b /*a1*/, int *out /*a2*/)
# *out = (a * b) >> 12 (20.12); returns 0.
	.globl	LOSMathFIX_ValueMultiply
	.ent	LOSMathFIX_ValueMultiply
LOSMathFIX_ValueMultiply:
	mult	$a0, $a1
	mfhi	$a0
	sll	$v0, $a0, 20
	mflo	$a1
	srl	$v1, $a1, 12
	addu	$v0, $v0, $v1
	sw	$v0, 0($a2)
	jr	$ra
	addu	$v0, $zero, $zero
	.end	LOSMathFIX_ValueMultiply
