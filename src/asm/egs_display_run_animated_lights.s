# EGSDisplayRunAnimatedLights - retail SCUS_942.40 0x800C6510, 700 bytes (SIPHON.MAP name EGSDisplayRunAnimatedLights by position (prototype 0x800C15E0, second routine before EGSDisplayGetSectorLightArray as here))
#
# Judged hand-written assembly: trapping add/sub forms (gcc 2.7.2 emits only addu/subu; 0 of the C-matched SF1 functions use
# them), t-registers only with v1 never written, explicit load-delay nops. SF1 evidence (agents/_wip/integrator/asm/evid_sf1.py):
# trap=24@0x800C6560,0x800C6568,0x800C65B8,0x800C65EC|at_arith=8@0x800C6558,0x800C6564,0x800C6620,0x800C6660|bgez0=0|t-no-v1=True|addi_sp=0|gte=0|calls=0|frame=True|nonABI_inputs=['$18', '$21']|first=addiu $29,$29,-108
# Converted from the SF1 retail disassembly with a dis2s.py port (labels, ABI register names); commentary still to be added.
# Matched as an assembly source file (user decision 2026-12-03 10:44, second).
	.set	noreorder
	.set	noat
	.text
	.globl	EGSDisplayRunAnimatedLights
	.ent	EGSDisplayRunAnimatedLights
EGSDisplayRunAnimatedLights:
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
	lw	$t0, 128($a0)
	nop
	beq	$t0, $zero, .LEGSDisplayRunAnimatedLights_6798
	addiu	$t8, $zero, 16
.LEGSDisplayRunAnimatedLights_654C:
	beq	$t8, $zero, .LEGSDisplayRunAnimatedLights_6798
	lhu	$t2, 0($t0)
	addiu	$t0, $t0, 4
	addiu	$at, $zero, 4095
	beq	$t2, $at, .LEGSDisplayRunAnimatedLights_654C
	addi	$t8, $t8, -1
	ori	$at, $zero, 0xffff
	sub	$t3, $t2, $at
	beq	$t3, $zero, .LEGSDisplayRunAnimatedLights_6798
	andi	$t3, $t2, 0x8000
	beq	$t3, $zero, .LEGSDisplayRunAnimatedLights_654C
	nop
	lw	$t1, 128($a0)
	lhu	$s1, -2($t0)
	nop
	addu	$s1, $s1, $t1
	lw	$t1, 8($s1)
	nop
	bne	$t1, $zero, .LEGSDisplayRunAnimatedLights_65C0
	nop
	addiu	$t1, $s1, 16
	lui	$t3, 0xff00
	ori	$t3, $t3, 0xc001
.LEGSDisplayRunAnimatedLights_65A8:
	lw	$t2, 0($t1)
	nop
	bne	$t2, $t3, .LEGSDisplayRunAnimatedLights_65A8
	addiu	$t1, $t1, 4
	addi	$t1, $t1, -4
	sw	$t1, 8($s1)
.LEGSDisplayRunAnimatedLights_65C0:
	lw	$t7, 12($s1)
	lw	$t2, 0($t1)
	nop
	andi	$t2, $t2, 0xff
	sw	$t2, 4($s1)
	addiu	$t1, $t1, 4
.LEGSDisplayRunAnimatedLights_65D8:
	lw	$t2, 0($t1)
	nop
	bltz	$t2, .LEGSDisplayRunAnimatedLights_66B8
	srl	$t5, $t2, 0x18
	sll	$t5, $t5, 0x3
	add	$t5, $t5, $s2
	lhu	$t6, 6($t5)
	sll	$t3, $t2, 0x8
	sra	$t3, $t3, 0x18
	srl	$t4, $t6, 0x7
	andi	$t4, $t4, 0xf8
	bltz	$t7, .LEGSDisplayRunAnimatedLights_6614
	nop
	j	.LEGSDisplayRunAnimatedLights_6618
	add	$t3, $t3, $t4
.LEGSDisplayRunAnimatedLights_6614:
	sub	$t3, $t4, $t3
.LEGSDisplayRunAnimatedLights_6618:
	andi	$t9, $t3, 0x100
	bne	$t9, $zero, .LEGSDisplayRunAnimatedLights_6758
	addi	$at, $t3, 4
	srl	$s4, $at, 0x3
	sll	$s4, $s4, 0xa
	sll	$t3, $t2, 0x10
	sra	$t3, $t3, 0x18
	srl	$t4, $t6, 0x2
	andi	$t4, $t4, 0xf8
	bltz	$t7, .LEGSDisplayRunAnimatedLights_664C
	nop
	j	.LEGSDisplayRunAnimatedLights_6650
	add	$t3, $t3, $t4
