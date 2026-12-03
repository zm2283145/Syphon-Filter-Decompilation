# EGSCompMatrixLV - retail SCUS_942.40 0x800C733C, 748 bytes (SIPHON.MAP name EGSCompMatrixLV)
#
# Ported from the Syphon Filter 3 match (egs_comp_matrix_lv.s); the routine assembles byte-identical to SF1 retail.
# Judged hand-written assembly: leaf GTE routine without a frame: control registers loaded with ctc2 and raw cop2 MVMVA commands, packed-halfword shuffling by hand; gcc 2.7.2 cannot emit cop2 code and never lays frames out this way.
# SF1 evidence (agents/_wip/integrator/asm/evid_sf1.py, calibrated over the C-matched SF1 functions): trap=0|at_arith=0|bgez0=0|t-no-v1=True|addi_sp=0|gte=37|calls=0|frame=False|nonABI_inputs=[]|first=lw $8,0($4)
# Matched as an assembly source file (user decision 2026-12-03 10:44, second).
# Register copies are written as addu rd, rs, $zero: the original assembler encoded move that way.

	.set	noreorder
	.set	noat
	.text
	.globl	EGSCompMatrixLV
	.ent	EGSCompMatrixLV
EGSCompMatrixLV:
	lw	$t0, 0($a0)
	lw	$t1, 4($a0)
	lw	$t2, 8($a0)
	lw	$t3, 12($a0)
	lw	$t4, 16($a0)
	lui	$t5, 0xfffc
	ori	$t5, $t5, 0xfffc
	sll	$t0, $t0, 0x2
	and	$t0, $t0, $t5
	sll	$t1, $t1, 0x2
	and	$t1, $t1, $t5
	sll	$t2, $t2, 0x2
	and	$t2, $t2, $t5
	sll	$t3, $t3, 0x2
	and	$t3, $t3, $t5
	sll	$t4, $t4, 0x2
	and	$t4, $t4, $t5
	ctc2	$t0, $0
	ctc2	$t1, $1
	ctc2	$t2, $2
	ctc2	$t3, $3
	ctc2	$t4, $4
	lhu	$t0, 0($a1)
	lw	$t1, 4($a1)
	lw	$t2, 12($a1)
	lui	$at, 0xffff
	and	$t1, $t1, $at
	or	$t0, $t0, $t1
	mtc2	$t0, $0
	mtc2	$t2, $1
	nop
	nop
	.word	0x4a486012		# MVMVA
	lhu	$t0, 2($a1)
	lw	$t1, 8($a1)
	lh	$t2, 14($a1)
	sll	$t1, $t1, 0x10
	or	$t0, $t0, $t1
	mfc2	$t3, $9
	mfc2	$t4, $10
	mfc2	$t5, $11
	mtc2	$t0, $0
	mtc2	$t2, $1
	nop
	nop
	.word	0x4a486012		# MVMVA
	lhu	$t0, 4($a1)
	lw	$t1, 8($a1)
	lw	$t2, 16($a1)
	lui	$at, 0xffff
	and	$t1, $t1, $at
	or	$t0, $t0, $t1
	mfc2	$t6, $9
	mfc2	$t7, $10
	mfc2	$t8, $11
	mtc2	$t0, $0
	mtc2	$t2, $1
	nop
	nop
	.word	0x4a486012		# MVMVA
	lui	$t9, 0xffff
	sra	$t3, $t3, 0x2
	andi	$t3, $t3, 0xffff
	sll	$t6, $t6, 0x10
	sra	$t6, $t6, 0x2
	and	$t6, $t6, $t9
	or	$t6, $t6, $t3
	sw	$t6, 0($a2)
	sra	$t5, $t5, 0x2
	andi	$t5, $t5, 0xffff
	sll	$t8, $t8, 0x10
	sra	$t8, $t8, 0x2
	and	$t8, $t8, $t9
	or	$t8, $t8, $t5
	sw	$t8, 12($a2)
	mfc2	$t0, $9
	mfc2	$t1, $10
	mfc2	$t9, $11
	nop
	sra	$t9, $t9, 0x2
	sw	$t9, 16($a2)
	lui	$t9, 0xffff
	sll	$t4, $t4, 0x10
	sra	$t4, $t4, 0x2
	and	$t4, $t4, $t9
	sra	$t0, $t0, 0x2
	andi	$t0, $t0, 0xffff
	or	$t0, $t0, $t4
	sw	$t0, 4($a2)
	sra	$t7, $t7, 0x2
	andi	$t7, $t7, 0xffff
	sll	$t1, $t1, 0x10
	sra	$t1, $t1, 0x2
	and	$t1, $t1, $t9
	or	$t1, $t1, $t7
	sw	$t1, 8($a2)
	lw	$t0, 20($a1)
	lw	$t1, 24($a1)
	lw	$t2, 28($a1)
	bgez	$t0, .LEGSCompMatrixLV_DF0
	nop
	negu	$t0, $t0
	sra	$t3, $t0, 0xf
	negu	$t3, $t3
	andi	$t0, $t0, 0x7fff
	j	.LEGSCompMatrixLV_DF8
	negu	$t0, $t0
