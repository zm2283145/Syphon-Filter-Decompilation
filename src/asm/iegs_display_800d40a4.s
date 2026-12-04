# iegsDisplay_800D40A4 - retail SCUS_942.40 0x800D40A4..0x800D5624, 5504 bytes (AUTHORED name: prototype static of the
# hand-written GTE display module, no SIPHON.MAP entry; called once, jal at 0x800D36B4 from the routine at 0x800D3100).
#
# One hand-written routine with two interleaved blocks, matched as ONE group because control crosses between them:
#   0x800D40A4 (4188 B) entry, frame and main loop: jal'd from 0x800D36B4; branches into 0x800D5540/0x800D5570
#                (inside the 0x800D5100 block) and to 0x800D5610 (inside the 0x800D55E8 block).
#   0x800D5100 (1256 B) local subroutine reached with bal (bgezal $zero) from 0x800D50D4; returns by j into the main
#                loop (0x800D4D1C) and holds the routine's shared epilogue (lw ra .. jr ra at 0x800D55E0).
#   0x800D55E8 (60 B)   block after that jr ra: 0x800D5610 is reached from 0x800D4F50; the lead-in 0x800D55E8..0x800D560C
#                has no reference (dead code kept in the original), both of its paths fall into 0x800D5610.
# Judged hand-written assembly (gcc 2.7.2 never produces these): trapping add/addi/sub (94 + 41 + 2, none in the
# C-matched SF1 functions), $at used as a general temporary (19 + 7 + 2), a bal-style bgezal $zero local call, non-ABI
# register interfaces (the 0x800D5100 block reads s1 v0 t0 s2 t4 t1 t2 v1 s3 set by the caller), a frame that saves
# s1..s7 s0 ra fp from 24($sp) upward in non-gcc order, 91 raw GTE commands with hand-placed pipeline nops, and
# moves encoded as addu rd, rs, $zero.
# SF1 evidence (agents/_wip/integrator/asm/evid_sf1.py): 0x800D40A4 trap=94 at_arith=19 gte=91 calls=13 frame=True;
# 0x800D5100 trap=41 at_arith=7 gte=6 nonABI_inputs=17,2,8,18,12,9,10,3,19; 0x800D55E8 trap=2 at_arith=2 nonABI_inputs=3,19.
# Converted from the SF1 retail disassembly (labels, ABI register names, GTE command names, named call targets).
# Matched as an assembly source file (user decision 2026-12-03 10:44, second).
	.set	noreorder
	.set	noat
	.text
	.globl	iegsDisplay_800D40A4
	.ent	iegsDisplay_800D40A4
iegsDisplay_800D40A4:
	addiu	$sp, $sp, -108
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
	lui	$v1, 0x1f80
	sw	$a3, 80($sp)
	sb	$zero, 1012($v1)
	lui	$t0, 0x8011
	lw	$t0, 25896($t0)
	lui	$t1, 0x8011
	lw	$t1, 25760($t1)
	lh	$t2, 2($a0)
	sh	$t0, 1018($v1)
	addi	$t1, $t1, -40
	lui	$at, 0x1f80
	sw	$t1, 1008($at)
	sb	$t2, 1015($v1)
	cfc2	$t4, $26
	andi	$t1, $a1, 0xffff
	mult	$t4, $t1
	mflo	$t0
	addiu	$t1, $zero, 38
	nop
	div	$zero, $t0, $t1
	mflo	$t0
	lui	$at, 0x1
	slt	$at, $t0, $at
	bne	$at, $zero, .LiegsDisplay_800D40A4_4138
	nop
	ori	$t0, $zero, 0xffff
.LiegsDisplay_800D40A4_4138:
	lui	$t1, 0xffff
	and	$a1, $a1, $t1
	or	$a1, $a1, $t0
	addiu	$t1, $zero, 5
	mult	$t4, $t1
	lh	$t0, 20($a3)
	lw	$t2, 16($a3)
	lui	$t1, 0x8011
	lb	$t1, 27156($t1)
	nop
	sll	$t1, $t1, 0x7
	lw	$t2, 40($t2)
	sw	$t0, 924($v1)
	addu	$t3, $t0, $zero
	srl	$t2, $t2, 0x14
	andi	$t2, $t2, 0x1
	or	$t1, $t1, $t2
	sb	$t1, 1014($v1)
	sw	$zero, 940($v1)
	mflo	$t0
	srl	$t1, $t0, 0x1
	add	$t0, $t0, $t1
	sh	$t0, 1016($v1)
	beq	$t3, $zero, .LiegsDisplay_800D40A4_41A0
	addiu	$t1, $zero, 192
	andi	$t1, $a1, 0xffff
.LiegsDisplay_800D40A4_41A0:
	cfc2	$t3, $26
	nop
	addu	$t0, $t3, $zero
	mult	$t0, $t1
	mflo	$t0
	addiu	$t1, $zero, 38
	nop
	div	$zero, $t0, $t1
	mflo	$t2
	slti	$at, $t2, 1024
	bne	$at, $zero, .LiegsDisplay_800D40A4_41D4
	nop
	addiu	$t2, $zero, 1023
.LiegsDisplay_800D40A4_41D4:
	addiu	$t1, $zero, 120
	mult	$t3, $t1
	mflo	$t0
	addiu	$t1, $zero, 38
	nop
	div	$zero, $t0, $t1
	mflo	$t1
	sll	$t1, $t1, 0x10
	or	$t2, $t2, $t1
	sw	$t2, 928($v1)
	lui	$t0, 0x8011
	lw	$t0, 25680($t0)
	lui	$s3, 0x8013
	lw	$s3, -14176($s3)
	sw	$t0, 936($v1)
	srl	$t0, $a1, 0x10
	sw	$t0, 100($sp)
	andi	$a1, $a1, 0xffff
	mult	$t3, $a1
	mflo	$t0
	addiu	$t1, $zero, 38
	nop
	div	$zero, $t0, $t1
	mflo	$a1
	lui	$v0, 0x8013
	addiu	$v0, $v0, -1480
	sw	$v0, 92($sp)
	sw	$a0, 76($sp)
	sw	$a2, 96($sp)
	j	.LiegsDisplay_800D40A4_4258
	addiu	$t1, $a0, -4
.LiegsDisplay_800D40A4_4250:
	lw	$a0, 76($sp)
	lw	$t1, 104($sp)
.LiegsDisplay_800D40A4_4258:
	lw	$fp, 100($sp)
	addiu	$t1, $t1, 4
	lw	$t4, 4($t1)
	addiu	$at, $zero, -1
	beq	$t4, $at, .LiegsDisplay_800D40A4_5570
	nop
	sw	$t1, 104($sp)
	addu	$a0, $t4, $zero
	lw	$v0, 92($sp)
	lui	$v1, 0x1f80
	lh	$t5, 16($v0)
	lh	$t6, 20($v0)
	lh	$t8, 22($v0)
	lui	$s1, 0x8011
	lh	$s1, 25788($s1)
	lh	$t9, 16($a0)
	lh	$t7, 18($a0)
	nop
	sub	$t9, $t7, $t9
	sra	$t9, $t9, 0x1
	sub	$t7, $t7, $t9
	sll	$t7, $t7, 0x10
	lui	$t9, 0x8011
	lw	$t9, 25684($t9)
	nop
	srl	$t0, $t9, 0x2
	add	$t9, $t9, $t0
	srl	$t0, $t0, 0x1
	add	$t9, $t9, $t0
	lh	$s4, 8($a0)
	lh	$s5, 10($a0)
	lh	$s6, 12($a0)
	lh	$s7, 14($a0)
	andi	$t0, $s4, 0xffff
	or	$t0, $t0, $t7
	andi	$t1, $s5, 0xffff
	mtc2	$t0, $0
	mtc2	$t1, $1
	andi	$t1, $s7, 0xffff
	mtc2	$t0, $2
	mtc2	$t1, $3
	andi	$t0, $s6, 0xffff
	or	$t0, $t0, $t7
	mtc2	$t0, $4
	mtc2	$t1, $5
	nop
	nop
	.word	0x4a280030		# RTPT
	lui	$t0, 0x1f80
	lw	$t0, 924($t0)
	addu	$s0, $zero, $zero
	bne	$t0, $zero, .LiegsDisplay_800D40A4_4378
	sub	$t0, $s4, $t5
	addi	$t0, $t0, -304
	bgtz	$t0, .LiegsDisplay_800D40A4_4378
	sub	$t1, $s6, $t5
	addi	$t1, $t1, 304
	bltz	$t1, .LiegsDisplay_800D40A4_4378
	sub	$t0, $s5, $t6
	addi	$t0, $t0, -304
	bgtz	$t0, .LiegsDisplay_800D40A4_4378
	sub	$t1, $s7, $t6
	addi	$t1, $t1, 304
	bltz	$t1, .LiegsDisplay_800D40A4_4378
	lui	$v1, 0x1f80
	addiu	$s0, $zero, 1
	sw	$v0, 960($v1)
	lh	$t1, 18($v0)
	sh	$t5, 964($v1)
	sh	$t1, 966($v1)
	sh	$t6, 968($v1)
	sh	$t8, 970($v1)
