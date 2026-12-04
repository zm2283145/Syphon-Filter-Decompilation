# iegsSetupGTE_800D2168 - retail SCUS_942.40 0x800D2168, 700 bytes (AUTHORED name (fourth copy of the SetupGTE template; prototype static, no SIPHON.MAP entry))
#
# Ported from the Syphon Filter 3 match (iegs_setup_gte_8001b994.s); the routine assembles byte-identical to SF1 retail.
# Judged hand-written assembly: same template as EGSDisplaySetupGTE (s-registers saved from 0($sp), raw cop2 commands); gcc 2.7.2 cannot emit cop2 code and never lays frames out this way.
# SF1 evidence (agents/_wip/integrator/asm/evid_sf1.py, calibrated over the C-matched SF1 functions): trap=3@0x800D23C8,0x800D23CC,0x800D23D0|at_arith=0|bgez0=0|t-no-v1=True|addi_sp=0|gte=66|calls=0|frame=True|nonABI_inputs=[]|first=addiu $29,$29,-36
# Matched as an assembly source file (user decision 2026-12-03 10:44, second).
# Register copies are written as addu rd, rs, $zero: the original assembler encoded move that way.

	.set	noreorder
	.set	noat
	.text
	.globl	iegsSetupGTE_800D2168
	.ent	iegsSetupGTE_800D2168
iegsSetupGTE_800D2168:
	addiu	$sp, $sp, -36
	sw	$s0, 0($sp)
	sw	$s1, 4($sp)
	sw	$s2, 8($sp)
	sw	$s3, 12($sp)
	sw	$s4, 16($sp)
	sw	$s5, 20($sp)
	sw	$s6, 24($sp)
	sw	$s7, 28($sp)
	sw	$fp, 32($sp)
	lui	$fp, 0x1f80
	lw	$t0, 944($fp)
	lw	$t1, 948($fp)
	lw	$t2, 952($fp)
	lw	$t3, 956($fp)
	lw	$t4, 960($fp)
	ctc2	$t0, $0
	ctc2	$t1, $1
	ctc2	$t2, $2
	ctc2	$t3, $3
	ctc2	$t4, $4
	lhu	$t0, 0($a0)
	lw	$t1, 4($a0)
	lw	$t2, 12($a0)
	lui	$t8, 0xffff
	and	$t1, $t1, $t8
	or	$t0, $t0, $t1
	mtc2	$t0, $0
	mtc2	$t2, $1
	nop
	nop
	.word	0x4a486012		# MVMVA
	lhu	$t0, 2($a0)
	lw	$t1, 8($a0)
	lh	$t2, 14($a0)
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
	lhu	$t0, 4($a0)
	lw	$t1, 8($a0)
	lw	$t2, 16($a0)
	and	$t1, $t1, $t8
	or	$t0, $t0, $t1
	mfc2	$t6, $9
	mfc2	$t7, $10
	mfc2	$t8, $11
	mtc2	$t0, $0
	mtc2	$t2, $1
	nop
	nop
	.word	0x4a486012		# MVMVA
	andi	$t3, $t3, 0xffff
	sll	$t6, $t6, 0x10
	or	$s0, $t6, $t3
	andi	$t5, $t5, 0xffff
	sll	$t8, $t8, 0x10
	or	$s3, $t5, $t8
	mfc2	$t0, $9
	mfc2	$t1, $10
	andi	$t0, $t0, 0xffff
	sll	$t4, $t4, 0x10
	or	$s1, $t0, $t4
	andi	$t7, $t7, 0xffff
	sll	$t1, $t1, 0x10
	or	$s2, $t1, $t7
	mfc2	$s4, $11
	ctc2	$s0, $8
	ctc2	$s1, $9
	ctc2	$s2, $10
	ctc2	$s3, $11
	ctc2	$s4, $12
	lw	$t0, 976($fp)
	lw	$t1, 980($fp)
	lw	$t2, 984($fp)
	lw	$t3, 988($fp)
	lw	$t4, 992($fp)
	ctc2	$t0, $0
	ctc2	$t1, $1
	ctc2	$t2, $2
	ctc2	$t3, $3
	ctc2	$t4, $4
	lwc2	$9, 20($a0)
	lwc2	$10, 24($a0)
	lwc2	$11, 28($a0)
	nop
	nop
	.word	0x4a49e012		# MVMVA
	mfc2	$s5, $25
	mfc2	$s6, $26
	mfc2	$s7, $27
	lhu	$t0, 0($a0)
	lw	$t1, 4($a0)
	lw	$t2, 12($a0)
	lui	$t8, 0xffff
	and	$t1, $t1, $t8
	or	$t0, $t0, $t1
	mtc2	$t0, $0
	mtc2	$t2, $1
	nop
	nop
	.word	0x4a486012		# MVMVA
	lhu	$t0, 2($a0)
	lw	$t1, 8($a0)
	lh	$t2, 14($a0)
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
	lhu	$t0, 4($a0)
	lw	$t1, 8($a0)
	lw	$t2, 16($a0)
	and	$t1, $t1, $t8
	or	$t0, $t0, $t1
	mfc2	$t6, $9
	mfc2	$t7, $10
	mfc2	$t8, $11
	mtc2	$t0, $0
	mtc2	$t2, $1
	nop
	nop
	.word	0x4a486012		# MVMVA
	andi	$t3, $t3, 0xffff
	sll	$t6, $t6, 0x10
	or	$s0, $t6, $t3
	andi	$t5, $t5, 0xffff
	sll	$t8, $t8, 0x10
	or	$s3, $t5, $t8
	mfc2	$t0, $9
	mfc2	$t1, $10
	andi	$t0, $t0, 0xffff
	sll	$t4, $t4, 0x10
	or	$s1, $t0, $t4
	andi	$t7, $t7, 0xffff
	sll	$t1, $t1, 0x10
	or	$s2, $t1, $t7
	mfc2	$s4, $11
	lw	$t0, 996($fp)
	lw	$t1, 1000($fp)
	lw	$t2, 1004($fp)
	add	$s5, $s5, $t0
	add	$s6, $s6, $t1
	add	$s7, $s7, $t2
	ctc2	$s0, $0
	ctc2	$s1, $1
	ctc2	$s2, $2
	ctc2	$s3, $3
	ctc2	$s4, $4
	ctc2	$s5, $5
	ctc2	$s6, $6
	ctc2	$s7, $7
	lw	$fp, 32($sp)
	lw	$s7, 28($sp)
	lw	$s6, 24($sp)
	lw	$s5, 20($sp)
	lw	$s4, 16($sp)
	lw	$s3, 12($sp)
	lw	$s2, 8($sp)
	lw	$s1, 4($sp)
	lw	$s0, 0($sp)
	addiu	$sp, $sp, 36
	jr	$ra
	nop
	.end	iegsSetupGTE_800D2168
