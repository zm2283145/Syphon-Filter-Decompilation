# EGSDisplaySortSmallHMD - retail SCUS_942.40 0x800D2424, 1068 bytes (SIPHON.MAP name EGSDisplaySortSmallHMD by position (prototype 0x800CC6D4, after the SetupGTE copies; the SF2 map entry is 1068 bytes as here))
#
# Judged hand-written assembly: same routine as the Syphon Filter 3 hand-written match egs_display_sort_small_hmd.s (SF3 1120 bytes, 88% similar), which was judged
# hand-written (raw cop2 commands with pipeline nops, non-ABI register interfaces, trapping add/sub, frames without the
# argument home area gcc 2.7.2 always reserves). SF1 evidence (agents/_wip/integrator/asm/evid_sf1.py, calibrated over the
# C-matched SF1 functions): trap=11@0x800D254C,0x800D2638,0x800D269C,0x800D26A4|at_arith=4@0x800D2704,0x800D272C,0x800D2748,0x800D2810|bgez0=0|t-no-v1=False|addi_sp=0|gte=41|calls=1|frame=True|nonABI_inputs=[]|first=addiu $29,$29,-80
# Converted from the SF1 retail disassembly with a dis2s.py port (labels, ABI register names, GTE command names,
# named call targets); per-instruction commentary still to be added.
# Matched as an assembly source file (user decision 2026-12-03 10:44, second).
	.set	noreorder
	.set	noat
	.text
	.globl	EGSDisplaySortSmallHMD
	.ent	EGSDisplaySortSmallHMD
EGSDisplaySortSmallHMD:
	addiu	$sp, $sp, -80
	sw	$s1, 24($sp)
	sw	$s2, 28($sp)
	sw	$s3, 32($sp)
	sw	$s4, 36($sp)
	sw	$s5, 40($sp)
	sw	$s6, 44($sp)
	sw	$s7, 48($sp)
	sw	$s0, 52($sp)
	sw	$ra, 56($sp)
	sw	$fp, 60($sp)
	lui	$t7, 0x1f80
	addiu	$t0, $t7, 192
	addiu	$t1, $t7, 188
	lui	$t2, 0x8011
	lw	$t2, 25900($t2)
	lui	$t3, 0x8011
	lw	$t3, 25904($t3)
	sw	$t0, 0($t1)
	sw	$t2, 1008($t7)
	sw	$t3, 1012($t7)
	lui	$t0, 0x8011
	lh	$t0, 25678($t0)
	nop
	sw	$t0, 4($sp)
	lui	$t0, 0x8011
	lw	$t0, 25884($t0)
	nop
	sw	$t0, 8($sp)
	sw	$a3, 76($sp)
	sw	$a2, 72($sp)
	sra	$s5, $a1, 0x10
	andi	$a1, $a1, 0xffff
	sw	$a1, 68($sp)
	lui	$fp, 0x8013
	addiu	$fp, $fp, -9320
	lui	$s7, 0x1f80
	lw	$t0, 0($fp)
	lw	$t1, 4($fp)
	lw	$t2, 8($fp)
	lw	$t3, 12($fp)
	lw	$t4, 16($fp)
	sw	$t0, 944($s7)
	sw	$t1, 948($s7)
	sw	$t2, 952($s7)
	sw	$t3, 956($s7)
	sw	$t4, 960($s7)
	lui	$fp, 0x8013
	addiu	$fp, $fp, 3288
	lw	$t0, 0($fp)
	lw	$t1, 4($fp)
	lw	$t2, 8($fp)
	lw	$t3, 12($fp)
	lw	$t4, 16($fp)
	lw	$t5, 20($fp)
	lw	$t6, 24($fp)
	lw	$t7, 28($fp)
	sw	$t0, 976($s7)
	sw	$t1, 980($s7)
	sw	$t2, 984($s7)
	sw	$t3, 988($s7)
	sw	$t4, 992($s7)
	sw	$t5, 996($s7)
	sw	$t6, 1000($s7)
	sw	$t7, 1004($s7)
	lui	$t0, 0x24ff
	ori	$t0, $t0, 0xffff
	sw	$t0, 64($sp)
	addiu	$s1, $a0, 36
	lui	$s4, 0x8013
	lw	$s4, -14176($s4)
	lw	$t1, 8($a0)
	addiu	$s2, $a0, 36
	sll	$t2, $t1, 0x2
	add	$s2, $s2, $t2
	lw	$t0, 76($sp)
	nop
	lw	$t1, 24($t0)
	lw	$s3, 4($a0)
	sw	$t1, 76($sp)
	lui	$v1, 0x1f80
