# EGSDisplayKillAnimatedLight - retail SCUS_942.40 0x800C67CC, 712 bytes (SIPHON.MAP name EGSDisplayKillAnimatedLight by position (prototype 0x800C1888, directly before EGSDisplayGetSectorLightArray as here))
#
# Judged hand-written assembly: trapping add/sub forms (gcc 2.7.2 emits only addu/subu; 0 of the C-matched SF1 functions use
# them), t-registers only with v1 never written, explicit load-delay nops. SF1 evidence (agents/_wip/integrator/asm/evid_sf1.py):
# trap=24@0x800C6818,0x800C6834,0x800C6840,0x800C6888|at_arith=7@0x800C6814,0x800C68F0,0x800C6930,0x800C6934|bgez0=0|t-no-v1=True|addi_sp=0|gte=0|calls=0|frame=True|nonABI_inputs=['$18', '$21']|first=addiu $29,$29,-108
# Converted from the SF1 retail disassembly with a dis2s.py port (labels, ABI register names); commentary still to be added.
# Matched as an assembly source file (user decision 2026-12-03 10:44, second).
	.set	noreorder
	.set	noat
	.text
	.globl	EGSDisplayKillAnimatedLight
	.ent	EGSDisplayKillAnimatedLight
EGSDisplayKillAnimatedLight:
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
	beq	$t0, $zero, .LEGSDisplayKillAnimatedLight_6A60
	addiu	$t8, $zero, 16
.LEGSDisplayKillAnimatedLight_6808:
	beq	$t8, $zero, .LEGSDisplayKillAnimatedLight_6A60
	lhu	$t2, 0($t0)
	nop
	ori	$at, $zero, 0xffff
	sub	$t3, $t2, $at
	beq	$t3, $zero, .LEGSDisplayKillAnimatedLight_6A60
	addiu	$t0, $t0, 4
	andi	$t3, $t2, 0xfff
	beq	$t3, $a1, .LEGSDisplayKillAnimatedLight_6838
	nop
	j	.LEGSDisplayKillAnimatedLight_6808
	addi	$t8, $t8, -1
.LEGSDisplayKillAnimatedLight_6838:
	andi	$t3, $t2, 0x8000
	beq	$t3, $zero, .LEGSDisplayKillAnimatedLight_6808
	addi	$t8, $t8, -1
	addiu	$t1, $zero, 4095
	sh	$t1, -4($t0)
.LEGSDisplayKillAnimatedLight_684C:
	lw	$t1, 128($a0)
	lhu	$s1, -2($t0)
	nop
	addu	$s1, $s1, $t1
	lw	$t1, 8($s1)
	nop
	bne	$t1, $zero, .LEGSDisplayKillAnimatedLight_6890
	nop
	addiu	$t1, $s1, 16
	lui	$t3, 0xff00
	ori	$t3, $t3, 0xc001
.LEGSDisplayKillAnimatedLight_6878:
	lw	$t2, 0($t1)
	nop
	bne	$t2, $t3, .LEGSDisplayKillAnimatedLight_6878
	addiu	$t1, $t1, 4
	addi	$t1, $t1, -4
	sw	$t1, 8($s1)
.LEGSDisplayKillAnimatedLight_6890:
	lw	$t7, 12($s1)
	lw	$t2, 0($t1)
	nop
	andi	$t2, $t2, 0xff
	sw	$t2, 4($s1)
	addiu	$t1, $t1, 4
.LEGSDisplayKillAnimatedLight_68A8:
	lw	$t2, 0($t1)
	nop
	bltz	$t2, .LEGSDisplayKillAnimatedLight_6988
	srl	$t5, $t2, 0x18
	sll	$t5, $t5, 0x3
	add	$t5, $t5, $s2
	lhu	$t6, 6($t5)
	sll	$t3, $t2, 0x8
	sra	$t3, $t3, 0x18
	srl	$t4, $t6, 0x7
	andi	$t4, $t4, 0xf8
	bltz	$t7, .LEGSDisplayKillAnimatedLight_68E4
	nop
	j	.LEGSDisplayKillAnimatedLight_68E8
	add	$t3, $t3, $t4
.LEGSDisplayKillAnimatedLight_68E4:
	sub	$t3, $t4, $t3
.LEGSDisplayKillAnimatedLight_68E8:
	andi	$t9, $t3, 0x100
	bne	$t9, $zero, .LEGSDisplayKillAnimatedLight_6A20
	addi	$at, $t3, 4
	srl	$s4, $at, 0x3
	sll	$s4, $s4, 0xa
	sll	$t3, $t2, 0x10
	sra	$t3, $t3, 0x18
	srl	$t4, $t6, 0x2
	andi	$t4, $t4, 0xf8
	bltz	$t7, .LEGSDisplayKillAnimatedLight_691C
	nop
	j	.LEGSDisplayKillAnimatedLight_6920
	add	$t3, $t3, $t4