.LEGSDisplayRunAnimatedLights_664C:
	sub	$t3, $t4, $t3
.LEGSDisplayRunAnimatedLights_6650:
	andi	$t9, $t3, 0x100
	add	$s5, $s5, $t3
	bne	$t9, $zero, .LEGSDisplayRunAnimatedLights_6758
	nop
	addi	$at, $t3, 4
	srl	$at, $at, 0x3
	sll	$at, $at, 0x5
	or	$s4, $s4, $at
	sll	$t3, $t2, 0x18
	sra	$t3, $t3, 0x18
	sll	$t4, $t6, 0x3
	andi	$t4, $t4, 0xf8
	bltz	$t7, .LEGSDisplayRunAnimatedLights_6690
	nop
	j	.LEGSDisplayRunAnimatedLights_6694
	add	$t3, $t3, $t4
.LEGSDisplayRunAnimatedLights_6690:
	sub	$t3, $t4, $t3
.LEGSDisplayRunAnimatedLights_6694:
	andi	$t9, $t3, 0x100
	bne	$t9, $zero, .LEGSDisplayRunAnimatedLights_6758
	nop
	addi	$at, $t3, 4
	srl	$at, $at, 0x3
	or	$s4, $s4, $at
	sh	$s4, 6($t5)
	j	.LEGSDisplayRunAnimatedLights_65D8
	addiu	$t1, $t1, 4
.LEGSDisplayRunAnimatedLights_66B8:
	andi	$t3, $t2, 0xff00
	beq	$t3, $zero, .LEGSDisplayRunAnimatedLights_6764
	andi	$t3, $t2, 0xa800
	beq	$t3, $zero, .LEGSDisplayRunAnimatedLights_6760
	andi	$t3, $t2, 0x800
	lw	$t4, 4($s1)
	beq	$t3, $zero, .LEGSDisplayRunAnimatedLights_66F4
	addi	$t4, $t4, -1
	lw	$t7, 12($s1)
	nop
	bltz	$t7, .LEGSDisplayRunAnimatedLights_66F4
	nop
	neg	$t7, $t7
	sw	$t7, 12($s1)
	addiu	$t4, $t4, 1
.LEGSDisplayRunAnimatedLights_66F4:
	lw	$t7, 12($s1)
	nop
	bgtz	$t7, .LEGSDisplayRunAnimatedLights_6740
	nop
	beq	$t4, $zero, .LEGSDisplayRunAnimatedLights_6748
	nop
	addi	$t1, $t1, -4
	ori	$t4, $t4, 0xc000
.LEGSDisplayRunAnimatedLights_6714:
	lui	$t2, 0xff00
	or	$t4, $t4, $t2
	addiu	$t3, $zero, 8192
	nor	$t3, $t3, $zero
.LEGSDisplayRunAnimatedLights_6724:
	lw	$t2, 0($t1)
	nop
	and	$t2, $t2, $t3
	sub	$t2, $t2, $t4
	bne	$t2, $zero, .LEGSDisplayRunAnimatedLights_6724
	addi	$t1, $t1, -4
	addi	$t1, $t1, 4
.LEGSDisplayRunAnimatedLights_6740:
	j	.LEGSDisplayRunAnimatedLights_654C
	sw	$t1, 8($s1)
.LEGSDisplayRunAnimatedLights_6748:
	ori	$t4, $zero, 0xc001
	sw	$t4, 12($s1)
	j	.LEGSDisplayRunAnimatedLights_6714
	addi	$t1, $t1, -4
.LEGSDisplayRunAnimatedLights_6758:
	j	.LEGSDisplayRunAnimatedLights_65D8
	addiu	$t1, $t1, 4
.LEGSDisplayRunAnimatedLights_6760:
	break	0x0, 0x00000080
.LEGSDisplayRunAnimatedLights_6764:
	andi	$t3, $t2, 0xff
	addi	$t4, $t3, -255
	beq	$t4, $zero, .LEGSDisplayRunAnimatedLights_654C
	sll	$t3, $t3, 0x2
	addiu	$t4, $a0, 4
	add	$t4, $t4, $t3
	lw	$t4, 0($t4)
	nop
	lw	$s2, 36($t4)
	nop
	add	$s2, $s2, $t4
	j	.LEGSDisplayRunAnimatedLights_65D8
	addiu	$t1, $t1, 4
.LEGSDisplayRunAnimatedLights_6798:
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
	.end	EGSDisplayRunAnimatedLights