.LEGSDisplaySortSmallHMD_2568:
	lw	$a0, 0($t1)
	jal	iegsSetupGTE_800D2168
	nop
	lui	$t6, 0x1f80
	lw	$t6, 1012($t6)
	lw	$t0, 8($sp)
	sll	$t4, $t6, 0x10
	or	$t5, $t4, $t6
	lw	$t1, 0($t0)
	lw	$t2, 4($t0)
	lw	$t3, 8($t0)
	or	$t1, $t1, $t4
	ctc2	$t1, $16
	or	$t2, $t2, $t6
	ctc2	$t2, $17
	ctc2	$t5, $18
	or	$t3, $t3, $t4
	ctc2	$t3, $19
	ctc2	$t5, $20
	addiu	$t0, $t0, 12
	sw	$t0, 8($sp)
	lw	$s7, 8($s2)
	addiu	$fp, $s2, 68
	addu	$t9, $v1, $zero
.LEGSDisplaySortSmallHMD_25C8:
	lwc2	$0, 0($fp)
	lwc2	$1, 4($fp)
	lwc2	$2, 8($fp)
	lwc2	$3, 12($fp)
	lwc2	$4, 16($fp)
	lwc2	$5, 20($fp)
	nop
	nop
	.word	0x4a280030		# RTPT
	addiu	$s7, $s7, -1
	addiu	$fp, $fp, 24
	swc2	$12, 0($t9)
	swc2	$17, 4($t9)
	swc2	$13, 8($t9)
	swc2	$18, 12($t9)
	swc2	$14, 16($t9)
	swc2	$19, 20($t9)
	bne	$s7, $zero, .LEGSDisplaySortSmallHMD_25C8
	addiu	$t9, $t9, 24
	addiu	$s3, $s3, -1
	beq	$s3, $zero, .LEGSDisplaySortSmallHMD_2644
	lw	$t0, 0($s2)
	lw	$t1, 76($sp)
	nop
	addiu	$t1, $t1, 4
	lhu	$t2, 52($s2)
	sw	$t1, 76($sp)
	sll	$t2, $t2, 0x3
	add	$v1, $v1, $t2
	j	.LEGSDisplaySortSmallHMD_2568
	addu	$s2, $s2, $t0
.LEGSDisplaySortSmallHMD_2644:
	lwc2	$6, 64($sp)
	mtc2	$zero, $8
	addiu	$t0, $zero, 4095
	mtc2	$t0, $0
	mtc2	$t0, $1
	nop
	nop
	.word	0x4ae80413		# NCDS
	lw	$s7, 4($s2)
	nop
	addiu	$s7, $s7, -1
	addiu	$s0, $zero, -4
	lui	$t9, 0x1f80
	lw	$t6, 68($sp)
	nop
	mthi	$t6
	lw	$t1, 72($sp)
	nop
	mtlo	$t1
