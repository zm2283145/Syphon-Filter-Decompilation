# EGSEmergencyBreak - retail SCUS_942.40 0x800C77DC, 24 bytes (SIPHON.MAP name EGSEmergencyBreak)
#
# Judged hand-written assembly: executes a break, then returns through $at after reloading $ra from the word gEmergencyRA
# (SIPHON.MAP name) kept in .text just before the routine (0x800C77D8) - a jump through $at and a write to $ra that gcc
# never produces.
# Matched as an assembly source file (user decision 2026-12-03 10:44, second).
# Register copies are written as addu rd, rs, $zero: the original assembler encoded move that way.

	.set	noreorder
	.set	noat
	.text
	.globl	EGSEmergencyBreak
	.ent	EGSEmergencyBreak
EGSEmergencyBreak:
	break	0
	addu	$at, $ra, $zero		# return address of the caller
	lui	$ra, 0x800c		# $ra = gEmergencyRA (0x800C77D8, the word before this routine)
	lw	$ra, 30680($ra)
	jr	$at
	nop
	.end	EGSEmergencyBreak