.LEGSCompMatrixLV_DF0:
	sra	$t3, $t0, 0xf
	andi	$t0, $t0, 0x7fff
.LEGSCompMatrixLV_DF8:
	bgez	$t1, .LEGSCompMatrixLV_E18
	nop
	negu	$t1, $t1
	sra	$t4, $t1, 0xf
	negu	$t4, $t4
	andi	$t1, $t1, 0x7fff
	j	.LEGSCompMatrixLV_E20
	negu	$t1, $t1
.LEGSCompMatrixLV_E18:
	sra	$t4, $t1, 0xf
	andi	$t1, $t1, 0x7fff
.LEGSCompMatrixLV_E20:
	bgez	$t2, .LEGSCompMatrixLV_E40
	nop
	negu	$t2, $t2
	sra	$t5, $t2, 0xf
	negu	$t5, $t5
	andi	$t2, $t2, 0x7fff
	j	.LEGSCompMatrixLV_E48
	negu	$t2, $t2
.LEGSCompMatrixLV_E40:
	sra	$t5, $t2, 0xf
	andi	$t2, $t2, 0x7fff
.LEGSCompMatrixLV_E48:
	mtc2	$t3, $9
	mtc2	$t4, $10
	mtc2	$t5, $11
	nop
	nop
	.word	0x4a41e012		# MVMVA
	mfc2	$t3, $25
	mfc2	$t4, $26
	mfc2	$t5, $27
	mtc2	$t0, $9
	mtc2	$t1, $10
	mtc2	$t2, $11
	nop
	nop
	.word	0x4a49e012		# MVMVA
	bgez	$t3, .LEGSCompMatrixLV_E9C
	nop
	negu	$t3, $t3
	sll	$t3, $t3, 0x3
	j	.LEGSCompMatrixLV_EA0
	negu	$t3, $t3
.LEGSCompMatrixLV_E9C:
	sll	$t3, $t3, 0x3
.LEGSCompMatrixLV_EA0:
	bgez	$t4, .LEGSCompMatrixLV_EB8
	nop
	negu	$t4, $t4
	sll	$t4, $t4, 0x3
	j	.LEGSCompMatrixLV_EBC
	negu	$t4, $t4
.LEGSCompMatrixLV_EB8:
	sll	$t4, $t4, 0x3
.LEGSCompMatrixLV_EBC:
	bgez	$t5, .LEGSCompMatrixLV_ED4
	nop
	negu	$t5, $t5
	sll	$t5, $t5, 0x3
	j	.LEGSCompMatrixLV_ED8
	negu	$t5, $t5
.LEGSCompMatrixLV_ED4:
	sll	$t5, $t5, 0x3
.LEGSCompMatrixLV_ED8:
	mfc2	$t0, $25
	mfc2	$t1, $26
	mfc2	$t2, $27
	addu	$t0, $t0, $t3
	addu	$t1, $t1, $t4
	addu	$t2, $t2, $t5
	lw	$t3, 20($a0)
	lw	$t4, 24($a0)
	lw	$t5, 28($a0)
	sll	$t3, $t3, 0x2
	sll	$t4, $t4, 0x2
	sll	$t5, $t5, 0x2
	addu	$t0, $t0, $t3
	addu	$t1, $t1, $t4
	addu	$t2, $t2, $t5
	sra	$t0, $t0, 0x2
	sra	$t1, $t1, 0x2
	sra	$t2, $t2, 0x2
	sw	$t0, 20($a2)
	sw	$t1, 24($a2)
	jr	$ra
	sw	$t2, 28($a2)
	.end	EGSCompMatrixLV