.LEGSDisplaySortSmallHMD_2690:
	lw	$t2, 8($s1)
	lw	$t1, 12($s1)
	srl	$t3, $t2, 0x10
	add	$t3, $t3, $t9
	srl	$t5, $t1, 0x10
	add	$t5, $t5, $t9
	andi	$t4, $t1, 0xffff
	add	$t4, $t4, $t9
	lwc2	$12, 0($t3)
	lw	$t6, 4($t3)
	lwc2	$13, 0($t4)
	lw	$t7, 4($t4)
	lwc2	$14, 0($t5)
	lw	$t8, 4($t5)
	add	$t6, $t6, $t7
	.word	0x4b400006		# NCLIP
	add	$t6, $t6, $t8
	srl	$s6, $t6, 0x2
	beq	$s6, $zero, .LEGSDisplaySortSmallHMD_27A4
	mfhi	$t6
	mflo	$t1
	addu	$t8, $s6, $zero
	sub	$s6, $s6, $t6
	and	$t7, $s6, $s0
	add	$t7, $t7, $t1
	mfc2	$t6, $24
	lw	$t0, 0($s1)
	blez	$t6, .LEGSDisplaySortSmallHMD_27A4
	lw	$t1, 4($s1)
	slti	$at, $t6, 65
	beq	$at, $zero, .LEGSDisplaySortSmallHMD_2754
	nop
	mfc2	$s6, $12
	nop
	sll	$t6, $s6, 0x10
	sra	$t6, $t6, 0x10
	bgtz	$t6, .LEGSDisplaySortSmallHMD_272C
	nop
	neg	$t6, $t6
.LEGSDisplaySortSmallHMD_272C:
	slti	$at, $t6, 195
	beq	$at, $zero, .LEGSDisplaySortSmallHMD_27A4
	nop
	sra	$t6, $s6, 0x10
	bgtz	$t6, .LEGSDisplaySortSmallHMD_2748
	nop
	neg	$t6, $t6
.LEGSDisplaySortSmallHMD_2748:
	slti	$at, $t6, 123
	beq	$at, $zero, .LEGSDisplaySortSmallHMD_27A4
	nop
.LEGSDisplaySortSmallHMD_2754:
	lw	$t6, 0($t7)
	lui	$s6, 0x700
	sll	$t6, $t6, 0x8
	srl	$t6, $t6, 0x8
	andi	$fp, $s5, 0x10
	bne	$fp, $zero, .LEGSDisplaySortSmallHMD_2804
	lw	$fp, 4($sp)
	nop
	or	$t6, $t6, $s6
	sw	$t6, 0($s4)
	swc2	$22, 4($s4)
	swc2	$12, 8($s4)
	sw	$t0, 12($s4)
	swc2	$13, 16($s4)
	sw	$t1, 20($s4)
	swc2	$14, 24($s4)
	sh	$t2, 28($s4)
	sw	$s4, 0($t7)
	sb	$zero, 3($t7)
	addiu	$s4, $s4, 32
.LEGSDisplaySortSmallHMD_27A4:
	addiu	$s1, $s1, 16
	bne	$s7, $zero, .LEGSDisplaySortSmallHMD_2690
	addiu	$s7, $s7, -1
	lui	$at, 0x8013
	sw	$s4, -14176($at)
	lw	$fp, 60($sp)
	lw	$ra, 56($sp)
	lw	$s0, 52($sp)
	lw	$s7, 48($sp)
	lw	$s6, 44($sp)
	lw	$s5, 40($sp)
	lw	$s4, 36($sp)
	lw	$s3, 32($sp)
	lw	$s2, 28($sp)
	lw	$s1, 24($sp)
	addiu	$sp, $sp, 80
	addu	$t3, $zero, $zero
	ctc2	$t3, $16
	ctc2	$t3, $17
	ctc2	$t3, $18
	ctc2	$t3, $19
	ctc2	$t3, $20
	jr	$ra
	nop
.LEGSDisplaySortSmallHMD_2804:
	lui	$t3, 0x1f80
	lw	$t3, 1008($t3)
	lui	$s6, 0x400
	slt	$at, $s4, $t3
	beq	$at, $zero, .LEGSDisplaySortSmallHMD_27A4
	lui	$s6, 0x400
	or	$t6, $t6, $s6
	sw	$t6, 0($s4)
	lui	$t3, 0x2000
	ori	$t3, $t3, 0xff48
	sw	$t3, 4($s4)
	swc2	$12, 8($s4)
	swc2	$13, 12($s4)
	swc2	$14, 16($s4)
	sw	$t8, 20($s4)
	sw	$s4, 0($t7)
	sb	$zero, 3($t7)
	j	.LEGSDisplaySortSmallHMD_27A4
	addiu	$s4, $s4, 24
	.end	EGSDisplaySortSmallHMD
