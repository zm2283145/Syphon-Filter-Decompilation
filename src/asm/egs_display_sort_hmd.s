# EGSDisplaySortHMD - retail SCUS_942.40 0x800D1BE0, 1416 bytes (SIPHON.MAP name EGSDisplaySortHMD (prototype 0x800CBEB0, right after EGSDisplaySetupGTE_SP as here))
#
# Judged hand-written assembly: part of the hand-written GTE display module (the same module Syphon Filter 3 matched as
# hand-written assembly). SF1 evidence (agents/_wip/integrator/asm/evid_sf1.py, calibrated over the C-matched SF1
# functions; trapping add/addi/sub/neg occur in 0 of them): trap=12@0x800D1D08,0x800D1EB0,0x800D1EE8,0x800D1F30|at_arith=6@0x800D1F78,0x800D1FA8,0x800D1FD0,0x800D1FEC|bgez0=0|t-no-v1=False|addi_sp=0|gte=56|calls=1|frame=True|nonABI_inputs=[]|first=addiu $29,$29,-80
# Converted from the SF1 retail disassembly with a dis2s.py port (labels, ABI register names, GTE command names,
# named call targets); per-instruction commentary still to be added.
# Matched as an assembly source file (user decision 2026-12-03 10:44, second).
# SYMS: EGSDisplaySetupGTE_SP=0x800D1924
	.set	noreorder
	.set	noat
	.text
	.globl	EGSDisplaySortHMD
	.ent	EGSDisplaySortHMD
EGSDisplaySortHMD:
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
	sw	$t2, 176($t7)
	sw	$t3, 172($t7)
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
	sw	$t0, 256($s7)
	sw	$t1, 260($s7)
	sw	$t2, 264($s7)
	sw	$t3, 268($s7)
	sw	$t4, 272($s7)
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
	sw	$t0, 288($s7)
	sw	$t1, 292($s7)
	sw	$t2, 296($s7)
	sw	$t3, 300($s7)
	sw	$t4, 304($s7)
	sw	$t5, 308($s7)
	sw	$t6, 312($s7)
	sw	$t7, 316($s7)
	lui	$t0, 0x34ff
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
	lui	$v1, 0x800d
	lw	$v1, 12364($v1)
.LEGSDisplaySortHMD_1D28:
	lw	$a0, 0($t1)
	jal	EGSDisplaySetupGTE_SP
	nop
	lui	$t6, 0x1f80
	lw	$t6, 172($t6)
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
.LEGSDisplaySortHMD_1D88:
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
	swc2	$13, 12($t9)
	swc2	$18, 16($t9)
	swc2	$14, 24($t9)
	swc2	$19, 28($t9)
	bne	$s7, $zero, .LEGSDisplaySortHMD_1D88
	addiu	$t9, $t9, 36
	lw	$s7, 12($s2)
	lwc2	$6, 64($sp)
	mtc2	$zero, $8
	addu	$t9, $v1, $zero
	lui	$t6, 0xff00
.ifdef SF_VERSION_PAL_G
	ori	$t6, $t6, 0xff00		# German retail: mask 0xFF00FF00
.else
	ori	$t6, $t6, 0xff
.endif
.LEGSDisplaySortHMD_1DEC:
	lwc2	$0, 0($fp)
	lwc2	$1, 4($fp)
	lwc2	$2, 8($fp)
	lwc2	$3, 12($fp)
	lwc2	$4, 16($fp)
	lwc2	$5, 20($fp)
	nop
	nop
	.word	0x4af80416		# NCDT
	lui	$t1, 0x1f80
	lw	$t1, 188($t1)
	addu	$t2, $fp, $zero
	lw	$t3, 0($t1)
	nop
	beq	$t3, $zero, .LEGSDisplaySortHMD_1EA0
	addu	$t4, $zero, $zero
	bne	$t2, $t3, .LEGSDisplaySortHMD_1E54
	addiu	$t2, $t2, 8
	mfc2	$t7, $20
	nop
	and	$t7, $t7, $t6
	mtc2	$t7, $20
	addiu	$t1, $t1, 4
	lw	$t3, 0($t1)
	lui	$at, 0x1f80
	sw	$t1, 188($at)
.LEGSDisplaySortHMD_1E54:
	bne	$t2, $t3, .LEGSDisplaySortHMD_1E7C
	addiu	$t2, $t2, 8
	mfc2	$t7, $21
	nop
	and	$t7, $t7, $t6
	mtc2	$t7, $21
	addiu	$t1, $t1, 4
	lw	$t3, 0($t1)
	lui	$at, 0x1f80
	sw	$t1, 188($at)
.LEGSDisplaySortHMD_1E7C:
	bne	$t2, $t3, .LEGSDisplaySortHMD_1EA0
	nop
	mfc2	$t7, $22
	nop
	and	$t7, $t7, $t6
	mtc2	$t7, $22
	addiu	$t1, $t1, 4
	lui	$at, 0x1f80
	sw	$t1, 188($at)
.LEGSDisplaySortHMD_1EA0:
	addiu	$fp, $fp, 24
	swc2	$20, 8($t9)
	swc2	$21, 20($t9)
	swc2	$22, 32($t9)
	addi	$s7, $s7, -1
	bne	$s7, $zero, .LEGSDisplaySortHMD_1DEC
	addiu	$t9, $t9, 36
	addiu	$s3, $s3, -1
	beq	$s3, $zero, .LEGSDisplaySortHMD_1EF4
	lw	$t0, 0($s2)
	lw	$t1, 76($sp)
	nop
	addiu	$t1, $t1, 4
	sw	$t1, 76($sp)
	lhu	$t2, 52($s2)
	addiu	$t3, $zero, 12
	multu	$t2, $t3
	mflo	$t2
	add	$v1, $v1, $t2
	j	.LEGSDisplaySortHMD_1D28
	addu	$s2, $s2, $t0
