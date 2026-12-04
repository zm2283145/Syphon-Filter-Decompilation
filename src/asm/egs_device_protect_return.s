# EGSDeviceProtectReturn - SF1 retail SCUS_942.40 0x800C78C8, 120 bytes. Port of the SF2/SF3 assembly source
# (SF2 src/asm/egs_device_protect_return.s, SF2 SYPHON.MAP name; not in the SF1 prototype SIPHON.MAP).
# Same instructions as SF2/SF3 except the SF1 global addresses (lui 0x8011 with 26024/26028/26032 and bytes 26042/26043).
#
# Judged hand-written assembly: the longjmp half of EGSDeviceProtectedCall (egs_device_protected_call.s): reloads sp
# from the global saved by the protected call (lui sp / lw sp - no prologue), restores s0-s7, fp and a0-a3 from that
# frame, clears the saved context through $at and returns to the protected call's caller.
# void EGSDeviceProtectReturn(void): abandons the protected call.
# Matched as an assembly source file (user decision 2026-12-03 10:44, second).
	.set	noreorder
	.set	noat
	.text
	.globl	EGSDeviceProtectReturn
	.ent	EGSDeviceProtectReturn
EGSDeviceProtectReturn:
	lui	$sp, 0x8011
	lw	$sp, 26028($sp)
	nop
	lw	$s0, 24($sp)
	lw	$s1, 28($sp)
	lw	$s2, 32($sp)
	lw	$s3, 36($sp)
	lw	$s4, 40($sp)
	lw	$s5, 44($sp)
	lw	$s6, 48($sp)
	lw	$s7, 52($sp)
	lw	$fp, 56($sp)
	lw	$a0, 60($sp)
	lw	$a1, 64($sp)
	lw	$a2, 68($sp)
	lw	$a3, 72($sp)
	addiu	$sp, $sp, 80
	lui	$at, 0x8011
	sw	$zero, 26028($at)
	lui	$at, 0x8011
	sw	$zero, 26032($at)
	lui	$at, 0x8011
	sw	$zero, 26024($at)
	lui	$at, 0x8011
	sb	$zero, 26042($at)
	addiu	$t0, $zero, 60
	lui	$at, 0x8011
	sb	$t0, 26043($at)
	jr	$ra
	nop
	.end	EGSDeviceProtectReturn