.LiegsDisplay_800D40A4_4378:
	lw	$t0, 924($v1)
	lw	$t1, 1020($v1)
	andi	$t0, $t0, 0x1000
	bne	$t0, $zero, .LiegsDisplay_800D40A4_451C
	nop
	bne	$t0, $zero, .LiegsDisplay_800D40A4_43D4
	sra	$t2, $t1, 0x10
	sll	$t3, $t1, 0x10
	sra	$t3, $t3, 0x10
	sub	$t0, $s4, $t3
	addi	$t0, $t0, -304
	bgtz	$t0, .LiegsDisplay_800D40A4_43D4
	sub	$t1, $s6, $t3
	addi	$t1, $t1, 304
	bltz	$t1, .LiegsDisplay_800D40A4_43D4
	sub	$t0, $s5, $t2
	addi	$t0, $t0, -304
	bgtz	$t0, .LiegsDisplay_800D40A4_43D4
	sub	$t1, $s7, $t2
	addi	$t1, $t1, 304
	bltz	$t1, .LiegsDisplay_800D40A4_43D4
	addi	$t0, $s0, 1
	j	.LiegsDisplay_800D40A4_451C
.LiegsDisplay_800D40A4_43D4:
	lw	$t1, 936($v1)
	addiu	$at, $zero, 2048
	beq	$a1, $at, .LiegsDisplay_800D40A4_451C
	addi	$t1, $t1, -16383
	beq	$t1, $zero, .LiegsDisplay_800D40A4_451C
	nop
	bne	$s0, $zero, .LiegsDisplay_800D40A4_451C
	nop
	mfc2	$t1, $17
	nop
	blez	$t1, .LiegsDisplay_800D40A4_4434
	sub	$t1, $t1, $t9
	bgtz	$t1, .LiegsDisplay_800D40A4_4434
	nop
	mfc2	$t2, $12
	nop
	sll	$t2, $t2, 0x10
	sra	$t2, $t2, 0x10
	bgez	$t2, .LiegsDisplay_800D40A4_4428
	nop
	neg	$t2, $t2
.LiegsDisplay_800D40A4_4428:
	sub	$t2, $t2, $a1
	blez	$t2, .LiegsDisplay_800D40A4_451C
	nop
.LiegsDisplay_800D40A4_4434:
	mfc2	$t1, $18
	nop
	blez	$t1, .LiegsDisplay_800D40A4_4474
	sub	$t1, $t1, $t9
	bgtz	$t1, .LiegsDisplay_800D40A4_4474
	nop
	mfc2	$t2, $13
	nop
	sll	$t2, $t2, 0x10
	sra	$t2, $t2, 0x10
	bgez	$t2, .LiegsDisplay_800D40A4_4468
	nop
	neg	$t2, $t2
.LiegsDisplay_800D40A4_4468:
	sub	$t2, $t2, $a1
	blez	$t2, .LiegsDisplay_800D40A4_451C
	nop
.LiegsDisplay_800D40A4_4474:
	mfc2	$t1, $19
	nop
	blez	$t1, .LiegsDisplay_800D40A4_44B4
	sub	$t1, $t1, $t9
	bgtz	$t1, .LiegsDisplay_800D40A4_44B4
	nop
	mfc2	$t2, $14
	nop
	sll	$t2, $t2, 0x10
	sra	$t2, $t2, 0x10
	bgez	$t2, .LiegsDisplay_800D40A4_44A8
	nop
	neg	$t2, $t2
.LiegsDisplay_800D40A4_44A8:
	sub	$t2, $t2, $a1
	blez	$t2, .LiegsDisplay_800D40A4_451C
	nop
.LiegsDisplay_800D40A4_44B4:
	andi	$t0, $s6, 0xffff
	or	$t0, $t0, $t7
	andi	$t1, $s5, 0xffff
	mtc2	$t0, $0
	mtc2	$t1, $1
	nop
	nop
	.word	0x4a180001		# RTPS
	mfc2	$t1, $19
	nop
	blez	$t1, .LiegsDisplay_800D40A4_4250
	sub	$t1, $t1, $t9
	bgtz	$t1, .LiegsDisplay_800D40A4_4250
	nop
	mfc2	$t2, $14
	nop
	sll	$t2, $t2, 0x10
	sra	$t2, $t2, 0x10
	bgez	$t2, .LiegsDisplay_800D40A4_4508
	nop
	neg	$t2, $t2
.LiegsDisplay_800D40A4_4508:
	sub	$t2, $t2, $a1
	blez	$t2, .LiegsDisplay_800D40A4_451C
	nop
	j	.LiegsDisplay_800D40A4_4250
	nop
.LiegsDisplay_800D40A4_451C:
	lw	$t2, 924($v1)
	lui	$t3, 0x8011
	lh	$t3, 25678($t3)
	lw	$t0, 92($sp)
	bne	$t2, $zero, .LiegsDisplay_800D40A4_45B0
	lui	$v1, 0x1f80
	bne	$t3, $zero, .LiegsDisplay_800D40A4_45B0
.LiegsDisplay_800D40A4_4538:
	addiu	$t0, $t0, 44
	lw	$t1, 4($t0)
	lh	$t5, 16($t0)
	beq	$t1, $zero, .LiegsDisplay_800D40A4_45B0
	lh	$t6, 20($t0)
	sub	$t2, $s4, $t5
	addi	$t2, $t2, -304
	bgtz	$t2, .LiegsDisplay_800D40A4_4538
	sub	$t3, $s6, $t5
	addi	$t3, $t3, 304
	bltz	$t3, .LiegsDisplay_800D40A4_4538
	sub	$t2, $s5, $t6
	addi	$t2, $t2, -304
	bgtz	$t2, .LiegsDisplay_800D40A4_4538
	sub	$t3, $s7, $t6
	addi	$t3, $t3, 304
	bltz	$t3, .LiegsDisplay_800D40A4_4538
	lh	$t7, 18($t0)
	sll	$t2, $s0, 0x4
	add	$t2, $t2, $v1
	lh	$t1, 22($t0)
	sw	$t0, 960($t2)
	sh	$t5, 964($t2)
	sh	$t7, 966($t2)
	sh	$t6, 968($t2)
	sh	$t1, 970($t2)
	addi	$s0, $s0, 1
	addiu	$at, $zero, 3
	bne	$s0, $at, .LiegsDisplay_800D40A4_4538
	nop
.LiegsDisplay_800D40A4_45B0:
	lh	$t1, 6($a0)
	nop
	addiu	$t1, $t1, 2
	addiu	$t2, $zero, 3
	div	$zero, $t1, $t2
	lw	$s2, 36($a0)
	lui	$v1, 0x1f80
	add	$s2, $s2, $a0
	addu	$t0, $s2, $zero
	lh	$t1, 6($a0)
	addu	$t2, $v1, $zero
	addu	$t8, $zero, $zero
