# EGSDisplayTMDOnScreen - retail SCUS_942.40 0x800CF06C, 120 bytes (SIPHON.MAP name EGSDisplayTMDOnScreen (first of the three byte-identical OnScreen copies, after the TMD GTE setup, as in the prototype))
#
# Ported from the Syphon Filter 3 match (egs_display_tmd_on_screen.s); the routine assembles byte-identical to SF1 retail.
# Judged hand-written assembly: GTE code with explicit pipeline nops, RTPS as a raw cop2 word, only t-registers, no
# stack frame and the trapping add/sub forms (add/sub instead of addu/subu) that gcc 2.7.2 never emits for int code.
# NOTE (SF3 addresses): EGSDisplayTMDOnScreen (0x80018CB0) and EGSDisplayOnScreen (0x8001ADC4) are byte-identical copies.
# SF1 evidence (agents/_wip/integrator/asm/evid_sf1.py, calibrated over the C-matched SF1 functions): trap=5@0x800CF098,0x800CF0C0,0x800CF0C4,0x800CF0D0|at_arith=0|bgez0=0|t-no-v1=True|addi_sp=0|gte=5|calls=0|frame=False|nonABI_inputs=[]|first=mtc2 $0,$0
# Matched as an assembly source file (user decision 2026-12-03 10:44, second).
# Register copies are written as addu rd, rs, $zero: the original assembler encoded move that way.

	.set	noreorder
	.set	noat
	.text
	.globl	EGSDisplayTMDOnScreen
	.ent	EGSDisplayTMDOnScreen
EGSDisplayTMDOnScreen:
	# int EGSDisplayTMDOnScreen(int maxDepth /*a0*/, int maxScreenX /*a1*/)
	# Transforms the origin of the current GTE frame (rotation/translation already loaded) and tests whether it is
	# on screen: returns 0 when the depth is <= 0 or beyond maxDepth, or when |screen x| >= maxScreenX; otherwise
	# returns 3/4 of the depth (used as the sort depth).
	mtc2	$zero, $0		# VXY0 = 0
	mtc2	$zero, $1		# VZ0 = 0
	nop
	nop
	.word	0x4a180001		# RTPS (perspective-transform vector 0)
	nop
	mfc2	$t1, $19		# t1 = SZ3 (depth)
	nop
	addu	$t3, $t1, $zero		# keep the depth in t3
	blez	$t1, .Loff
	addu	$v0, $zero, $zero
	sub	$t1, $t1, $a0
	bgtz	$t1, .Loff		# deeper than maxDepth
	addu	$v0, $zero, $zero
	mfc2	$t1, $14		# SXY2
	nop
	andi	$t2, $t1, 0xffff
	sll	$t2, $t2, 16
	sra	$t2, $t2, 16		# t2 = screen x (sign-extended low half)
	bgez	$t2, .Lpositive
	nop
	neg	$t2, $t2		# |x|
.Lpositive:
	sub	$t2, $t2, $a1
	bgez	$t2, .Loff		# outside the horizontal limit
	addu	$v0, $zero, $zero
	add	$v0, $t3, $t3
	add	$v0, $v0, $t3
	srl	$v0, $v0, 2		# (3 * depth) >> 2
.Loff:
	jr	$ra
	nop
	.end	EGSDisplayTMDOnScreen