.LEGSDisplaySortHMD_1EF4:
	lw	$s7, 4($s2)
	nop
	addiu	$s7, $s7, -1
	addiu	$s0, $zero, -4
	lui	$t9, 0x800d
	lw	$t9, 12364($t9)
	lw	$t6, 68($sp)
	nop
	mthi	$t6
	lw	$t1, 72($sp)
	nop
	mtlo	$t1
.LEGSDisplaySortHMD_1F24:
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
	beq	$s6, $zero, .LEGSDisplaySortHMD_2078
	mfhi	$t6
	mflo	$t1
	slti	$at, $s6, 8185
	bne	$at, $zero, .LEGSDisplaySortHMD_1F88
	nop
	addiu	$s6, $zero, 8184
.LEGSDisplaySortHMD_1F88:
	addu	$t8, $s6, $zero
	sub	$s6, $s6, $t6
	and	$t7, $s6, $s0
	add	$t7, $t7, $t1
	mfc2	$t6, $24
	lw	$t0, 0($s1)
	blez	$t6, .LEGSDisplaySortHMD_2078
	lw	$t1, 4($s1)
	slti	$at, $t6, 65
	beq	$at, $zero, .LEGSDisplaySortHMD_1FF8
	nop
	mfc2	$s6, $12
	nop
	sll	$t6, $s6, 0x10
	sra	$t6, $t6, 0x10
	bgtz	$t6, .LEGSDisplaySortHMD_1FD0
	nop
	neg	$t6, $t6
.LEGSDisplaySortHMD_1FD0:
	slti	$at, $t6, 195
	beq	$at, $zero, .LEGSDisplaySortHMD_2078
	nop
	sra	$t6, $s6, 0x10
	bgtz	$t6, .LEGSDisplaySortHMD_1FEC
	nop
	neg	$t6, $t6
.LEGSDisplaySortHMD_1FEC:
	slti	$at, $t6, 123
	beq	$at, $zero, .LEGSDisplaySortHMD_2078
	nop
.LEGSDisplaySortHMD_1FF8:
	lw	$t3, 8($t3)
	lw	$t6, 0($t7)
	lui	$s6, 0x900
	sll	$t6, $t6, 0x8
	srl	$t6, $t6, 0x8
	srl	$at, $t3, 0x18
	beq	$at, $zero, .LEGSDisplaySortHMD_20D8
	andi	$fp, $s5, 0x10
	bne	$fp, $zero, .LEGSDisplaySortHMD_2124
	lw	$fp, 4($sp)
	nop
	bne	$fp, $zero, .LEGSDisplaySortHMD_202C
	nop
.LEGSDisplaySortHMD_202C:
	or	$t6, $t6, $s6
	lw	$t4, 8($t4)
	lw	$t5, 8($t5)
	sw	$t6, 0($s4)
	bgtz	$s5, .LEGSDisplaySortHMD_2048
	lui	$t8, 0x200
	or	$t3, $t3, $t8
.LEGSDisplaySortHMD_2048:
	sw	$t3, 4($s4)
	swc2	$12, 8($s4)
	sw	$t0, 12($s4)
	sw	$t4, 16($s4)
	swc2	$13, 20($s4)
	sw	$t1, 24($s4)
	sw	$t5, 28($s4)
	swc2	$14, 32($s4)
	sh	$t2, 36($s4)
	sw	$s4, 0($t7)
	sb	$zero, 3($t7)
	addiu	$s4, $s4, 40
.LEGSDisplaySortHMD_2078:
	addiu	$s1, $s1, 16
	bne	$s7, $zero, .LEGSDisplaySortHMD_1F24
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
.LEGSDisplaySortHMD_20D8:
	j	.LEGSDisplaySortHMD_2078
	nop
	lui	$s6, 0x700
	or	$t6, $t6, $s6
	sw	$t6, 0($s4)
	lui	$t4, 0xefff
	ori	$t4, $t4, 0xffff
	and	$t3, $t3, $t4
	sw	$t3, 4($s4)
	swc2	$12, 8($s4)
	sw	$t0, 12($s4)
	swc2	$13, 16($s4)
	sw	$t1, 20($s4)
	swc2	$14, 24($s4)
	sh	$t2, 28($s4)
	sw	$s4, 0($t7)
	sb	$zero, 3($t7)
	j	.LEGSDisplaySortHMD_2078
	addiu	$s4, $s4, 32
.LEGSDisplaySortHMD_2124:
	lui	$t3, 0x1f80
	lw	$t3, 176($t3)
	lui	$s6, 0x400
	slt	$at, $s4, $t3
	beq	$at, $zero, .LEGSDisplaySortHMD_2078
	or	$t6, $t6, $s6
	sw	$t6, 0($s4)
	lui	$t3, 0x2200
	ori	$t3, $t3, 0xff48
	sw	$t3, 4($s4)
	swc2	$12, 8($s4)
	swc2	$13, 12($s4)
	swc2	$14, 16($s4)
	sw	$s4, 0($t7)
	sb	$zero, 3($t7)
	j	.LEGSDisplaySortHMD_2078
	addiu	$s4, $s4, 20
	.end	EGSDisplaySortHMD