.LiegsDisplay_800D40A4_45E0:
	lhu	$t7, 6($t0)
	addi	$t1, $t1, -1
	srl	$t3, $t7, 0x7
	andi	$t3, $t3, 0xf8
	srl	$t4, $t7, 0x2
	andi	$t4, $t4, 0xf8
	sll	$t5, $t7, 0x3
	andi	$t5, $t5, 0xf8
	or	$t3, $t3, $t8
	sll	$t6, $t3, 0x10
	sll	$t4, $t4, 0x8
	or	$t6, $t6, $t4
	or	$t6, $t6, $t5
	bgez	$t7, .LiegsDisplay_800D40A4_4620
	lui	$t4, 0x8000
	or	$t6, $t6, $t4
.LiegsDisplay_800D40A4_4620:
	sw	$zero, 4($t2)
	sw	$t6, 8($t2)
	addiu	$t0, $t0, 8
	addiu	$t8, $t8, 256
	bne	$t1, $zero, .LiegsDisplay_800D40A4_45E0
	addiu	$t2, $t2, 12
	andi	$t0, $fp, 0x8000
	beq	$t0, $zero, .LiegsDisplay_800D40A4_47E4
	nop
	lui	$t3, 0xfe
	ori	$t3, $t3, 0xfefe
	mthi	$t3
	lui	$t6, 0x8011
	lw	$t6, 25700($t6)
	nop
	beq	$t6, $zero, .LiegsDisplay_800D40A4_47E4
	nop
	sw	$t6, 88($sp)
.LiegsDisplay_800D40A4_4668:
	lw	$t6, 0($t6)
	nop
	lw	$t0, 4($t6)
	addiu	$t5, $t6, 32
	lb	$t2, 1014($v1)
	andi	$t0, $t0, 0x1
	bne	$t0, $zero, .LiegsDisplay_800D40A4_4698
	andi	$t3, $t2, 0x1
	bne	$t3, $zero, .LiegsDisplay_800D40A4_4798
	nop
	j	.LiegsDisplay_800D40A4_46A0
	nop
.LiegsDisplay_800D40A4_4698:
	ori	$t2, $t2, 0x2
	sb	$t2, 1014($v1)
.LiegsDisplay_800D40A4_46A0:
	lb	$t0, 1015($v1)
	nop
	bgez	$t0, .LiegsDisplay_800D40A4_46C8
	nop
	lw	$t4, 80($sp)
	nop
	jal	EGSDisplaySetupGTENoLight
	lw	$t4, 12($t4)
	j	.LiegsDisplay_800D40A4_46D0
	nop
.LiegsDisplay_800D40A4_46C8:
	jal	iegsLoadGTEMatrix
	nop
.LiegsDisplay_800D40A4_46D0:
	addu	$t0, $s2, $zero
	mflo	$t1
	addu	$t2, $v1, $zero
	lw	$t3, 12($t6)
	lw	$v0, 16($t6)
	lw	$t4, 20($t6)
	lw	$t8, 24($t6)
	sll	$t4, $t4, 0x10
	or	$v0, $v0, $t4
	lw	$t6, 28($t6)
.LiegsDisplay_800D40A4_46F8:
	lwc2	$0, 0($t0)
	lwc2	$1, 4($t0)
	lwc2	$2, 8($t0)
	lwc2	$3, 12($t0)
	lwc2	$4, 16($t0)
	lwc2	$5, 20($t0)
	nop
	nop
	.word	0x4a280030		# RTPT
	addiu	$t0, $t0, 24
	addi	$t1, $t1, -1
	mfc2	$t9, $17
	mfc2	$t4, $12
	nop
	blez	$t9, .LiegsDisplay_800D40A4_4748
	nop
	lw	$t5, 8($t2)
	jal	iegsDisplay_800D3B8C
	nop
	sw	$t5, 8($t2)
.LiegsDisplay_800D40A4_4748:
	mfc2	$t9, $18
	mfc2	$t4, $13
	nop
	blez	$t9, .LiegsDisplay_800D40A4_476C
	nop
	lw	$t5, 20($t2)
	jal	iegsDisplay_800D3B8C
	nop
	sw	$t5, 20($t2)
.LiegsDisplay_800D40A4_476C:
	mfc2	$t9, $19
	mfc2	$t4, $14
	nop
	blez	$t9, .LiegsDisplay_800D40A4_4790
	nop
	lw	$t5, 32($t2)
	jal	iegsDisplay_800D3B8C
	nop
	sw	$t5, 32($t2)
.LiegsDisplay_800D40A4_4790:
	bne	$t1, $zero, .LiegsDisplay_800D40A4_46F8
	addiu	$t2, $t2, 36
.LiegsDisplay_800D40A4_4798:
	lw	$t6, 88($sp)
	nop
	lw	$t6, 8($t6)
	nop
	bne	$t6, $zero, .LiegsDisplay_800D40A4_4668
	sw	$t6, 88($sp)
	lb	$t0, 1015($v1)
	lui	$t5, 0x8014
	addiu	$t5, $t5, -14712
	bgez	$t0, .LiegsDisplay_800D40A4_47DC
	nop
	lw	$t4, 80($sp)
	nop
	jal	EGSDisplaySetupGTENoLight
	lw	$t4, 12($t4)
	j	.LiegsDisplay_800D40A4_47E4
	nop
.LiegsDisplay_800D40A4_47DC:
	jal	iegsLoadGTEMatrix
	nop
.LiegsDisplay_800D40A4_47E4:
	addu	$t0, $s2, $zero
	mflo	$t1
	addu	$t2, $v1, $zero
	lui	$t8, 0x8011
	lw	$t8, 25784($t8)
	lui	$t3, 0xfe
	ori	$t3, $t3, 0xfefe
	mthi	$t3
.LiegsDisplay_800D40A4_4804:
	lwc2	$0, 0($t0)
	lwc2	$1, 4($t0)
	lwc2	$2, 8($t0)
	lwc2	$3, 12($t0)
	lwc2	$4, 16($t0)
	lwc2	$5, 20($t0)
	mfc2	$s5, $0
	mfc2	$s6, $2
	mfc2	$s7, $4
	.word	0x4a280030		# RTPT
	beq	$s0, $zero, .LiegsDisplay_800D40A4_483C
	nop
	jal	iegsDisplay_800D3EF4
	nop
.LiegsDisplay_800D40A4_483C:
	addiu	$t0, $t0, 24
	addi	$t1, $t1, -1
	swc2	$12, 0($t2)
	swc2	$13, 12($t2)
	swc2	$14, 24($t2)
	bne	$s0, $zero, .LiegsDisplay_800D40A4_48E4
	nop
	lh	$a3, 928($v1)
	lh	$t3, 0($t2)
	mfc2	$t4, $17
	bgez	$t3, .LiegsDisplay_800D40A4_4870
	addu	$t3, $t3, $zero
	neg	$t3, $t3
.LiegsDisplay_800D40A4_4870:
	slt	$at, $a3, $t3
	beq	$at, $zero, .LiegsDisplay_800D40A4_4880
	lui	$t9, 0x1
	or	$t4, $t4, $t9
.LiegsDisplay_800D40A4_4880:
	sw	$t4, 4($t2)
	lh	$t3, 12($t2)
	mfc2	$t4, $18
	bgez	$t3, .LiegsDisplay_800D40A4_4898
	addu	$t3, $t3, $zero
	neg	$t3, $t3
.LiegsDisplay_800D40A4_4898:
	slt	$at, $a3, $t3
	beq	$at, $zero, .LiegsDisplay_800D40A4_48A8
	nop
	or	$t4, $t4, $t9
