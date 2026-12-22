// Cut the Rope 2.6 (iOS) -[ StretchableImage ] decompiled by Ghidra

// ===== -[StretchableImage draw] @ 0xb3059 =====

/* Function Stack Size: 0x8 bytes */

void StretchableImage::draw(ID param_1,SEL param_2)

{
  undefined8 *puVar1;
  int iVar2;
  undefined4 extraout_s1;
  undefined4 extraout_s3;
  undefined4 extraout_s5;
  undefined8 uVar3;
  undefined8 local_5c;
  undefined8 uStack_54;
  undefined8 local_4c;
  undefined8 uStack_44;
  undefined4 local_3c;
  undefined4 local_38;
  undefined4 local_34;
  undefined4 local_30;
  undefined4 local_2c;
  undefined4 local_28;
  undefined4 local_24;
  undefined4 local_20;
  int local_1c;
  
  iVar2 = *(int *)PTR____stack_chk_guard_003208fc;
  local_1c = iVar2;
  BaseElement::preDraw(param_1,PTR_s_preDraw_00382c6c);
  local_38 = *(undefined4 *)(*(int *)PTR_drawY_00320abc + param_1);
  puVar1 = (undefined8 *)
           (*(int *)(*(int *)(param_1 + *(int *)PTR_texture_00320d18) + *(int *)PTR_quads_00320e80)
           + *(int *)(param_1 + *(int *)PTR_quadToDraw_00320ea0) * 0x20);
  local_5c = *puVar1;
  uStack_54 = puVar1[1];
  local_3c = *(undefined4 *)(*(int *)PTR_drawX_00320ab8 + param_1);
  local_4c = puVar1[2];
  uStack_44 = puVar1[3];
  uVar3 = FloatVectorAdd(CONCAT44(extraout_s3,local_3c),
                         CONCAT44(extraout_s5,*(undefined4 *)(*(int *)PTR_width_00320960 + param_1))
                         ,2);
  local_34 = (undefined4)uVar3;
  uVar3 = FloatVectorAdd(CONCAT44(extraout_s1,local_38),
                         CONCAT44(extraout_s3,*(undefined4 *)(*(int *)PTR_height_0032094c + param_1)
                                 ),2);
  local_28 = (undefined4)uVar3;
  local_30 = local_38;
  local_2c = local_3c;
  local_24 = local_34;
  local_20 = local_28;
  _glBindTexture(local_28,0xde1,
                 *(undefined4 *)
                  (*(int *)(param_1 + *(int *)PTR_texture_00320d18) + *(int *)PTR__name_00320908));
  _glVertexPointer(2,0x1406,0,&local_3c);
  _glTexCoordPointer(2,0x1406,0,&local_5c);
  _glDrawArrays(5,0,4);
  BaseElement::postDraw(param_1,PTR_s_postDraw_00382ca0);
  if (iVar2 != local_1c) {
                    /* WARNING: Subroutine does not return */
    ___stack_chk_fail();
  }
  return;
}



