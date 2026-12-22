// Cut the Rope 2.6 (iOS) -[ Bubble ] decompiled by Ghidra

// ===== -[Bubble dealloc] @ 0x7c719 =====

/* Function Stack Size: 0x8 bytes */

void Bubble::dealloc(ID param_1,SEL param_2)

{
  ID local_14;
  undefined *local_10;
  
  if (*(ID *)(param_1 + animation) != 0) {
    _objc_msgSend(*(ID *)(param_1 + animation),PTR_s_release_00382168);
  }
  local_10 = PTR_Bubble_003889b8;
  local_14 = param_1;
  GameObject::dealloc((ID)&local_14,PTR_s_dealloc_00382188);
  return;
}



// ===== -[Bubble draw] @ 0x7c769 =====

/* Function Stack Size: 0x8 bytes */

void Bubble::draw(ID param_1,SEL param_2)

{
  ID local_20;
  undefined *local_1c;
  ID local_18;
  undefined *local_14;
  
  local_14 = PTR_Bubble_003889b8;
  local_18 = param_1;
  BaseElement::preDraw((ID)&local_18,PTR_s_preDraw_00382c6c);
  if (*(char *)(param_1 + withoutShadow) == '\0') {
    if (*(int *)(param_1 + *(int *)PTR_quadToDraw_00320ea0) == 0xffffffff) {
      thunk_FUN_0000c998(*(undefined4 *)(param_1 + *(int *)PTR_texture_00320d18),
                         *(undefined4 *)(param_1 + *(int *)PTR_drawX_00320ab8),
                         *(undefined4 *)(param_1 + *(int *)PTR_drawY_00320abc));
    }
    else {
      Image::drawQuad_(param_1,PTR_s_drawQuad__003833f0,
                       *(int *)(param_1 + *(int *)PTR_quadToDraw_00320ea0));
    }
  }
  local_1c = PTR_Bubble_003889b8;
  local_20 = param_1;
  BaseElement::postDraw((ID)&local_20,PTR_s_postDraw_00382ca0);
  return;
}



// ===== -[Bubble minScale] @ 0x7c81d =====

/* Function Stack Size: 0x8 bytes */

float Bubble::minScale(ID param_1,SEL param_2)

{
  float in_s0;
  
  return in_s0;
}



// ===== -[Bubble maxScale] @ 0x7c825 =====

/* Function Stack Size: 0x8 bytes */

float Bubble::maxScale(ID param_1,SEL param_2)

{
  float in_s0;
  
  return in_s0;
}



// ===== -[Bubble collisionRadius] @ 0x7c831 =====

/* Function Stack Size: 0x8 bytes */

float Bubble::collisionRadius(ID param_1,SEL param_2)

{
  return (float)((double)*(float *)(param_1 + *(int *)PTR_width_00320960) * DAT_0007c860);
}



// ===== -[Bubble bindPoint] @ 0x7c869 =====

/* Function Stack Size: 0x8 bytes */

Vector Bubble::bindPoint(ID param_1,SEL param_2)

{
  Vector in_d0;
  Vector extraout_d0;
  
  if (param_2 == (SEL)0x0) {
    *(undefined4 *)param_1 = 0;
    *(undefined4 *)(param_1 + 4) = 0;
    return in_d0;
  }
  _objc_msgSend_stret((undefined *)param_1,(ID)param_2,PTR_s_position_003827e8);
  return extraout_d0;
}



// ===== -[Bubble setBindPoint:] @ 0x7c889 =====

/* Function Stack Size: 0x10 bytes */

void Bubble::setBindPoint_(ID param_1,SEL param_2,Vector param_3)

{
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((int)&DAT_00287634 + DAT_00287634))
            (param_3.field0_0x0,param_1,PTR_s_setPosition__003827c8);
  return;
}



// ===== -[Bubble willBind] @ 0x7c899 =====

/* Function Stack Size: 0x8 bytes */

void Bubble::willBind(ID param_1,SEL param_2)

{
  *(undefined1 *)(param_1 + isDrawnByTransporter) = 1;
  return;
}



// ===== -[Bubble isDrawnByTransporter] @ 0x7c8ad =====

/* Function Stack Size: 0x8 bytes */

bool Bubble::isDrawnByTransporter(ID param_1,SEL param_2)

{
  return (uint)*(byte *)(param_1 + isDrawnByTransporter);
}



// ===== -[Bubble positionOnTransporter] @ 0x7c8bd =====

/* Function Stack Size: 0x8 bytes */

float Bubble::positionOnTransporter(ID param_1,SEL param_2)

{
  float in_s0;
  
  return in_s0;
}



// ===== -[Bubble setPositionOnTransporter:] @ 0x7c8cd =====

/* Function Stack Size: 0xc bytes */

void Bubble::setPositionOnTransporter_(ID param_1,SEL param_2,float param_3)

{
  undefined4 in_r2;
  
  *(undefined4 *)(param_1 + _positionOnTransporter) = in_r2;
  return;
}