.LiegsDisplay_800D40A4_48A8:
	sw	$t4, 16($t2)
	lh	$t3, 24($t2)
	mfc2	$t4, $19
	bgez	$t3, .LiegsDisplay_800D40A4_48C0
	addu	$t3, $t3, $zero
	neg	$t3, $t3
.LiegsDisplay_800D40A4_48C0:
	slt	$at, $a3, $t3
	beq	$at, $zero, .LiegsDisplay_800D40A4_48D0
	nop
	or	$t4, $t4, $t9
.LiegsDisplay_800D40A4_48D0:
	sw	$t4, 28($t2)
	bne	$t1, $zero, .LiegsDisplay_800D40A4_4804
	addiu	$t2, $t2, 36
	j	.LiegsDisplay_800D40A4_4928
	nop
.LiegsDisplay_800D40A4_48E4:
	lw	$t4, 4($t2)
	mfc2	$t3, $17
	nop
	or	$t3, $t3, $t4
	sw	$t3, 4($t2)
	lw	$t4, 16($t2)
	mfc2	$t3, $18
	nop
	or	$t3, $t3, $t4
	sw	$t3, 16($t2)
	lw	$t4, 28($t2)
	mfc2	$t3, $19
	nop
	or	$t3, $t3, $t4
	sw	$t3, 28($t2)
	bne	$t1, $zero, .LiegsDisplay_800D40A4_4804
	addiu	$t2, $t2, 36
.LiegsDisplay_800D40A4_4928:
	lui	$t0, 0xfe
	ori	$t0, $t0, 0xfefe
	mthi	$t0
	beq	$fp, $zero, .LiegsDisplay_800D40A4_4A90
	andi	$t2, $fp, 0x2000
	bne	$t2, $zero, .LiegsDisplay_800D40A4_49A8
.LiegsDisplay_800D40A4_4940:
	andi	$t2, $fp, 0x1000
	bne	$t2, $zero, .LiegsDisplay_800D40A4_4A2C
.LiegsDisplay_800D40A4_4948:
	andi	$t2, $fp, 0x4000
	bne	$t2, $zero, .LiegsDisplay_800D40A4_495C
	nop
.LiegsDisplay_800D40A4_4954:
	j	.LiegsDisplay_800D40A4_4A90
	nop
.LiegsDisplay_800D40A4_495C:
	lh	$t0, 6($a0)
	addu	$t2, $v1, $zero
	lui	$t3, 0x800d
	lw	$t3, 14320($t3)
	addiu	$t6, $zero, 255
	addiu	$t9, $zero, 1
	lui	$v0, 0x10
	ori	$v0, $v0, 0x10
.LiegsDisplay_800D40A4_497C:
	addu	$t4, $zero, $zero
	addu	$t8, $zero, $zero
	jal	iegsDisplay_800D3B8C
	lw	$t5, 20($t2)
	nop
	sw	$t5, 20($t2)
	addi	$t0, $t0, -1
	bne	$t0, $zero, .LiegsDisplay_800D40A4_497C
	addiu	$t2, $t2, 12
	j	.LiegsDisplay_800D40A4_4954
	nop
.LiegsDisplay_800D40A4_49A8:
	addu	$t2, $v1, $zero
	lui	$t8, 0x8011
	lw	$t8, 27432($t8)
	mflo	$t1
	blez	$t8, .LiegsDisplay_800D40A4_49C4
	addiu	$t4, $zero, 2
	sb	$t4, 1012($v1)
.LiegsDisplay_800D40A4_49C4:
	lw	$t4, 8($t2)
	lw	$t5, 20($t2)
	lw	$t6, 32($t2)
	bgtz	$t8, .LiegsDisplay_800D40A4_49E8
	nop
	and	$t4, $t4, $t8
	and	$t5, $t5, $t8
	j	.LiegsDisplay_800D40A4_4A0C
	and	$t6, $t6, $t8
.LiegsDisplay_800D40A4_49E8:
	lui	$t3, 0xff00
	nor	$t9, $t3, $zero
	and	$t9, $t9, $t8
	and	$t4, $t4, $t3
	or	$t4, $t4, $t9
	and	$t5, $t5, $t3
	or	$t5, $t5, $t9
	and	$t6, $t6, $t3
	or	$t6, $t6, $t9
.LiegsDisplay_800D40A4_4A0C:
	sw	$t4, 8($t2)
	sw	$t5, 20($t2)
	sw	$t6, 32($t2)
	addiu	$t1, $t1, -1
	bne	$t1, $zero, .LiegsDisplay_800D40A4_49C4
	addiu	$t2, $t2, 36
	j	.LiegsDisplay_800D40A4_4940
	nop
.LiegsDisplay_800D40A4_4A2C:
	addu	$t2, $v1, $zero
	mflo	$t1
	lui	$t8, 0xff00
	lui	$t7, 0x18
	ori	$t7, $t7, 0x1818
.LiegsDisplay_800D40A4_4A40:
	lw	$t4, 8($t2)
	lw	$t5, 20($t2)
	lw	$t6, 32($t2)
	andi	$t3, $t4, 0xff
	addi	$t3, $t3, -24
	bltz	$t3, .LiegsDisplay_800D40A4_4A7C
	and	$t4, $t4, $t8
	and	$t5, $t5, $t8
	and	$t6, $t6, $t8
	add	$t4, $t4, $t7
	add	$t5, $t5, $t7
	add	$t6, $t6, $t7
	sw	$t4, 8($t2)
	sw	$t5, 20($t2)
	sw	$t6, 32($t2)
.LiegsDisplay_800D40A4_4A7C:
	addiu	$t1, $t1, -1
	bne	$t1, $zero, .LiegsDisplay_800D40A4_4A40
	addiu	$t2, $t2, 36
	j	.LiegsDisplay_800D40A4_4948
	nop
.LiegsDisplay_800D40A4_4A90:
	lw	$s4, 96($sp)
	lui	$fp, 0x1f80
	lw	$fp, 936($fp)
	lh	$s7, 4($a0)
	addiu	$s1, $a0, 44
	beq	$fp, $zero, .LiegsDisplay_800D40A4_4AC0
	addiu	$s5, $zero, 2047
	andi	$s5, $fp, 0xffff
	srl	$fp, $fp, 0x10
	slti	$at, $s5, 4096
	beq	$at, $zero, .LiegsDisplay_800D40A4_4B3C
	nop
.LiegsDisplay_800D40A4_4AC0:
	lh	$t1, 6($a0)
	addu	$t2, $v1, $zero
	addu	$t0, $zero, $zero
.LiegsDisplay_800D40A4_4ACC:
	lw	$t3, 4($t2)
	nop
	andi	$t3, $t3, 0xffff
	add	$t4, $t3, $t3
	add	$t3, $t3, $t4
	srl	$t3, $t3, 0x2
	sub	$t3, $t3, $s5
	beq	$t0, $zero, .LiegsDisplay_800D40A4_4AF4
	addi	$t0, $t2, -12
	swc2	$22, 8($t0)
.LiegsDisplay_800D40A4_4AF4:
	addu	$t0, $zero, $zero
	blez	$t3, .LiegsDisplay_800D40A4_4B20
	sllv	$t3, $t3, $fp
	slti	$at, $t3, 5377
	beq	$at, $zero, .LiegsDisplay_800D40A4_4B20
	nop
	lwc2	$6, 8($t2)
	mtc2	$t3, $8
	addiu	$t0, $zero, 1
	nop
	.word	0x4a780010		# DPCS
.LiegsDisplay_800D40A4_4B20:
	addiu	$t2, $t2, 12
	addi	$t1, $t1, -1
	bne	$t1, $zero, .LiegsDisplay_800D40A4_4ACC
	nop
	beq	$t0, $zero, .LiegsDisplay_800D40A4_4B3C
	addi	$t0, $t2, -12
	swc2	$22, 8($t0)
