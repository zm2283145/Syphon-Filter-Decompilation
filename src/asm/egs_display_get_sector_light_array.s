# EGSDisplayGetSectorLightArray - retail SCUS_942.40 0x800C6A94, 44 bytes (SIPHON.MAP name: EGSDisplayGetSectorLightArray)
#
# Judged hand-written assembly: compares through t0 loaded with li -1 before the branch, keeps unfilled branch delay slots and two separate jr returns; gcc would test a0 against -1 with addiu/bne on v-registers and share one return.
# Matched as an assembly source file (user decision 2026-12-03 10:44, second).
# Register copies are written as addu rd, rs, $zero: the original assembler encoded move that way.
# Integrator evidence review 2026-12-03 (calibrated over 620 C-matched SF1 MAIN functions; agents/_wip/integrator/asm/EVIDENCE.md):
# - moderate: t0 as the only temp, two separate jr ra returns, result moved from t0; v1 never written (0 of 620);
#   two C forms with gcc-2.7.2 psx and cdk give 40 bytes, one epilogue, v0 temp (1-2/11 words in common).

	.set	noreorder
	.set	noat
	.text
	.globl	EGSDisplayGetSectorLightArray
	.ent	EGSDisplayGetSectorLightArray
EGSDisplayGetSectorLightArray:
	# uint16_t *EGSDisplayGetSectorLightArray(SECTOR *sector /*a0*/)
	# Returns sector->lightArray (offset 128), or NULL when sector is -1 or the array is NULL.
	li	$t0, -1
	beq	$t0, $a0, .Lnone	# sector == -1 (no sector)
	nop
	lw	$t0, 128($a0)		# sector->lightArray
	nop
	bnez	$t0, .Lhave
	nop
.Lnone:
	jr	$ra
	addu	$v0, $zero, $zero
.Lhave:
	jr	$ra
	addu	$v0, $t0, $zero
	.end	EGSDisplayGetSectorLightArray
