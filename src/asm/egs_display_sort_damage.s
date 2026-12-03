# EGSDisplaySortDamage - retail SCUS_942.40 0x800D69D8, 300 bytes (SIPHON.MAP name EGSDisplaySortDamage)
#
# Ported from the Syphon Filter 3 match (egs_display_sort_damage.s); SF1 lacks one instruction of the SF3 version (the extra addi $t6, 2 step).
# Judged hand-written assembly: a leaf GTE routine (lwc2/swc2, raw RTPT/NCLIP/RTPS cop2 words with explicit pipeline
# nops), trapping add/addi, $at compares and an open-coded OT insertion; gcc 2.7.2 cannot emit cop2 code.
# SF1 evidence (agents/_wip/integrator/asm/evid_sf1.py, calibrated over the C-matched SF1 functions): trap=3@0x800D6A2C,0x800D6A38,0x800D6A40|at_arith=2@0x800D6A44,0x800D6A50|bgez0=0|t-no-v1=True|addi_sp=0|gte=19|calls=0|frame=False|nonABI_inputs=[]|first=lui $24,0x2e28
# Matched as an assembly source file (user decision 2026-12-03 10:44, second).
# Register copies are written as addu rd, rs, $zero: the original assembler encoded move that way.

	.set	noreorder
	.set	noat
	.text
	.globl	EGSDisplaySortDamage
	.ent	EGSDisplaySortDamage
EGSDisplaySortDamage:
	lui	$t8, 0x2e28
	ori	$t8, $t8, 0x2828	# code 0x2E (semi-transparent POLY_FT4), colour 0x282828
	beq	$a1, $zero, 1f
	nop
	lui	$t8, 0x2e00
	ori	$t8, $t8, 0x2800	# a1 != 0: colour 0x002800
1:	lui	$a1, %hi(GsOUT_PACKET_P)
	lw	$a1, %lo(GsOUT_PACKET_P)($a1)	# a1 = packet
	addiu	$t5, $zero, 9		# packet length in words
	lwc2	$0, 0($a0)		# VXY0
	lwc2	$1, 4($a0)		# VZ0
	lwc2	$2, 8($a0)		# VXY1
	lwc2	$3, 12($a0)		# VZ1
	lwc2	$4, 24($a0)		# VXY2 = corner 3
	lwc2	$5, 28($a0)		# VZ2
	nop
	nop
	.word	0x4a280030		# RTPT
	mfc2	$t6, $16		# SZ1
	mfc2	$t1, $17		# SZ2
	nop
	add	$t6, $t6, $t1
	mfc2	$t1, $18		# SZ3
	nop
	add	$t6, $t6, $t1
	srl	$t6, $t6, 2
	addi	$t6, $t6, -50		# depth slot
	slti	$at, $t6, 50
	bne	$at, $zero, .Lreturn	# too near
	nop
	slti	$at, $t6, 4097
	beq	$at, $zero, .Lreturn	# too far
	nop
	.word	0x4b400006		# NCLIP
	mfc2	$t0, $24		# MAC0
	nop
	bltz	$t0, .Lreturn		# back-facing
	nop
	sw	$t8, 4($a1)		# code + colour
	swc2	$12, 8($a1)		# xy0 = SXY0
	lw	$t0, 0($a3)
	nop
	sw	$t0, 12($a1)		# uv0 + clut
	swc2	$13, 16($a1)		# xy1 = SXY1
	lw	$t0, 4($a3)
	nop
	sw	$t0, 20($a1)		# uv1 + tpage
	swc2	$14, 24($a1)		# xy2 = SXY2 (corner 3)
	lw	$t0, 8($a3)
	nop
	sw	$t0, 28($a1)		# uv2
	lwc2	$0, 16($a0)		# corner 2
	lwc2	$1, 20($a0)
	nop
	nop
	.word	0x4a180001		# RTPS
	nop
	swc2	$14, 32($a1)		# xy3 = SXY2
	lw	$t0, 12($a3)
	nop
	sw	$t0, 36($a1)		# uv3
	andi	$t0, $t6, 0xfffc	# byte offset of the OT entry
	addu	$t1, $a2, $zero
	addu	$t0, $t0, $t1
	lw	$t1, 0($t0)
	nop
	sw	$t1, 0($a1)		# packet->tag = *ot
	sb	$t5, 3($a1)		# length
	sw	$a1, 0($t0)		# *ot = packet
	sb	$zero, 3($t0)
	addiu	$a1, $a1, 40
	lui	$at, %hi(GsOUT_PACKET_P)
	sw	$a1, %lo(GsOUT_PACKET_P)($at)
.Lreturn:
	jr	$ra
	nop
	.end	EGSDisplaySortDamage