.LiegsDisplay_800D40A4_4B3C:
	lw	$t8, 0($s1)
	lw	$t1, 4($s1)
	lw	$t2, 8($s1)
	sw	$t8, 944($v1)
	sw	$t1, 948($v1)
	sw	$t2, 952($v1)
	srl	$t0, $t1, 0x16
	andi	$t0, $t0, 0x3fc
	srl	$t1, $t2, 0xe
	andi	$t1, $t1, 0x3fc
	sll	$t9, $t2, 0x2
	andi	$t9, $t9, 0x3fc
	srl	$t2, $t2, 0x16
	andi	$t2, $t2, 0x3fc
	addu	$t0, $t0, $v1
	addu	$t1, $t1, $v1
	addu	$t2, $t2, $v1
	addu	$t9, $t9, $v1
	lw	$t4, 4($t0)
	lw	$t5, 4($t1)
	lw	$t6, 4($t2)
	bgez	$t8, .LiegsDisplay_800D40A4_4B9C
	lui	$t7, 0x1
	lw	$t7, 4($t9)
.LiegsDisplay_800D40A4_4B9C:
	addu	$t4, $t4, $t5
	addu	$t4, $t4, $t6
	addu	$t3, $t4, $t7
	sll	$t3, $t3, 0xd
	bltz	$t3, .LiegsDisplay_800D40A4_4D18
	lw	$t3, 4($t0)
	lwc2	$12, 0($t0)
	lwc2	$13, 0($t1)
	lwc2	$14, 0($t2)
	and	$t3, $t3, $t5
	and	$t3, $t3, $t6
	.word	0x4b400006		# NCLIP
	sb	$zero, 1013($v1)
	andi	$t4, $t4, 0xffff
	lui	$t5, 0xfff0
	and	$t3, $t3, $t5
	lb	$t7, 1012($v1)
	mtc2	$zero, $26
	lw	$t5, 8($t0)
	lwc2	$21, 8($t1)
	lwc2	$22, 8($t2)
	sll	$t5, $t5, 0x8
	srl	$t5, $t5, 0x8
	lui	$at, 0x3400
	or	$t5, $t5, $at
	sll	$t7, $t7, 0x18
	or	$t5, $t5, $t7
	mtc2	$t5, $20
	beq	$t3, $zero, .LiegsDisplay_800D40A4_4C1C
	addiu	$t5, $zero, 1
	j	.LiegsDisplay_800D40A4_5090
	addu	$t5, $zero, $zero
.LiegsDisplay_800D40A4_4C1C:
	mthi	$t5
	beq	$t8, $zero, .LiegsDisplay_800D40A4_4D1C
	addi	$s7, $s7, -1
	srl	$s6, $t4, 0x2
	sub	$t4, $s6, $s5
	beq	$fp, $zero, .LiegsDisplay_800D40A4_4C44
	sllv	$t4, $t4, $fp
	slti	$at, $t4, 4097
	beq	$at, $zero, .LiegsDisplay_800D40A4_4D1C
	nop
.LiegsDisplay_800D40A4_4C44:
	mfc2	$t7, $24
	lui	$t6, 0xfeff
	bltz	$t7, .LiegsDisplay_800D40A4_5540
	ori	$t6, $t6, 0xffff
	addu	$t4, $t8, $zero
	beq	$s4, $zero, .LiegsDisplay_800D40A4_4D1C
	nop
	beq	$s6, $zero, .LiegsDisplay_800D40A4_4D1C
	nop
	bltz	$t4, .LiegsDisplay_800D40A4_4D30
	lui	$t4, 0xc00
	lbu	$t7, 1015($v1)
	nop
	addiu	$at, $zero, 240
	bne	$t7, $at, .LiegsDisplay_800D40A4_4C8C
	nop
	j	.LiegsDisplay_800D40A4_4C98
	addiu	$s6, $zero, 8184
.LiegsDisplay_800D40A4_4C8C:
	slti	$at, $s6, 8185
	bne	$at, $zero, .LiegsDisplay_800D40A4_4C98
	nop
.LiegsDisplay_800D40A4_4C98:
	beq	$s6, $zero, .LiegsDisplay_800D40A4_4D1C
	srl	$t5, $t8, 0x10
	andi	$t5, $t5, 0x7c0
	ori	$t5, $t5, 0x7830
	sll	$t5, $t5, 0x10
	andi	$t8, $t8, 0xffff
	or	$t8, $t8, $t5
	lui	$t9, 0x900
	andi	$t7, $s6, 0xfffc
	addu	$t0, $t7, $s4
	lw	$t7, 0($t0)
	nop
	or	$t7, $t7, $t9
	sw	$t7, 0($s3)
	lw	$t5, 948($v1)
	nop
	and	$t5, $t5, $t6
	lw	$t6, 952($v1)
	swc2	$20, 4($s3)
	swc2	$12, 8($s3)
	sw	$t8, 12($s3)
	swc2	$21, 16($s3)
	swc2	$13, 20($s3)
	sw	$t5, 24($s3)
	swc2	$22, 28($s3)
	swc2	$14, 32($s3)
	sw	$t6, 36($s3)
	sw	$s3, 0($t0)
	addiu	$s3, $s3, 40
	mthi	$s3
	j	.LiegsDisplay_800D40A4_4EF0
	sb	$zero, 3($t0)
.LiegsDisplay_800D40A4_4D18:
	addi	$s7, $s7, -1
.LiegsDisplay_800D40A4_4D1C:
	addiu	$s1, $s1, 16
	bgtz	$s7, .LiegsDisplay_800D40A4_4B3C
	nop
	j	.LiegsDisplay_800D40A4_4250
	nop
.LiegsDisplay_800D40A4_4D30:
	lw	$t7, 4($t9)
	srl	$t5, $t8, 0x10
	andi	$t5, $t5, 0x7fff
	beq	$t5, $zero, .LiegsDisplay_800D40A4_4D1C
	andi	$t5, $t5, 0x7c0
	ori	$t5, $t5, 0x7830
	sll	$t5, $t5, 0x10
	andi	$t8, $t8, 0xffff
	or	$t8, $t8, $t5
	andi	$t7, $t7, 0xffff
	srl	$t7, $t7, 0x2
	add	$s6, $s6, $t7
	add	$t7, $s6, $s6
	add	$s6, $s6, $t7
	lbu	$t7, 1015($v1)
	srl	$s6, $s6, 0x2
	addiu	$at, $zero, 240
	bne	$t7, $at, .LiegsDisplay_800D40A4_4D80
	nop
	addiu	$s6, $zero, 8188
.LiegsDisplay_800D40A4_4D80:
	slti	$at, $s6, 8185
	bne	$at, $zero, .LiegsDisplay_800D40A4_4D90
	nop
	addiu	$s6, $zero, 8184
.LiegsDisplay_800D40A4_4D90:
	beq	$s6, $zero, .LiegsDisplay_800D40A4_4D1C
	andi	$t7, $s6, 0xfffc
	addu	$t0, $t7, $s4
	lw	$t7, 0($t0)
	lw	$t5, 948($v1)
	or	$t7, $t7, $t4
	sw	$t7, 0($s3)
	and	$t5, $t5, $t6
	lw	$t6, 952($v1)
	mfc2	$t3, $20
	lui	$t7, 0x800
	or	$t3, $t3, $t7
	sw	$t3, 4($s3)
	swc2	$12, 8($s3)
	andi	$t7, $t6, 0x800
	beq	$t7, $zero, .LiegsDisplay_800D40A4_4DD8
	addiu	$t7, $zero, 31
	addiu	$t7, $zero, 15
