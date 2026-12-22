// Cut the Rope 2.6 (iOS) -[ GameView ] decompiled by Ghidra

// ===== -[GameView initFullscreen] @ 0x7ab71 =====

/* Function Stack Size: 0x8 bytes */

ID GameView::initFullscreen(ID param_1,SEL param_2)

{
  ID IVar1;
  ID local_10;
  undefined *local_c;
  
  local_c = PTR_GameView_0038899c;
  local_10 = param_1;
  IVar1 = View::initFullscreen((ID)&local_10,PTR_s_initFullscreen_00382560);
  return IVar1;
}



// ===== -[GameView show] @ 0x7ab9d =====

/* Function Stack Size: 0x8 bytes */

void GameView::show(ID param_1,SEL param_2)

{
  ID local_10;
  undefined *local_c;
  
  local_c = PTR_GameView_0038899c;
  local_10 = param_1;
  BaseElement::show((ID)&local_10,PTR_s_show_003822fc);
  return;
}



// ===== -[GameView hide] @ 0x7abc9 =====

/* Function Stack Size: 0x8 bytes */

void GameView::hide(ID param_1,SEL param_2)

{
  ID local_10;
  undefined *local_c;
  
  local_c = PTR_GameView_0038899c;
  local_10 = param_1;
  BaseElement::hide((ID)&local_10,PTR_s_hide_0038241c);
  return;
}



// ===== -[GameView draw] @ 0x7abf9 =====

/* Function Stack Size: 0x8 bytes */

void GameView::draw(ID param_1,SEL param_2)

{
  char cVar1;
  undefined *puVar2;
  undefined *puVar3;
  undefined *puVar4;
  undefined *puVar5;
  int iVar6;
  ID IVar7;
  int iVar8;
  int iVar9;
  undefined4 uVar10;
  undefined8 unaff_d8;
  undefined8 uVar11;
  
  iVar6 = BaseElement::childsCount(param_1,PTR_s_childsCount_00382608);
  puVar5 = PTR_s_getChild__003822bc;
  puVar4 = PTR_s_draw_003821dc;
  puVar3 = PTR_DAT_00320928;
  puVar2 = PTR_DAT_00320924;
  if (0 < (int)iVar6) {
    iVar8 = 0;
    iVar9 = *(int *)PTR_visible_003209d4;
    do {
      IVar7 = BaseElement::getChild_(param_1,puVar5,iVar8);
      cVar1 = '\0';
      if (IVar7 != 0) {
        cVar1 = *(char *)(IVar7 + iVar9);
      }
      if (IVar7 != 0 && cVar1 != '\0') {
        if (iVar8 == 2) {
          _glDisable(0xde1);
          _glEnable(0xbe2);
          _glBlendFunc(0x302,0x303);
          FUN_0009f158(0,0,*(undefined4 *)puVar3,*(undefined4 *)puVar2,0x3dcccccd,0x3dcccccd,
                       0x3dcccccd,0x3f000000);
          _glColor4f(0x3f800000,0x3f800000,0x3f800000,0x3f800000);
          _glEnable(0xde1);
        }
        draw(IVar7,puVar4);
      }
      iVar8 = iVar8 + 1;
    } while (iVar6 != iVar8);
  }
  IVar7 = BaseElement::getChild_(param_1,puVar5,0);
  if (*(float *)(*(int *)PTR_dimTime_00320a04 + IVar7) <= 0.0) {
    return;
  }
  uVar11 = FloatVectorSub(0x3f8000003f800000,
                          CONCAT44((int)((ulonglong)unaff_d8 >> 0x20),
                                   (float)((double)*(float *)(*(int *)PTR_dimTime_00320a04 + IVar7)
                                          / DAT_0007add0)),2,0x20);
  _glDisable(0xde1);
  _glEnable(0xbe2);
  uVar10 = _glBlendFunc(0x302,0x303);
  FUN_0009f158(uVar10,0,0,*(undefined4 *)PTR_DAT_00320928,*(undefined4 *)PTR_DAT_00320924,0x3f800000
               ,0x3f800000,0x3f800000,(int)uVar11);
  _glColor4f(0x3f800000,0x3f800000,0x3f800000,0x3f800000);
                    /* WARNING: Could not recover jumptable at 0x002876ce. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((int)&DAT_002876d0 + DAT_002876d0))(0xde1);
  return;
}



// ===== -[GameView dealloc] @ 0x7add9 =====

/* Function Stack Size: 0x8 bytes */

void GameView::dealloc(ID param_1,SEL param_2)

{
  ID local_10;
  undefined *local_c;
  
  local_c = PTR_GameView_0038899c;
  local_10 = param_1;
  BaseElement::dealloc((ID)&local_10,PTR_s_dealloc_00382188);
  return;
}



