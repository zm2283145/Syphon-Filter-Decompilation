# LOSSetupGTEBoth - retail SCUS_942.40 0x80077DB0, 496 bytes. Name from the prototype SIPHON.MAP.
# Follows LOSSetupGTE (0x80077BFC, src/asm/los_setup_gte.s) and runs the same body twice.
#
# Judged hand-written assembly: like LOSSetupGTE it saves s0-s7 and fp at 0..32($sp) of a 36-byte frame without
# saving ra or reserving an argument area, uses fp as a plain data pointer, keeps t8 as a mask register and t9 as a
# pass flag, drives the GTE with raw MVMVA cop2 words and hand-placed hazard nops, and adds the translation with
# trapping add instructions (0x80077F0C, 0x80077F10, 0x80077F14). Trapping add/addi/sub/neg occur in none of the
# calibrated C-matched SF1 MAIN functions (agents/_wip/integrator/asm/EVIDENCE.md); gcc 2.7.2 cannot emit cop2.
#
# void LOSSetupGTEBoth(MATRIX *m /*a0*/, MATRIX *out /*a1*/)
# Pass 0 multiplies the matrix at SfData_8012DB60 by m (rotation column by column through MVMVA, translation
# M * m->t + M.t) and stores the packed 8-word result at out; pass 1 repeats it with GsWSMATRIX (0x80130CD8)
# and loads the result into the GTE rotation and translation registers.

	.set	noreorder
	.set	noat
	.text
	.globl	LOSSetupGTEBoth
	.ent	LOSSetupGTEBoth
LOSSetupGTEBoth:	addiu	$sp, $sp, -36
	sw	$s0, 0($sp)
	sw	$s1, 4($sp)
	sw	$s2, 8($sp)
	sw	$s3, 12($sp)
	sw	$s4, 16($sp)
	sw	$s5, 20($sp)
	sw	$s6, 24($sp)
	sw	$s7, 28($sp)
	sw	$fp, 32($sp)
	addu	$t9, $zero, $zero		# pass 0
	lui	$fp, %hi(SfData_8012DB60)
	addiu	$fp, $fp, %lo(SfData_8012DB60)
.LLOSSetupGTEBoth_pass:
	lw	$t0, 0($fp)
	lw	$t1, 4($fp)
	lw	$t2, 8($fp)
	lw	$t3, 12($fp)
	lw	$t4, 16($fp)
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
	.word	0x4a49e012		# MVMVA rt * IR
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
	.word	0x4a486012		# MVMVA rt * V0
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
	.word	0x4a486012		# MVMVA rt * V0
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
	.word	0x4a486012		# MVMVA rt * V0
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
	lw	$t0, 20($fp)
	lw	$t1, 24($fp)
	lw	$t2, 28($fp)
	add	$s5, $s5, $t0
	add	$s6, $s6, $t1
	add	$s7, $s7, $t2
	bne	$t9, $zero, .LLOSSetupGTEBoth_load
	nop
	sw	$s0, 0($a1)
	sw	$s1, 4($a1)
	sw	$s2, 8($a1)
	sw	$s3, 12($a1)
	sw	$s4, 16($a1)
	sw	$s5, 20($a1)
	sw	$s6, 24($a1)
	sw	$s7, 28($a1)
	lui	$fp, %hi(GsWSMATRIX)
	addiu	$fp, $fp, %lo(GsWSMATRIX)
	j	.LLOSSetupGTEBoth_pass
	addiu	$t9, $zero, 1		# pass 1
.LLOSSetupGTEBoth_load:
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
	.end	LOSSetupGTEBoth