.LiegsDisplay_800D40A4_4DD8:
	andi	$t3, $t6, 0x200
	bne	$t3, $zero, .LiegsDisplay_800D40A4_4E74
	sw	$t8, 12($s3)
	swc2	$21, 16($s3)
	swc2	$13, 20($s3)
	andi	$t8, $t8, 0xffff
	add	$t3, $t8, $t7
	srl	$t5, $t5, 0x10
	sll	$t5, $t5, 0x10
	or	$t5, $t5, $t3
	sw	$t5, 24($s3)
	swc2	$22, 28($s3)
	swc2	$14, 32($s3)
	andi	$t3, $t6, 0x100
	bne	$t3, $zero, .LiegsDisplay_800D40A4_4E44
	addi	$t3, $t8, 16128
	sw	$t3, 36($s3)
	lw	$t6, 8($t9)
	lw	$at, 0($t9)
	sw	$t6, 40($s3)
	sw	$at, 44($s3)
	add	$t3, $t3, $t7
	sw	$t3, 48($s3)
	sw	$s3, 0($t0)
	addiu	$s3, $s3, 52
	j	.LiegsDisplay_800D40A4_4EF8
	sb	$zero, 3($t0)
.LiegsDisplay_800D40A4_4E44:
	addi	$t3, $t8, 7936
	sw	$t3, 36($s3)
	lw	$t6, 8($t9)
	lw	$at, 0($t9)
	sw	$t6, 40($s3)
	sw	$at, 44($s3)
	add	$t3, $t3, $t7
.LiegsDisplay_800D40A4_4E60:
	sw	$t3, 48($s3)
	sw	$s3, 0($t0)
	addiu	$s3, $s3, 52
	j	.LiegsDisplay_800D40A4_4EF8
	sb	$zero, 3($t0)
.LiegsDisplay_800D40A4_4E74:
	add	$t3, $t8, $t7
	sw	$t3, 12($s3)
	swc2	$21, 16($s3)
	swc2	$13, 20($s3)
	andi	$t8, $t8, 0xffff
	srl	$t5, $t5, 0x10
	sll	$t5, $t5, 0x10
	or	$t5, $t5, $t8
	sw	$t5, 24($s3)
	swc2	$22, 28($s3)
	swc2	$14, 32($s3)
	andi	$t3, $t6, 0x100
	bne	$t3, $zero, .LiegsDisplay_800D40A4_4ECC
	addi	$t3, $t8, 16128
	add	$t3, $t3, $t7
	sw	$t3, 36($s3)
	lw	$t6, 8($t9)
	lw	$t3, 0($t9)
	sw	$t6, 40($s3)
	sw	$t3, 44($s3)
	j	.LiegsDisplay_800D40A4_4E60
	addi	$t3, $t8, 16128
.LiegsDisplay_800D40A4_4ECC:
	addi	$t3, $t8, 7936
	add	$t3, $t3, $t7
	sw	$t3, 36($s3)
	lw	$t6, 8($t9)
	lw	$t3, 0($t9)
	sw	$t6, 40($s3)
	sw	$t3, 44($s3)
	j	.LiegsDisplay_800D40A4_4E60
	addi	$t3, $t8, 7936
.LiegsDisplay_800D40A4_4EF0:
	j	.LiegsDisplay_800D40A4_4EFC
	addu	$t9, $zero, $zero
.LiegsDisplay_800D40A4_4EF8:
	mthi	$zero
.LiegsDisplay_800D40A4_4EFC:
	lh	$t6, 946($v1)
	lh	$t8, 1016($v1)
	lb	$t0, 1013($v1)
	nop
	beq	$t0, $zero, .LiegsDisplay_800D40A4_4F24
	sll	$t0, $t0, 0x8
	andi	$t7, $t6, 0x2000
	or	$t0, $t0, $t7
	j	.LiegsDisplay_800D40A4_4F28
	sll	$t8, $t8, 0x1
.LiegsDisplay_800D40A4_4F24:
	andi	$t0, $t6, 0x2000
.LiegsDisplay_800D40A4_4F28:
	mtc2	$t0, $6
	beq	$t0, $zero, .LiegsDisplay_800D40A4_4F38
	sll	$t8, $t8, 0x1
	sll	$t8, $t8, 0x1
.LiegsDisplay_800D40A4_4F38:
	beq	$t9, $zero, .LiegsDisplay_800D40A4_4F44
	lw	$t7, 1008($v1)
	lw	$t3, 0($t9)
.LiegsDisplay_800D40A4_4F44:
	beq	$s6, $zero, .LiegsDisplay_800D40A4_4D1C
	nop
	slt	$at, $t7, $s3
	bne	$at, $zero, .LiegsDisplay_800D40A4_5610
	nop
	slt	$at, $t8, $s6
	bne	$at, $zero, .LiegsDisplay_800D40A4_4D1C
	nop
	mfhi	$t7
	jal	iegsDisplay_800D5824
	nop
	beq	$v0, $zero, .LiegsDisplay_800D40A4_4F80
	nop
	j	.LiegsDisplay_800D40A4_4FA4
	addiu	$a3, $zero, 3
.LiegsDisplay_800D40A4_4F80:
	mfc2	$t6, $6
	nop
	beq	$t6, $zero, .LiegsDisplay_800D40A4_4D1C
	nop
	jal	iegsDisplay_800D5680
	nop
	beq	$v0, $zero, .LiegsDisplay_800D40A4_4D1C
	addiu	$a3, $zero, 2
	mfhi	$t7
.LiegsDisplay_800D40A4_4FA4:
	addu	$a0, $s3, $zero
	beq	$t7, $zero, .LiegsDisplay_800D40A4_4FB4
	addi	$a0, $a0, -52
	addi	$a0, $a0, 12
.LiegsDisplay_800D40A4_4FB4:
	addi	$t0, $s6, -80
	bgtz	$t0, .LiegsDisplay_800D40A4_4FE8
	lb	$t0, 1014($v1)
	bne	$t7, $zero, .LiegsDisplay_800D40A4_4FCC
	addu	$t3, $zero, $zero
	lw	$t3, 0($t9)
.LiegsDisplay_800D40A4_4FCC:
	bgez	$t0, .LiegsDisplay_800D40A4_4FE8
	nop
	jal	iegsCheckScreenSplit
	nop
	addiu	$at, $zero, 3
	beq	$t6, $at, .LiegsDisplay_800D40A4_4D1C
	nop
.LiegsDisplay_800D40A4_4FE8:
	lui	$t0, 0x8011
	lw	$t0, 26888($t0)
	lui	$t3, 0x8013
	addiu	$t3, $t3, -32680
	lui	$t5, 0x8011
	lb	$t5, 25949($t5)
	slti	$at, $t0, 95
	beq	$at, $zero, .LiegsDisplay_800D40A4_4D1C
	sll	$t2, $t0, 0x4
	beq	$t5, $zero, .LiegsDisplay_800D40A4_501C
	add	$t3, $t3, $t2
	slti	$at, $s6, 31
	bne	$at, $zero, .LiegsDisplay_800D40A4_4D1C
.LiegsDisplay_800D40A4_501C:
	sll	$t2, $t0, 0x2
	add	$t3, $t3, $t2
	add	$t4, $t5, $s6
	addu	$s6, $t5, $zero
	sll	$t2, $t4, 0x10
	mfc2	$t6, $6
	or	$a3, $a3, $t2
	or	$a3, $a3, $t6
	addiu	$t0, $t0, 1
	lui	$at, 0x8011
	sw	$t0, 26888($at)
	sw	$a0, 0($t3)
	sw	$a3, 4($t3)
	lb	$t0, 1013($v1)
	nop
	beq	$t0, $zero, .LiegsDisplay_800D40A4_5088
	sw	$zero, 8($t3)
	jal	iegsGetFaceUVs
	nop
	add	$t4, $t4, $s6
	sh	$t4, 8($t3)
	add	$t5, $t5, $s6
	sh	$t5, 10($t3)
	add	$t6, $t6, $s6
	sh	$t6, 12($t3)
	add	$t7, $t7, $s6
	sh	$t7, 14($t3)
.LiegsDisplay_800D40A4_5088:
	j	.LiegsDisplay_800D40A4_4D1C
	sw	$s4, 16($t3)
.LiegsDisplay_800D40A4_5090:
	lui	$at, 0x1f80
	sw	$t9, 932($at)
	mtc2	$t4, $25
	lui	$t4, 0x8011
	lw	$t4, 25792($t4)