.LEGSDisplayKillAnimatedLight_691C:
	sub	$t3, $t4, $t3
.LEGSDisplayKillAnimatedLight_6920:
	andi	$t9, $t3, 0x100
	add	$s5, $s5, $t3
	bne	$t9, $zero, .LEGSDisplayKillAnimatedLight_6A20
	nop
	addi	$at, $t3, 4
	srl	$at, $at, 0x3
	sll	$at, $at, 0x5
	or	$s4, $s4, $at
	sll	$t3, $t2, 0x18
	sra	$t3, $t3, 0x18
	sll	$t4, $t6, 0x3
	andi	$t4, $t4, 0xf8
	bltz	$t7, .LEGSDisplayKillAnimatedLight_6960
	nop
	j	.LEGSDisplayKillAnimatedLight_6964
	add	$t3, $t3, $t4
.LEGSDisplayKillAnimatedLight_6960:
	sub	$t3, $t4, $t3
.LEGSDisplayKillAnimatedLight_6964:
	andi	$t9, $t3, 0x100
	bne	$t9, $zero, .LEGSDisplayKillAnimatedLight_6A20
	nop
	addi	$at, $t3, 4
	srl	$at, $at, 0x3
	or	$s4, $s4, $at
	sh	$s4, 6($t5)
	j	.LEGSDisplayKillAnimatedLight_68A8
	addiu	$t1, $t1, 4
.LEGSDisplayKillAnimatedLight_6988:
	andi	$t3, $t2, 0xff00
	beq	$t3, $zero, .LEGSDisplayKillAnimatedLight_6A2C
	andi	$t3, $t2, 0xa800
	beq	$t3, $zero, .LEGSDisplayKillAnimatedLight_6A28
	andi	$t3, $t2, 0x800
	lw	$t4, 4($s1)
	beq	$t3, $zero, .LEGSDisplayKillAnimatedLight_69C4
	addi	$t4, $t4, -1
	lw	$t7, 12($s1)
	nop
	bltz	$t7, .LEGSDisplayKillAnimatedLight_69C4
	nop
	neg	$t7, $t7
	sw	$t7, 12($s1)
	addiu	$t4, $t4, 1
.LEGSDisplayKillAnimatedLight_69C4:
	lw	$t7, 12($s1)
	nop
	bgtz	$t7, .LEGSDisplayKillAnimatedLight_6A10
	nop
	bltz	$t4, .LEGSDisplayKillAnimatedLight_6A18
	nop
	addi	$t1, $t1, -4
	ori	$t4, $t4, 0xc000
	lui	$t2, 0xff00
	or	$t4, $t4, $t2
	addiu	$t3, $zero, 8192
	nor	$t3, $t3, $zero
.LEGSDisplayKillAnimatedLight_69F4:
	lw	$t2, 0($t1)
	nop
	and	$t2, $t2, $t3
	sub	$t2, $t2, $t4
	bne	$t2, $zero, .LEGSDisplayKillAnimatedLight_69F4
	addi	$t1, $t1, -4
	addi	$t1, $t1, 4
.LEGSDisplayKillAnimatedLight_6A10:
	j	.LEGSDisplayKillAnimatedLight_684C
	sw	$t1, 8($s1)
.LEGSDisplayKillAnimatedLight_6A18:
	j	.LEGSDisplayKillAnimatedLight_6A60
	nop
.LEGSDisplayKillAnimatedLight_6A20:
	j	.LEGSDisplayKillAnimatedLight_68A8
	addiu	$t1, $t1, 4
.LEGSDisplayKillAnimatedLight_6A28:
	break	0x0, 0x00000080
.LEGSDisplayKillAnimatedLight_6A2C:
	andi	$t3, $t2, 0xff
	addi	$t4, $t3, -255
	beq	$t4, $zero, .LEGSDisplayKillAnimatedLight_6808
	sll	$t3, $t3, 0x2
	addiu	$t4, $a0, 4
	add	$t4, $t4, $t3
	lw	$t4, 0($t4)
	nop
	lw	$s2, 36($t4)
	nop
	add	$s2, $s2, $t4
	j	.LEGSDisplayKillAnimatedLight_68A8
	addiu	$t1, $t1, 4
.LEGSDisplayKillAnimatedLight_6A60:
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
	.end	EGSDisplayKillAnimatedLight
