# EGSFastCalculateZ - retail SCUS_942.40 0x800C6F08, 60 bytes (SIPHON.MAP name EGSFastCalculateZ)
#
# Ported from the Syphon Filter 3 match (egs_fast_calculate_z.s); the routine assembles byte-identical to SF1 retail.
# Judged hand-written assembly: a GTE routine that packs VXY0 by hand, waits with explicit nops for the GTE pipeline,
# issues RTPS as a raw cop2 word and works only in t-registers with no stack frame; gcc 2.7.2 cannot emit cop2 code.
# SF1 evidence (agents/_wip/integrator/asm/evid_sf1.py, calibrated over the C-matched SF1 functions): trap=1@0x800C6F0C|at_arith=0|bgez0=0|t-no-v1=True|addi_sp=0|gte=4|calls=0|frame=False|nonABI_inputs=[]|first=addu $8,$5,$0
# Matched as an assembly source file (user decision 2026-12-03 10:44, second).
# Register copies are written as addu rd, rs, $zero: the original assembler encoded move that way.

	.set	noreorder
	.set	noat
	.text
	.globl	EGSFastCalculateZ
	.ent	EGSFastCalculateZ
EGSFastCalculateZ:
	# int EGSFastCalculateZ(int x /*a0*/, int y /*a1*/, int z /*a2*/)
	# Transforms (x, -y, z) by the current GTE rotation/translation and returns the screen depth SZ3.
	addu	$t0, $a1, $zero
	neg	$t0, $t0		# the engine's y axis points down: VY0 = -y
	sll	$t0, $t0, 16
	andi	$a0, $a0, 0xffff
	or	$t0, $t0, $a0		# VXY0 = (-y << 16) | (x & 0xffff)
	mtc2	$t0, $0			# VXY0
	mtc2	$a2, $1			# VZ0 = z
	nop
	nop
	.word	0x4a180001		# RTPS (perspective-transform vector 0)
	nop
	mfc2	$t0, $19		# SZ3
	nop
	jr	$ra
	addu	$v0, $t0, $zero
	.end	EGSFastCalculateZ