.LiegsDisplay_800D40A4_50A4:
	mtc2	$t3, $30
	nop
	nop
	mfc2	$v0, $31
	lui	$t6, 0x8000
	srlv	$t6, $t6, $v0
	nor	$t6, $t6, $zero
	and	$t3, $t3, $t6
	mtc2	$t3, $27
	addi	$v0, $v0, -1
	sll	$v0, $v0, 0x4
	add	$v0, $v0, $v1
	bgezal	$zero, .LiegsDisplay_800D40A4_sub5100	# bal: hand-written local call
	lw	$v0, 960($v0)
	mfc2	$t3, $27
	nop
	beq	$t3, $zero, .LiegsDisplay_800D40A4_50F4
	nop
	j	.LiegsDisplay_800D40A4_50A4
	nop
.LiegsDisplay_800D40A4_50F4:
	mfc2	$t4, $25
	j	.LiegsDisplay_800D40A4_4C1C
	nop
# Local subroutine entered with bal (bgezal $zero) from the loop above; inputs in non-ABI registers
# (s1, v0, t0, s2, t4, t1, t2, v1, s3); it leaves through j back into the routine body, not jr ra.
.LiegsDisplay_800D40A4_sub5100:
	lw	$t6, 12($s1)
	lw	$t5, 8($v0)
	beq	$t6, $zero, .LiegsDisplay_800D40A4_5560
	lui	$t3, 0xffff
	beq	$t5, $zero, .LiegsDisplay_800D40A4_5560
	lh	$t5, 16($v0)
	lh	$t6, 20($v0)
	lh	$t7, 18($v0)
	mtlo	$zero
	lb	$t3, 11($t0)
	nop
	sll	$t3, $t3, 0x3
	addu	$t3, $t3, $s2
	lh	$t8, 0($t3)
	lh	$t9, 4($t3)
	sub	$t8, $t8, $t5
	bgez	$t8, .LiegsDisplay_800D40A4_514C
	sub	$t9, $t9, $t6
	neg	$t8, $t8
.LiegsDisplay_800D40A4_514C:
	sub	$t8, $t8, $t4
	bgtz	$t8, .LiegsDisplay_800D40A4_518C
	lh	$t8, 2($t3)
	bgez	$t9, .LiegsDisplay_800D40A4_5164
	sub	$t8, $t8, $t7
	neg	$t9, $t9
.LiegsDisplay_800D40A4_5164:
	sub	$t9, $t9, $t4
	bgtz	$t9, .LiegsDisplay_800D40A4_518C
	nop
	bgez	$t8, .LiegsDisplay_800D40A4_517C
	nop
	neg	$t8, $t8
.LiegsDisplay_800D40A4_517C:
	sub	$t8, $t8, $t4
	blez	$t8, .LiegsDisplay_800D40A4_5308
	addiu	$t9, $zero, 1
	mtlo	$t9
.LiegsDisplay_800D40A4_518C:
	nop
	lb	$t3, 11($t1)
	nop
	sll	$t3, $t3, 0x3
	addu	$t3, $t3, $s2
	lh	$t8, 0($t3)
	lh	$t9, 4($t3)
	sub	$t8, $t8, $t5
	bgez	$t8, .LiegsDisplay_800D40A4_51B8
	sub	$t9, $t9, $t6
	neg	$t8, $t8
.LiegsDisplay_800D40A4_51B8:
	sub	$t8, $t8, $t4
	bgtz	$t8, .LiegsDisplay_800D40A4_51F8
	lh	$t8, 2($t3)
	bgez	$t9, .LiegsDisplay_800D40A4_51D0
	sub	$t8, $t8, $t7
	neg	$t9, $t9
.LiegsDisplay_800D40A4_51D0:
	sub	$t9, $t9, $t4
	bgtz	$t9, .LiegsDisplay_800D40A4_51F8
	nop
	bgez	$t8, .LiegsDisplay_800D40A4_51E8
	nop
	neg	$t8, $t8
.LiegsDisplay_800D40A4_51E8:
	sub	$t8, $t8, $t4
	blez	$t8, .LiegsDisplay_800D40A4_5308
	addiu	$t9, $zero, 1
	mtlo	$t9
.LiegsDisplay_800D40A4_51F8:
	nop
	lb	$t3, 11($t2)
	nop
	sll	$t3, $t3, 0x3
	addu	$t3, $t3, $s2
	lh	$t8, 0($t3)
	lh	$t9, 4($t3)
	sub	$t8, $t8, $t5
	bgez	$t8, .LiegsDisplay_800D40A4_5224
	sub	$t9, $t9, $t6
	neg	$t8, $t8
.LiegsDisplay_800D40A4_5224:
	sub	$t8, $t8, $t4
	bgtz	$t8, .LiegsDisplay_800D40A4_5264
	lh	$t8, 2($t3)
	bgez	$t9, .LiegsDisplay_800D40A4_523C
	sub	$t8, $t8, $t7
	neg	$t9, $t9
.LiegsDisplay_800D40A4_523C:
	sub	$t9, $t9, $t4
	bgtz	$t9, .LiegsDisplay_800D40A4_5264
	nop
	bgez	$t8, .LiegsDisplay_800D40A4_5254
	nop
	neg	$t8, $t8
.LiegsDisplay_800D40A4_5254:
	sub	$t8, $t8, $t4
	blez	$t8, .LiegsDisplay_800D40A4_5308
	addiu	$t9, $zero, 1
	mtlo	$t9
.LiegsDisplay_800D40A4_5264:
	nop
	lw	$t3, 944($v1)
	nop
	bgtz	$t3, .LiegsDisplay_800D40A4_52F4
	lw	$t3, 952($v1)
	nop
	andi	$t3, $t3, 0xff
	sll	$t3, $t3, 0x2
	addu	$t3, $t3, $v1
	lb	$t3, 11($t3)
	nop
	sll	$t3, $t3, 0x3
	addu	$t3, $t3, $s2
	lh	$t8, 0($t3)
	lh	$t9, 4($t3)
	sub	$t8, $t8, $t5
	bgez	$t8, .LiegsDisplay_800D40A4_52B0
	sub	$t9, $t9, $t6
	neg	$t8, $t8
.LiegsDisplay_800D40A4_52B0:
	sub	$t8, $t8, $t4
	bgtz	$t8, .LiegsDisplay_800D40A4_52F0
	lh	$t8, 2($t3)
	bgez	$t9, .LiegsDisplay_800D40A4_52C8
	sub	$t8, $t8, $t7
	neg	$t9, $t9
.LiegsDisplay_800D40A4_52C8:
	sub	$t9, $t9, $t4
	bgtz	$t9, .LiegsDisplay_800D40A4_52F0
	nop
	bgez	$t8, .LiegsDisplay_800D40A4_52E0
	nop
	neg	$t8, $t8
.LiegsDisplay_800D40A4_52E0:
	sub	$t8, $t8, $t4
	blez	$t8, .LiegsDisplay_800D40A4_5308
	addiu	$t9, $zero, 1
	mtlo	$t9
.LiegsDisplay_800D40A4_52F0:
	nop
.LiegsDisplay_800D40A4_52F4:
	mflo	$t3
	beq	$t3, $zero, .LiegsDisplay_800D40A4_5560
	lui	$t3, 0xffff
	j	.LiegsDisplay_800D40A4_530C
	nop
.LiegsDisplay_800D40A4_5308:
	mtlo	$zero
.LiegsDisplay_800D40A4_530C:
	lh	$t3, 4($t0)
	lh	$t6, 4($t1)
	lh	$t7, 4($t2)
	addu	$t5, $t3, $zero
	slt	$at, $t6, $t3
	bne	$at, $zero, .LiegsDisplay_800D40A4_532C
	nop
	addu	$t3, $t6, $zero
