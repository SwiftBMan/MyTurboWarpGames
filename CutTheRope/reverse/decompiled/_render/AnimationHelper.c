// Cut the Rope 2.6 (iOS) -[ AnimationHelper ] decompiled by Ghidra

// ===== -[AnimationHelper timelineFinished:] @ 0x9581d =====

/* Function Stack Size: 0xc bytes */

void AnimationHelper::timelineFinished_(ID param_1,SEL param_2,ID param_3)

{
  int iVar1;
  int iVar2;
  undefined1 uVar3;
  
  iVar1 = *(int *)(param_1 + action);
  if (iVar1 == 2) {
    iVar2 = *(int *)PTR_removalScheduled_00320d10;
    iVar1 = *(int *)(param_3 + *(int *)PTR_element_00320974);
    uVar3 = 1;
  }
  else {
    if (iVar1 == 1) {
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
      (*(code *)((int)&DAT_00287634 + DAT_00287634))
                (*(undefined4 *)(param_3 + *(int *)PTR_element_00320974),PTR_s_setEnabled__0038225c,
                 0);
      return;
    }
    if (iVar1 != 0) {
      return;
    }
    iVar2 = *(int *)PTR_visible_003209d4;
    iVar1 = *(int *)(param_3 + *(int *)PTR_element_00320974);
    uVar3 = 0;
  }
  *(undefined1 *)(iVar1 + iVar2) = uVar3;
  return;
}



