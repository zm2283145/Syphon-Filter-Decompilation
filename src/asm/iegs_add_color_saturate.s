# iegsAddColorSaturate - retail SCUS_942.40 0x800D3CB4, 156 bytes (AUTHORED name (SF3 guess; prototype static, no SIPHON.MAP entry))
#
# Ported from the Syphon Filter 3 match (iegs_add_color_saturate.s); the routine assembles byte-identical to SF1 retail.
# Judged hand-written assembly: arguments and result in t4/t5 ($12/$13) and HI, uses $at freely, parks a value in
# the GTE data register MAC1 as scratch, no prologue; nothing a C compiler would produce.
# SF1 evidence (agents/_wip/integrator/asm/evid_sf1.py, calibrated over the C-matched SF1 functions): trap=1@0x800D3CD8|at_arith=3@0x800D3CBC,0x800D3CC0,0x800D3CDC|bgez0=0|t-no-v1=True|addi_sp=0|gte=2|calls=0|frame=False|nonABI_inputs=['$13', '$12']|first=lui $15,0x101
# Matched as an assembly source file (user decision 2026-12-03 10:44, second).
# Register copies are written as addu rd, rs, $zero: the original assembler encoded move that way.

	.set	noreorder
	.set	noat
	.text
	.globl	iegsAddColorSaturate
	.ent	iegsAddColorSaturate
iegsAddColorSaturate:
	# In:  t5 = 0xCCBBGGRR packed colour (CC = GPU code byte), t4 = colour to add, HI = per-channel mask
	#      (set by the caller, e.g. 0x00FEFEFE style so the 8-bit channels cannot carry into each other).
	# Out: t5 = CC | saturated (t5 + t4) per channel. Clobbers t7, at and MAC1.
	lui	$t7, 0x0101
	ori	$t7, $t7, 0x0100	# t7 = carry bits of the three channels (0x01010100)
	srl	$at, $t5, 24
	sll	$at, $at, 24		# at = code byte
	mtc2	$at, $25		# park it in MAC1
	nop
	mfhi	$at			# channel mask
	and	$t5, $t5, $at
	and	$t4, $t4, $at
	add	$t5, $t5, $t4		# add the channels
	and	$at, $t5, $t7		# carries out of the channels
	beq	$at, $zero, .Ldone
	nop
	andi	$t7, $at, 0x0100	# red overflowed?
	beq	$t7, $zero, .Lgreen
	ori	$t7, $t7, 0x00ff
	nor	$t7, $t7, $zero
	and	$t5, $t5, $t7
	ori	$t5, $t5, 0x00ff	# red = 0xff
.Lgreen:
	lui	$t7, 0x0001
	and	$t7, $t7, $at		# green overflowed?
	beq	$t7, $zero, .Lblue
	ori	$t7, $t7, 0xff00
	nor	$t7, $t7, $zero
	and	$t5, $t5, $t7
	ori	$t5, $t5, 0xff00	# green = 0xff
.Lblue:
	lui	$t7, 0x0100
	and	$t7, $t7, $at		# blue overflowed?
	beq	$t7, $zero, .Ldone
	lui	$at, 0x00ff
	or	$t7, $t7, $at
	nor	$t7, $t7, $zero
	and	$t5, $t5, $t7
	lui	$t7, 0x00ff
	or	$t5, $t5, $t7		# blue = 0xff
.Ldone:
	mfc2	$at, $25		# code byte back
	nop
	jr	$ra
	or	$t5, $t5, $at
	.end	iegsAddColorSaturate
