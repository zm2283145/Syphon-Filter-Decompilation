# EGSFaceListHead - retail SCUS_942.40 0x800CC6D0, 48 bytes (SIPHON.MAP name: EGSFaceListHead)
#
# Judged hand-written assembly: walks the list with a0 as the cursor and v0 as scratch, with explicit load-delay and branch-delay nops and the result moved from a0 in the jr delay slot; gcc 2.7.2 would fill the delay slots and keep the cursor in a v-register.
# Matched as an assembly source file (user decision 2026-12-03 10:44, second).
# Register copies are written as addu rd, rs, $zero: the original assembler encoded move that way.
# Integrator evidence review 2026-12-03 (calibrated over 620 C-matched SF1 MAIN functions; agents/_wip/integrator/asm/EVIDENCE.md):
# - REVIEW RESULT: NOT hand-written. Plain C (while (*list) list = *list; return list;) compiles to these exact 48 bytes
#   with gcc-2.7.2 cdk and psx; listed in agents/_claims/ASM-REJECTED-NEEDS-C.txt - to be replaced by the C source (main-b).

	.set	noreorder
	.set	noat
	.text
	.globl	EGSFaceListHead
	.ent	EGSFaceListHead
EGSFaceListHead:
	# FACELIST *EGSFaceListHead(FACELIST *list /*a0*/)
	# Follows the first-word link until it reaches a node whose link is NULL; returns that node.
	lw	$v0, 0($a0)		# list->next
	nop
	beqz	$v0, .Ldone		# already the head
	nop
.Lloop:
	lw	$a0, 0($a0)		# list = list->next
	nop
	lw	$v0, 0($a0)		# list->next
	nop
	bnez	$v0, .Lloop
	nop
.Ldone:
	jr	$ra
	addu	$v0, $a0, $zero
	.end	EGSFaceListHead
