# EGSFrameUpdateHierarchyDown - retail SCUS_942.40 0x800C7628, 340 bytes (SIPHON.MAP name EGSFrameUpdateHierarchyDown)
#
# Ported from the Syphon Filter 3 match (egs_frame_update_hierarchy_down.s); the routine assembles byte-identical to SF1 retail.
# Judged hand-written assembly: trapping addi for the stack adjust, saves and restores its own argument registers
# a0-a2 (and s5, which it never uses) so callers can rely on a0-a2 surviving the recursive calls, copies registers
# with addiu rd, rs, 0 as well as addu, keeps unfilled delay slots and a far "return 43" stub after the epilogue;
# none of that is gcc 2.7.2 output.
# SF1 evidence (agents/_wip/integrator/asm/evid_sf1.py, calibrated over the C-matched SF1 functions): trap=2@0x800C7628,0x800C7770|at_arith=0|bgez0=0|t-no-v1=False|addi_sp=2@0x800C7628,0x800C7770|gte=0|calls=3|frame=False|nonABI_inputs=[]|first=addi $29,$29,-44
# Matched as an assembly source file (user decision 2026-12-03 10:44, second).
# Register copies are written as addu rd, rs, $zero: the original assembler encoded move that way.

	.set	noreorder
	.set	noat
	.text
	.globl	EGSFrameUpdateHierarchyDown
	.ent	EGSFrameUpdateHierarchyDown
EGSFrameUpdateHierarchyDown:
	addi	$sp, $sp, -44
	sw	$s0, 4($sp)
	sw	$s1, 8($sp)
	sw	$s2, 12($sp)
	sw	$s3, 16($sp)
	sw	$s4, 20($sp)
	sw	$s5, 24($sp)
	sw	$a0, 28($sp)
	sw	$a1, 32($sp)
	sw	$a2, 36($sp)
	sw	$ra, 40($sp)
	beq	$a0, $zero, .Lnull
	nop
	lw	$s4, 32($a0)		# s4 = node
	nop
	beq	$s4, $zero, .Lnull
	nop
	lw	$s2, 36($s4)		# s2 = first child
	lw	$s0, 40($s4)		# s0 = next sibling
	lw	$s3, 44($s4)		# s3 = node dirty flag
	beq	$s2, $zero, .Lno_child
	nop
	addu	$a2, $a0, $zero		# keep the frame (a2 survives the call)
	jal	EGSFrameUpdateHierarchyDown	# update the children first (dirty still in a1)
	addu	$a0, $s2, $zero
	addu	$a0, $a2, $zero
.Lno_child:
	or	$s3, $s3, $a1		# dirty |= inherited dirty
	beq	$s3, $zero, .Lclean
	lw	$s1, 32($s4)		# s1 = parent world matrix (delay slot)
	nop
	beq	$s1, $zero, .Lcopy
	nop
	addiu	$a1, $s4, 0		# local matrix
	addu	$a2, $a0, $zero		# out = frame world matrix
	jal	EGSCompMatrixLV
	addu	$a0, $s1, $zero		# parent world matrix
	beq	$s0, $zero, .Ldone
	nop
	j	.Lsibling
	addu	$a0, $a2, $zero
.Lclean:
	beq	$s0, $zero, .Lclean_last
	nop
	j	.Lsibling
	addu	$a2, $a0, $zero
.Lclean_last:
	bne	$s1, $zero, .Ldone
	nop
.Lcopy:
	addiu	$a2, $s4, 0		# root: world = local (32-byte copy)
	addu	$a3, $a0, $zero
	lw	$t0, 0($a2)
	lw	$t1, 4($a2)
	lw	$t2, 8($a2)
	lw	$t3, 12($a2)
	lw	$t4, 16($a2)
	lw	$t5, 20($a2)
	lw	$t6, 24($a2)
	lw	$t7, 28($a2)
	sw	$t0, 0($a3)
	sw	$t1, 4($a3)
	sw	$t2, 8($a3)
	sw	$t3, 12($a3)
	sw	$t4, 16($a3)
	sw	$t5, 20($a3)
	sw	$t6, 24($a3)
	sw	$t7, 28($a3)
.Lsibling:
	addu	$a2, $a0, $zero
	beq	$s0, $zero, .Ldone
	addu	$a0, $s0, $zero
	jal	EGSFrameUpdateHierarchyDown	# then the siblings, with this node's dirty flag
	addu	$a1, $s3, $zero
.Ldone:
	sw	$zero, 44($s4)		# node is clean now
	addu	$v0, $zero, $zero
.Lreturn:
	lw	$ra, 40($sp)
	lw	$a2, 36($sp)
	lw	$a1, 32($sp)
	lw	$a0, 28($sp)
	lw	$s5, 24($sp)
	lw	$s4, 20($sp)
	lw	$s3, 16($sp)
	lw	$s2, 12($sp)
	lw	$s1, 8($sp)
	lw	$s0, 4($sp)
	jr	$ra
	addi	$sp, $sp, 44
.Lnull:
	j	.Lreturn
	addiu	$v0, $zero, 43
	.end	EGSFrameUpdateHierarchyDown
