# EGSRotMatYXZ - SF1 retail SCUS_942.40 0x800D1608, 656 bytes (SIPHON.MAP EGSRotMatYXZ, prototype 0x800CB8D8).
# Port of the SF2/SF3 assembly source (SF2 src/asm/egs_rot_mat_yxz.s): same instructions except the table address
# (SF1 0x801103F8 = lui 0x8011 / 1016, the packed rcossin_tbl).
#
# Judged hand-written assembly: t7 is the first temporary (lh t7,0(a0)), t0-t9 throughout and v1 never written, the
# return value is set by addu v0,a1,zero at entry, sine/cosine pairs are fetched through $at from the packed
# rcossin_tbl (sin in the low and cos in the high halfword); called only from the display animation code at
# 0x800D1180 and 0x800D14B4. Same shape as the PsyQ libgte RotMatrixYXZ routine.
# MATRIX *EGSRotMatYXZ(SVECTOR *angles /*a0*/, MATRIX *m /*a1*/): builds the Y*X*Z rotation matrix for the three
# 12-bit angles (negative angles use -sin) and returns m.
# Matched as an assembly source file (user decision 2026-12-03 10:44, second).
	.set	noreorder
	.set	noat
	.text
	.globl	EGSRotMatYXZ
	.ent	EGSRotMatYXZ
EGSRotMatYXZ:
	lh	$t7, 0($a0)
	addu	$v0, $a1, $zero
	bgez	$t7, .LEGSRotMatYXZ_164C
	andi	$t9, $t7, 0xfff
	negu	$t7, $t7
	bgez	$t7, .LEGSRotMatYXZ_1624
	andi	$t7, $t7, 0xfff
.LEGSRotMatYXZ_1624:
	sll	$t8, $t7, 0x2
	lui	$at, 0x8011
	addu	$at, $at, $t8
	lw	$t9, 1016($at)
	nop
	sll	$t6, $t9, 0x10
	sra	$t6, $t6, 0x10
	negu	$t3, $t6
	j	.LEGSRotMatYXZ_1670
	sra	$t0, $t9, 0x10
.LEGSRotMatYXZ_164C:
	sll	$t8, $t9, 0x2
	lui	$at, 0x8011
	addu	$at, $at, $t8
	lw	$t9, 1016($at)
	nop
	sll	$t8, $t9, 0x10
	sra	$t3, $t8, 0x10
	negu	$t6, $t3
	sra	$t0, $t9, 0x10
.LEGSRotMatYXZ_1670:
	lh	$t7, 2($a0)
	nop
	bgez	$t7, .LEGSRotMatYXZ_16B4
	andi	$t9, $t7, 0xfff
	negu	$t7, $t7
	bgez	$t7, .LEGSRotMatYXZ_168C
	andi	$t7, $t7, 0xfff
.LEGSRotMatYXZ_168C:
	sll	$t8, $t7, 0x2
	lui	$at, 0x8011
	addu	$at, $at, $t8
	lw	$t9, 1016($at)
	nop
	sll	$t8, $t9, 0x10
	sra	$t8, $t8, 0x10
	negu	$t4, $t8
	j	.LEGSRotMatYXZ_16D4
	sra	$t1, $t9, 0x10
.LEGSRotMatYXZ_16B4:
	sll	$t8, $t9, 0x2
	lui	$at, 0x8011
	addu	$at, $at, $t8
	lw	$t9, 1016($at)
	nop
	sll	$t8, $t9, 0x10
	sra	$t4, $t8, 0x10
	sra	$t1, $t9, 0x10
.LEGSRotMatYXZ_16D4:
	multu	$t4, $t0
	lh	$t7, 4($a0)
	sh	$t6, 10($a1)
	mflo	$t8
	sra	$t6, $t8, 0xc
	nop
	multu	$t1, $t0
	sh	$t6, 4($a1)
	bgez	$t7, .LEGSRotMatYXZ_173C
	andi	$t9, $t7, 0xfff
	mflo	$t8
	sra	$t6, $t8, 0xc
	sh	$t6, 16($a1)
	negu	$t7, $t7
	bgez	$t7, .LEGSRotMatYXZ_1714
	andi	$t7, $t7, 0xfff
.LEGSRotMatYXZ_1714:
	sll	$t8, $t7, 0x2
	lui	$at, 0x8011
	addu	$at, $at, $t8
	lw	$t9, 1016($at)
	nop
	sll	$t8, $t9, 0x10
	sra	$t8, $t8, 0x10
	negu	$t5, $t8
	j	.LEGSRotMatYXZ_1768
	sra	$t2, $t9, 0x10
.LEGSRotMatYXZ_173C:
	mflo	$t7
	sra	$t6, $t7, 0xc
	sh	$t6, 16($a1)
	sll	$t8, $t9, 0x2
	lui	$at, 0x8011
	addu	$at, $at, $t8
	lw	$t9, 1016($at)
	nop
	sll	$t8, $t9, 0x10
	sra	$t5, $t8, 0x10
	sra	$t2, $t9, 0x10
.LEGSRotMatYXZ_1768:
	multu	$t5, $t0
	nop
	nop
	mflo	$t7
	sra	$t6, $t7, 0xc
	sh	$t6, 6($a1)
	multu	$t2, $t0
	nop
	nop
	mflo	$t7
	sra	$t6, $t7, 0xc
	nop
	multu	$t4, $t3
	sh	$t6, 8($a1)
	nop
	mflo	$t7
	sra	$t8, $t7, 0xc
	nop
	multu	$t8, $t5
	nop
	nop
	mflo	$t7
	sra	$t6, $t7, 0xc
	nop
	multu	$t1, $t2
	nop
	nop
	mflo	$t7
	sra	$t9, $t7, 0xc
	addu	$t7, $t9, $t6
	multu	$t1, $t5
	sh	$t7, 0($a1)
	nop
	mflo	$t6
	sra	$t9, $t6, 0xc
	negu	$t7, $t9
	multu	$t8, $t2
	nop
	nop
	mflo	$t6
	sra	$t9, $t6, 0xc
	addu	$t6, $t7, $t9
	multu	$t1, $t3
	sh	$t6, 2($a1)
	nop
	mflo	$t7
	sra	$t8, $t7, 0xc
	nop
	multu	$t8, $t2
	nop
	nop
	mflo	$t7
	sra	$t6, $t7, 0xc
	nop
	multu	$t4, $t5
	nop
	nop
	mflo	$t7
	sra	$t9, $t7, 0xc
	addu	$t7, $t9, $t6
	multu	$t4, $t2
	sh	$t7, 14($a1)
	nop
	mflo	$t6
	sra	$t9, $t6, 0xc
	negu	$t7, $t9
	multu	$t8, $t5
	nop
	nop
	mflo	$t6
	sra	$t9, $t6, 0xc
	addu	$t6, $t7, $t9
	sh	$t6, 12($a1)
	jr	$ra
	nop
	nop
	.end	EGSRotMatYXZ
