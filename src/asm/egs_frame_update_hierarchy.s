# EGSFrameUpdateHierarchy - retail SCUS_942.40 0x800C777C, 92 bytes (SIPHON.MAP name EGSFrameUpdateHierarchy)
#
# Ported from the Syphon Filter 3 match (egs_frame_update_hierarchy.s); the routine assembles byte-identical to SF1 retail.
# Judged hand-written assembly: same conventions as EGSFrameUpdateHierarchyDown (trapping addi frame, return code 43
# for a null frame, a j back into the loop with the copy in the delay slot); not gcc 2.7.2 output.
# int EGSFrameUpdateHierarchy(frame /*a0*/): walks up the +32 node / +32 parent links to the root and updates the
# whole hierarchy below it with EGSFrameUpdateHierarchyDown(root, 0).
# SF1 evidence (agents/_wip/integrator/asm/evid_sf1.py, calibrated over the C-matched SF1 functions): trap=2@0x800C777C,0x800C77CC|at_arith=0|bgez0=0|t-no-v1=False|addi_sp=2@0x800C777C,0x800C77CC|gte=0|calls=1|frame=False|nonABI_inputs=[]|first=addi $29,$29,-28
# Matched as an assembly source file (user decision 2026-12-03 10:44, second).
# Register copies are written as addu rd, rs, $zero: the original assembler encoded move that way.

# SYMS: EGSFrameUpdateHierarchyDown=0x80010F30
	.set	noreorder
	.set	noat
	.text
	.globl	EGSFrameUpdateHierarchy
	.ent	EGSFrameUpdateHierarchy
EGSFrameUpdateHierarchy:
	# --- walk up the parent links (+0x20) to the top-level child of the root, then update that subtree
	addi	$sp, $sp, -28
	sw	$ra, 24($sp)
	beq	$a0, $zero, .LEGSFrameUpdateHierarchy_10D8
	addu	$t0, $a0, $zero		# t0 = frame (NULL -> return 0)
.LEGSFrameUpdateHierarchy_1094:
	lw	$t1, 32($t0)		# t1 = frame->parent
	nop
	beq	$t1, $zero, .LEGSFrameUpdateHierarchy_10C8
	addiu	$v0, $zero, 43		# no parent: return 43 (value kept by the original; meaning unknown)
	lw	$t2, 32($t1)		# grandparent
	nop
	beq	$t2, $zero, .LEGSFrameUpdateHierarchy_10BC
	nop
	j	.LEGSFrameUpdateHierarchy_1094
	addu	$t0, $t2, $zero		# climb two levels per pass
.LEGSFrameUpdateHierarchy_10BC:
	# --- t0 has a parent but no grandparent (direct child of the root): EGSFrameUpdateHierarchyDown(t0, 0)
	addu	$a0, $t0, $zero
	jal	EGSFrameUpdateHierarchyDown
	addu	$a1, $zero, $zero
.LEGSFrameUpdateHierarchy_10C8:
	# --- epilogue (trapping addi frame, never gcc)
	lw	$ra, 24($sp)
	nop
	jr	$ra
	addi	$sp, $sp, 28
.LEGSFrameUpdateHierarchy_10D8:
	j	.LEGSFrameUpdateHierarchy_10C8
	addu	$v0, $zero, $zero
	.end	EGSFrameUpdateHierarchy
