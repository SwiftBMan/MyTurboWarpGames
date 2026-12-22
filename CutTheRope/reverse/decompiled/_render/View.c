// Cut the Rope 2.6 (iOS) -[ View ] decompiled by Ghidra

// ===== -[View initFullscreen] @ 0xe49ad =====

/* Function Stack Size: 0x8 bytes */

ID View::initFullscreen(ID param_1,SEL param_2)

{
  undefined *puVar1;
  undefined *puVar2;
  ID IVar3;
  ID local_10;
  undefined *local_c;
  
  local_c = PTR_View_00388bb4;
  local_10 = param_1;
  IVar3 = BaseElement::init((ID)&local_10,PTR_s_init_00382150);
  puVar2 = PTR_height_0032094c;
  puVar1 = PTR_DAT_00320924;
  if (IVar3 != 0) {
    *(undefined4 *)(*(int *)PTR_width_00320960 + IVar3) = *(undefined4 *)PTR_DAT_00320928;
    *(undefined4 *)(*(int *)puVar2 + IVar3) = *(undefined4 *)puVar1;
  }
  return IVar3;
}



// ===== -[View draw] @ 0xe4a2d =====

/* Function Stack Size: 0x8 bytes */

void View::draw(ID param_1,SEL param_2)

{
  ID local_20;
  undefined *local_1c;
  ID local_18;
  undefined *local_14;
  
  _glColor4f(0x3f800000,0x3f800000,0x3f800000,0x3f800000);
  _glEnable(0xde1);
  _glEnable(0xbe2);
  _glBlendFunc(0x302,0x303);
  local_14 = PTR_View_00388bb4;
  local_18 = param_1;
  BaseElement::preDraw((ID)&local_18,PTR_s_preDraw_00382c6c);
  local_1c = PTR_View_00388bb4;
  local_20 = param_1;
  BaseElement::postDraw((ID)&local_20,PTR_s_postDraw_00382ca0);
  _glDisable(0xde1);
  _glDisable(0xbe2);
  return;
}



