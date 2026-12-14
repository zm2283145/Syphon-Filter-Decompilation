# unidentified_code_800C6E24 - retail SCUS_942.40 0x800C6E24, 36 bytes (unnamed in prototype MAP: a local routine of the EGS
# hand-written math/misc asm file, between EGSMathFIXDiv 0x800C6D90 and EGSMiscMemcpy 0x800C6E48; address-based name kept)
#
# Judged hand-written assembly (owner standing rule 2026-12-13: credit as asm only with the evidence recorded; verified by the
# SF1 publisher, round 10, from agents/_wip/claude-match-ovl/ASM-EVIDENCE.md section 1):
#  - retail words 00064880 01254021 8ca90000 24a50004 ac890000 1505fffc 24840004 03e00008 00001021;
#  - it fills the 36-byte gap between the credited hand-written EGSMathFIXDiv (src/asm/egs_math_fix_div.s) and EGSMiscMemcpy
#    (src/asm/egs_misc_memcpy.s); the 1998-11-11 prototype has the same nine instructions at 0x800C1EE8, between the same two
#    symbols, with no MAP symbol;
#  - temporaries are $8/$9 with $2/$3 free, $9 reused for n*4 and then the copied word, operand order addu $8,$9,$5: the natural C
#    (end = src + n; do *dst++ = *src++; while (end != src); return 0;) compiles with the pinned gcc 2.7.2 to the same shape on
#    $2/$3 (4 of 9 words equal);
#  - unreferenced: no jal/j to 0x800C6E24, no lui 0x800C/addiu 0x6E24 address build and no data word holding the address in
#    retail MAIN (dead code kept in the asm file).
# int unidentified_code_800C6E24(u_long *dst /*a0*/, u_long *src /*a1*/, int words /*a2*/): copies words (at least one), returns 0.
# Register copies are written as addu rd, rs, $zero: the original assembler encoded move that way (as EGSMiscMemcpy).

	.set	noreorder
	.set	noat
	.text
	.globl	unidentified_code_800C6E24
	.ent	unidentified_code_800C6E24
unidentified_code_800C6E24:
	sll	$t1, $a2, 2			# n * 4
	addu	$t0, $t1, $a1			# end = src + n * 4
.Lunidentified_code_800C6E24_copy:
	lw	$t1, 0($a1)
	addiu	$a1, $a1, 4
	sw	$t1, 0($a0)
	bne	$t0, $a1, .Lunidentified_code_800C6E24_copy
	addiu	$a0, $a0, 4			# delay slot: dst++
	jr	$ra
	addu	$v0, $zero, $zero		# return 0
	.end	unidentified_code_800C6E24