.LiegsDisplay_800D40A4_532C:
	slt	$at, $t5, $t6
	bne	$at, $zero, .LiegsDisplay_800D40A4_533C
	nop
	addu	$t5, $t6, $zero
.LiegsDisplay_800D40A4_533C:
	slt	$at, $t7, $t3
	bne	$at, $zero, .LiegsDisplay_800D40A4_534C
	nop
	addu	$t3, $t7, $zero
.LiegsDisplay_800D40A4_534C:
	slt	$at, $t5, $t7
	bne	$at, $zero, .LiegsDisplay_800D40A4_535C
	nop
	addu	$t5, $t7, $zero
.LiegsDisplay_800D40A4_535C:
	lh	$t6, 1018($v1)
	addi	$t3, $t3, 12
	slt	$at, $t3, $t6
	bne	$at, $zero, .LiegsDisplay_800D40A4_5380
	addi	$t5, $t5, -12
	slt	$at, $t6, $t5
	bne	$at, $zero, .LiegsDisplay_800D40A4_5380
	addiu	$t6, $zero, 1
	sb	$t6, 1013($v1)
.LiegsDisplay_800D40A4_5380:
	lb	$t3, 1014($v1)
	nop
	andi	$t3, $t3, 0x2
	beq	$t3, $zero, .LiegsDisplay_800D40A4_53A4
	nop
	slt	$at, $t6, $t5
	beq	$at, $zero, .LiegsDisplay_800D40A4_53A4
	addiu	$t6, $zero, 3
	sb	$t6, 1013($v1)
.LiegsDisplay_800D40A4_53A4:
	lui	$t6, 0x8011
	lw	$t6, 25780($t6)
	lui	$t3, 0x3400
	beq	$t6, $zero, .LiegsDisplay_800D40A4_53CC
	sll	$t6, $s1, 0xa
	srl	$t6, $t6, 0x8
	or	$t3, $t3, $t6
	mtc2	$t3, $20
	mtc2	$t3, $21
	mtc2	$t3, $22
.LiegsDisplay_800D40A4_53CC:
	lw	$t5, 8($v0)
	lui	$t7, 0x8011
	lw	$t7, 25808($t7)
	addiu	$t6, $t5, 40
	beq	$t7, $zero, .LiegsDisplay_800D40A4_5560
	lw	$t3, 0($t6)
	mtc2	$zero, $27
	lw	$t5, 4($t7)
	sw	$t7, 0($t6)
	lui	$at, 0x8011
	sw	$t5, 25808($at)
	sw	$t3, 4($t7)
	lw	$t6, 944($v1)
	nop
	bltz	$t6, .LiegsDisplay_800D40A4_54C8
	addiu	$t6, $zero, 4
	addiu	$t6, $zero, 3
	sw	$t6, 8($t7)
	lb	$t3, 11($t0)
	nop
	sll	$t3, $t3, 0x3
	lb	$t5, 11($t1)
	nop
	sll	$t5, $t5, 0x3
	addu	$t6, $s2, $t3
	sw	$t6, 28($t7)
	lb	$t3, 11($t2)
	nop
	sll	$t3, $t3, 0x3
	addu	$t6, $s2, $t5
	sw	$t6, 32($t7)
	addu	$t6, $s2, $t3
	sw	$t6, 36($t7)
	addi	$t6, $s1, 15
	sw	$t6, 12($t7)
	addiu	$t5, $zero, 1
.LiegsDisplay_800D40A4_545C:
	addiu	$t6, $t7, 20
	sw	$t6, 16($t7)
	lw	$t6, 12($s1)
	nop
	sll	$t3, $t6, 0x18
	sra	$t3, $t3, 0x12
	sh	$t3, 20($t7)
	andi	$t3, $t6, 0xff00
	sll	$t3, $t3, 0x10
	sra	$t3, $t3, 0x12
	sh	$t3, 22($t7)
	sll	$t6, $t6, 0x8
	sra	$t6, $t6, 0x12
	andi	$t6, $t6, 0xffc0
	sh	$t6, 24($t7)
	mflo	$t6
	sh	$t6, 26($t7)
	lw	$t6, 8($v0)
	lw	$t3, 940($v1)
	lh	$t6, 20($t6)
	addu	$t3, $t3, $t5
	beq	$t6, $zero, .LiegsDisplay_800D40A4_54C0
	nop
	sw	$t3, 940($v1)
	mtc2	$t5, $26
.LiegsDisplay_800D40A4_54C0:
	j	.LiegsDisplay_800D40A4_5560
	addu	$t3, $zero, $zero
.LiegsDisplay_800D40A4_54C8:
	sw	$t6, 8($t7)
	lb	$t3, 11($t0)
	nop
	sll	$t3, $t3, 0x3
	lb	$t5, 11($t1)
	nop
	sll	$t5, $t5, 0x3
	addu	$t6, $s2, $t3
	sw	$t6, 28($t7)
	lb	$t3, 11($t2)
	nop
	sll	$t3, $t3, 0x3
	addu	$t6, $s2, $t5
	sw	$t6, 32($t7)
	addu	$t6, $s2, $t3
	sw	$t6, 40($t7)
	lw	$t5, 952($v1)
	addu	$t6, $s2, $t3
	andi	$t5, $t5, 0xff
	sll	$t5, $t5, 0x2
	addu	$t5, $t5, $v1
	lb	$t5, 11($t5)
	nop
	sll	$t5, $t5, 0x3
	addu	$t6, $s2, $t5
	sw	$t6, 36($t7)
	addi	$t6, $s1, 4
	addiu	$t5, $zero, 2
	j	.LiegsDisplay_800D40A4_545C
	sw	$t6, 12($t7)
.LiegsDisplay_800D40A4_5540:
	mfc2	$t6, $26
	lw	$t3, 940($v1)
	beq	$t6, $zero, .LiegsDisplay_800D40A4_4D1C
	nop
	beq	$t3, $zero, .LiegsDisplay_800D40A4_4D1C
	addiu	$t3, $t3, -1
	j	.LiegsDisplay_800D40A4_4D1C
	sw	$t3, 940($v1)
.LiegsDisplay_800D40A4_5560:
	lui	$t9, 0x1f80
	lw	$t9, 932($t9)
	jr	$ra
	lw	$t8, 0($s1)
.LiegsDisplay_800D40A4_5570:
	addu	$v0, $zero, $zero
	lw	$t0, 76($sp)
	lui	$t1, 0x8011
	lw	$t1, 25744($t1)
	lh	$t2, 2($t0)
	beq	$t1, $zero, .LiegsDisplay_800D40A4_55AC
	add	$t1, $t1, $t2
	bltz	$t2, .LiegsDisplay_800D40A4_55AC
	nop
	lui	$t0, 0x1f80
	lw	$t0, 940($t0)
	nop
	bltz	$t0, .LiegsDisplay_800D40A4_55AC
	nop
	sb	$t0, 0($t1)
.LiegsDisplay_800D40A4_55AC:
	lui	$at, 0x8013
	sw	$s3, -14176($at)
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
	addiu	$sp, $sp, 108
	jr	$ra
	nop
# Lead-in block after the routine's final jr ra: nothing branches to 0x800D55E8 itself (dead lead-in kept by the
# original author); both of its paths reach 0x800D5610, which the body branches to from 0x800D4F50.
.LiegsDisplay_800D40A4_dead55E8:
	lw	$t4, 1008($v1)
	addiu	$t0, $zero, 4
	sllv	$t0, $t0, $a3
	sll	$at, $t0, 0x3
	sll	$t0, $t0, 0x5
	add	$t0, $t0, $at
	add	$t0, $t0, $s3
	slt	$at, $t4, $t0
	bne	$at, $zero, .LiegsDisplay_800D40A4_5610
	nop
.LiegsDisplay_800D40A4_5610:
	addiu	$t0, $zero, 1
	lui	$at, 0x8011
	sw	$t0, 25756($at)
	j	.LiegsDisplay_800D40A4_5570
	nop
	.end	iegsDisplay_800D40A4
