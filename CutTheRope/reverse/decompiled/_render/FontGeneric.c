// Cut the Rope 2.6 (iOS) -[ FontGeneric ] decompiled by Ghidra

// ===== -[FontGeneric stringWidth:] @ 0x1c8a5 =====

/* Function Stack Size: 0xc bytes */

float FontGeneric::stringWidth_(ID param_1,SEL param_2,ID param_3)

{
  int iVar1;
  undefined *puVar2;
  ID IVar3;
  undefined4 extraout_r0;
  ID IVar4;
  unsigned_short *puVar5;
  int iVar6;
  undefined8 uVar7;
  undefined8 uVar8;
  undefined8 uVar9;
  ID IStack_40;
  SEL pcStack_3c;
  int iStack_38;
  
  iStack_38 = *(int *)PTR____stack_chk_guard_003208fc;
  IVar3 = _objc_msgSend(param_3,PTR_s_length_003822e0);
  iVar1 = -(IVar3 * 2 + 5 & 0xfffffffc);
  puVar5 = (unsigned_short *)((int)&pcStack_3c + iVar1);
  _objc_msgSend(param_3,PTR_s_getCharacters__00382864,puVar5);
  puVar2 = PTR_s_getCharOffset_c_len__00382868;
  _objc_msgSend(param_1,PTR_s_methodForSelector__0038286c,PTR_s_getCharOffset_c_len__00382868);
  if ((int)IVar3 < 1) {
    uVar7 = 0;
    uVar8 = 0;
  }
  else {
    uVar7 = 0;
    iVar6 = 0;
    pcStack_3c = PTR_s_getCharWidth__00382870;
    do {
      *(ID *)((int)&IStack_40 + iVar1) = IVar3;
      getCharOffset_c_len_(param_1,puVar2,puVar5,iVar6,*(int *)((int)&IStack_40 + iVar1));
      uVar8 = CONCAT44(extraout_r0,extraout_r0);
      IVar4 = _objc_msgSend(param_1,pcStack_3c,(uint)puVar5[iVar6]);
      iVar6 = iVar6 + 1;
      uVar9 = FloatVectorAdd(uVar8,CONCAT44(IVar4,IVar4),2);
      uVar7 = FloatVectorAdd(uVar7,uVar9,2);
    } while (IVar3 != iVar6);
  }
  if (*(int *)PTR____stack_chk_guard_003208fc != iStack_38) {
                    /* WARNING: Subroutine does not return */
    ___stack_chk_fail();
  }
  uVar7 = FloatVectorSub(uVar7,uVar8,2,0x20);
  return (float)uVar7;
}



// ===== -[FontGeneric notifyTextCreated:] @ 0x1c9b5 =====

/* Function Stack Size: 0xc bytes */

void FontGeneric::notifyTextCreated_(ID param_1,SEL param_2,ID param_3)

{
  return;
}



// ===== -[FontGeneric notifyTextChanged:] @ 0x1c9b9 =====

/* Function Stack Size: 0xc bytes */

void FontGeneric::notifyTextChanged_(ID param_1,SEL param_2,ID param_3)

{
  return;
}



// ===== -[FontGeneric notifyTextDeleted:] @ 0x1c9bd =====

/* Function Stack Size: 0xc bytes */

void FontGeneric::notifyTextDeleted_(ID param_1,SEL param_2,ID param_3)

{
  return;
}



// ===== -[FontGeneric getCharmap:] @ 0x1c9c1 =====

/* Function Stack Size: 0xc bytes */

ID FontGeneric::getCharmap_(ID param_1,SEL param_2,int param_3)

{
  return 0;
}



// ===== -[FontGeneric totalCharmaps] @ 0x1c9c5 =====

/* Function Stack Size: 0x8 bytes */

int FontGeneric::totalCharmaps(ID param_1,SEL param_2)

{
  return 0;
}



// ===== -[FontGeneric fontHeight] @ 0x1c9c9 =====

/* Function Stack Size: 0x8 bytes */

float FontGeneric::fontHeight(ID param_1,SEL param_2)

{
  float in_s0;
  
  return in_s0;
}



// ===== -[FontGeneric setCharOffset:LineOffset:SpaceWidth:] @ 0x1c9cd =====

/* Function Stack Size: 0x14 bytes */

void FontGeneric::setCharOffset_LineOffset_SpaceWidth_
               (ID param_1,SEL param_2,float param_3,float param_4,float param_5)

{
  undefined4 in_r2;
  undefined4 in_r3;
  undefined4 in_stack_00000000;
  
  *(undefined4 *)(param_1 + charOffset) = in_r2;
  *(undefined4 *)(param_1 + lineOffset) = in_r3;
  *(undefined4 *)(param_1 + spaceWidth) = in_stack_00000000;
  return;
}



// ===== -[FontGeneric canDraw:] @ 0x1ca09 =====

/* Function Stack Size: 0xc bytes */

char FontGeneric::canDraw_(ID param_1,SEL param_2,unsigned_short param_3)

{
  return '\0';
}



// ===== -[FontGeneric getCharWidth:] @ 0x1ca0d =====

/* Function Stack Size: 0xc bytes */

float FontGeneric::getCharWidth_(ID param_1,SEL param_2,unsigned_short param_3)

{
  float in_s0;
  
  return in_s0;
}



// ===== -[FontGeneric getCharmapIndex:] @ 0x1ca11 =====

/* Function Stack Size: 0xc bytes */

int FontGeneric::getCharmapIndex_(ID param_1,SEL param_2,unsigned_short param_3)

{
  return 0;
}



// ===== -[FontGeneric getCharQuad:] @ 0x1ca15 =====

/* Function Stack Size: 0xc bytes */

int FontGeneric::getCharQuad_(ID param_1,SEL param_2,unsigned_short param_3)

{
  return 0;
}



// ===== -[FontGeneric getLineOffset] @ 0x1ca19 =====

/* Function Stack Size: 0x8 bytes */

float FontGeneric::getLineOffset(ID param_1,SEL param_2)

{
  float in_s0;
  
  return in_s0;
}



// ===== -[FontGeneric getCharOffset:c:len:] @ 0x1ca29 =====

/* Function Stack Size: 0x14 bytes */

float FontGeneric::getCharOffset_c_len_
                (ID param_1,SEL param_2,unsigned_short *param_3,int param_4,int param_5)

{
  int iVar1;
  ID IVar2;
  float fVar3;
  undefined8 uVar4;
  
  iVar1 = kerning;
  if (param_5 - 1 == param_4) {
    fVar3 = 0.0;
  }
  else {
    if (*(int *)(param_1 + kerning) != 0) {
      IVar2 = NSString::stringWithFormat_
                        ((ID)PTR__OBJC_CLASS___NSString_00387f00,PTR_s_stringWithFormat__003822e8,
                         &cf__c_c,(uint)param_3[param_4],(uint)param_3[param_4 + 1]);
      IVar2 = _objc_msgSend(*(ID *)(param_1 + iVar1),PTR_s_objectForKey__00382178,IVar2);
      if (IVar2 != 0) {
        IVar2 = _objc_msgSend(IVar2,PTR_s_intValue_00382180);
        uVar4 = FixedToFP(CONCAT44(IVar2,IVar2),0,0,0,0x20);
        return (float)uVar4;
      }
    }
    fVar3 = *(float *)(charOffset + param_1);
  }
  return fVar3;
}



