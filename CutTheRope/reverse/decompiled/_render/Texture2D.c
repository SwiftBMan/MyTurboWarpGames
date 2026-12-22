// Cut the Rope 2.6 (iOS) -[ Texture2D ] decompiled by Ghidra

// ===== -[Texture2D initWithPVRTCData:level:bpp:hasAlpha:length:] @ 0xe229 =====

/* Function Stack Size: 0x1c bytes */

ID Texture2D::initWithPVRTCData_level_bpp_hasAlpha_length_
             (ID param_1,SEL param_2,const_void__ param_3,int param_4,int param_5,char param_6,
             int param_7)

{
  ID self;
  int iVar1;
  undefined4 *puVar2;
  int iVar3;
  undefined4 uVar4;
  undefined8 uVar5;
  ID local_2c;
  undefined *local_28;
  undefined4 local_24;
  
  local_28 = PTR_Texture2D_003888e8;
  local_2c = param_1;
  self = NSObject::init((ID)&local_2c,PTR_s_init_00382150);
  iVar1 = _name;
  if (self != 0) {
    _glGenTextures(1,self + _name);
    _glGetIntegerv(&DAT_00008069,&local_24);
    _glBindTexture(0xde1,*(undefined4 *)(self + iVar1));
    applyTexParameters((ID)PTR_Texture2D_00387edc,PTR_s_applyTexParameters_00382390);
    iVar3 = param_7 * param_5 * param_7;
    iVar1 = (int)(iVar3 + ((uint)(iVar3 >> 0x1f) >> 0x1d)) >> 3;
    if (param_6 == '\0') {
      uVar4 = 0x8c01;
      if (param_5 == 4) {
        uVar4 = 0x8c00;
      }
    }
    else {
      uVar4 = 0x8c03;
      if (param_5 == 4) {
        uVar4 = 0x8c02;
      }
    }
    if (iVar3 < 0x100) {
      iVar1 = 0x20;
    }
    _glCompressedTexImage2D(0xde1,param_4,uVar4,param_7,param_7,0,iVar1,param_3);
    _glBindTexture(0xde1,local_24);
    uVar5 = FixedToFP(CONCAT44(param_7,param_7),0,0,0,0x20);
    puVar2 = (undefined4 *)(_size + self);
    uVar4 = (undefined4)uVar5;
    *puVar2 = uVar4;
    puVar2[1] = uVar4;
    *(int *)(self + _width) = param_7;
    *(int *)(self + _height) = param_7;
    *(undefined4 *)(self + _maxS) = 0x3f800000;
    *(undefined4 *)(self + _maxT) = 0x3f800000;
    *(undefined4 *)(self + quadsCount) = 0;
    NSObject::calculateForQuickDrawing(self,PTR_s_calculateForQuickDrawing_00382388,uVar4);
  }
  return self;
}



// ===== -[Texture2D initWithPVRTCFile:] @ 0xe3a1 =====

/* Function Stack Size: 0xc bytes */

ID Texture2D::initWithPVRTCFile_(ID param_1,SEL param_2,ID param_3)

{
  int iVar1;
  int iVar2;
  ID self;
  ID IVar3;
  unsigned_int uVar4;
  undefined4 *puVar5;
  undefined8 uVar6;
  undefined4 extraout_s3;
  undefined8 uVar7;
  ID local_1c;
  undefined *local_18;
  
  local_18 = PTR_Texture2D_003888e8;
  local_1c = param_1;
  self = NSObject::init((ID)&local_1c,PTR_s_init_00382150);
  if (self != 0) {
    IVar3 = _objc_msgSend((ID)PTR_PVRTexture_00387f34,PTR_s_alloc_0038215c);
    IVar3 = PVRTexture::initWithContentsOfFile_
                      (IVar3,PTR_s_initWithContentsOfFile__003823d0,param_3);
    PVRTexture::setRetainName_(IVar3,PTR_s_setRetainName__003823d4,'\x01');
    uVar4 = PVRTexture::name(IVar3,PTR_s_name_0038219c);
    *(unsigned_int *)(self + _name) = uVar4;
    *(undefined4 *)(self + _maxS) = 0x3f800000;
    *(undefined4 *)(self + _maxT) = 0x3f800000;
    uVar4 = PVRTexture::width(IVar3,PTR_s_width_003823a0);
    iVar1 = _width;
    *(unsigned_int *)(self + _width) = uVar4;
    uVar4 = PVRTexture::height(IVar3,PTR_s_height_003823a4);
    uVar6 = FixedToFP(CONCAT44(uVar4,uVar4),0,1,0,0x20);
    *(unsigned_int *)(self + _height) = uVar4;
    iVar2 = quadsCount;
    puVar5 = (undefined4 *)(_size + self);
    uVar7 = FixedToFP(CONCAT44(extraout_s3,*(undefined4 *)(self + iVar1)),0,1,0,0x20);
    *puVar5 = (int)uVar7;
    puVar5[1] = (int)uVar6;
    *(undefined4 *)(self + iVar2) = 0;
    NSObject::calculateForQuickDrawing(self,PTR_s_calculateForQuickDrawing_00382388,(int)uVar6);
    _objc_msgSend(IVar3,PTR_s_release_00382168);
  }
  return self;
}



// ===== -[Texture2D drawAtPoint:] @ 0xde15 =====

/* Function Stack Size: 0x10 bytes */

void __thiscall Texture2D::drawAtPoint_(Texture2D *this,ID param_1,SEL param_2,CGPoint param_3)

{
  unsigned_int uVar1;
  undefined4 in_r3;
  int iVar2;
  undefined8 in_d1;
  undefined8 uVar3;
  SEL local_50 [2];
  undefined4 local_48;
  SEL local_40;
  undefined4 local_3c;
  undefined4 local_38;
  undefined4 local_34;
  undefined8 local_30;
  undefined4 local_28;
  undefined8 local_24;
  undefined4 local_1c;
  undefined4 local_18;
  undefined4 local_14;
  int local_10;
  
  iVar2 = *(int *)PTR____stack_chk_guard_003208fc;
  local_30 = 0;
  local_28 = *(undefined4 *)(this + _maxS);
  local_24 = 0;
  local_1c = *(undefined4 *)(this + _maxT);
  uVar3 = FixedToFP(CONCAT44(param_3.field1_0x4,*(undefined4 *)(this + _realWidth)),0,1,0,0x20);
  uVar3 = FloatVectorAdd(CONCAT44(param_2,param_2),uVar3,2);
  local_48 = (undefined4)uVar3;
  uVar3 = FixedToFP(CONCAT44((int)((ulonglong)in_d1 >> 0x20),*(undefined4 *)(this + _realHeight)),0,
                    1,0,0x20);
  uVar3 = FloatVectorAdd(CONCAT44(in_r3,in_r3),uVar3,2);
  local_3c = (undefined4)uVar3;
  local_50[0] = param_2;
  local_40 = param_2;
  local_38 = local_48;
  local_34 = local_3c;
  local_18 = local_28;
  local_14 = local_1c;
  local_10 = iVar2;
  uVar1 = getName((ID)this,PTR_s_getName_00382384);
  _glBindTexture(0xde1,uVar1);
  _glVertexPointer(2,0x1406,0,local_50);
  _glTexCoordPointer(2,0x1406,0,&local_30);
  _glDrawArrays(5,0,4);
  if (iVar2 != local_10) {
                    /* WARNING: Subroutine does not return */
    ___stack_chk_fail();
  }
  return;
}



// ===== -[Texture2D drawWOBindAtX:Y:] @ 0xdf11 =====

/* Function Stack Size: 0x10 bytes */

void Texture2D::drawWOBindAtX_Y_(ID param_1,SEL param_2,float param_3,float param_4)

{
  undefined4 in_r2;
  undefined4 in_r3;
  int iVar1;
  undefined8 in_d1;
  undefined8 uVar2;
  undefined1 local_50 [8];
  undefined4 local_48;
  undefined4 local_3c;
  undefined4 local_38;
  undefined4 local_34;
  undefined8 local_30;
  undefined4 local_28;
  undefined8 local_24;
  undefined4 local_1c;
  undefined4 local_18;
  undefined4 local_14;
  int local_10;
  
  iVar1 = *(int *)PTR____stack_chk_guard_003208fc;
  local_30 = 0;
  local_28 = *(undefined4 *)(_maxS + param_1);
  local_24 = 0;
  local_1c = *(undefined4 *)(_maxT + param_1);
  uVar2 = FixedToFP(CONCAT44(param_4,*(undefined4 *)(_realWidth + param_1)),0,1,0,0x20);
  uVar2 = FloatVectorAdd(uVar2,CONCAT44(in_r2,in_r2),2);
  local_48 = (undefined4)uVar2;
  uVar2 = FixedToFP(CONCAT44((int)((ulonglong)in_d1 >> 0x20),*(undefined4 *)(param_1 + _realHeight))
                    ,0,1,0,0x20);
  uVar2 = FloatVectorAdd(uVar2,CONCAT44(in_r3,in_r3),2);
  local_3c = (undefined4)uVar2;
  local_38 = local_48;
  local_34 = local_3c;
  local_18 = local_28;
  local_14 = local_1c;
  local_10 = iVar1;
  _glVertexPointer(local_48,2,0x1406,0,local_50);
  _glTexCoordPointer(2,0x1406,0,&local_30);
  _glDrawArrays(5,0,4);
  if (iVar1 != local_10) {
                    /* WARNING: Subroutine does not return */
    ___stack_chk_fail();
  }
  return;
}



// ===== -[Texture2D drawRect:At:] @ 0xdff5 =====

/* Function Stack Size: 0x20 bytes */

void Texture2D::drawRect_At_(ID param_1,SEL param_2,Rectangle param_3,CGPoint param_4)

{
  unsigned_int uVar1;
  undefined4 in_r2;
  undefined4 in_r3;
  int iVar2;
  undefined8 in_d3;
  undefined8 uVar3;
  undefined8 in_d4;
  undefined8 uVar4;
  undefined8 in_d5;
  undefined8 uVar5;
  undefined8 uVar6;
  undefined8 uVar7;
  undefined4 in_stack_00000000;
  undefined4 in_stack_00000004;
  undefined4 in_stack_00000008;
  undefined4 in_stack_0000000c;
  undefined1 local_5c [8];
  undefined4 local_54;
  undefined4 local_48;
  undefined4 local_44;
  undefined4 local_40;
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
  uVar3 = CONCAT44((int)((ulonglong)in_d3 >> 0x20),in_stack_00000004);
  uVar6 = CONCAT44(param_4.field1_0x4,in_stack_00000000);
  uVar4 = CONCAT44((int)((ulonglong)in_d4 >> 0x20),*(undefined4 *)(_invHeight + param_1));
  uVar7 = FloatVectorAdd(uVar3,CONCAT44(in_stack_0000000c,in_stack_0000000c),2);
  local_48 = (undefined4)uVar7;
  uVar5 = CONCAT44((int)((ulonglong)in_d5 >> 0x20),*(undefined4 *)(_invWidth + param_1));
  uVar7 = FloatVectorAdd(uVar6,CONCAT44(in_stack_00000008,in_stack_00000008),2);
  local_54 = (undefined4)uVar7;
  uVar7 = FloatVectorMult(uVar3,uVar4,2,0x20);
  uVar3 = FloatVectorMult(CONCAT44(in_r3,in_r3),uVar4,2,0x20);
  uVar4 = FloatVectorMult(CONCAT44(in_r2,in_r2),uVar5,2,0x20);
  uVar6 = FloatVectorMult(uVar6,uVar5,2,0x20);
  uVar7 = FloatVectorAdd(uVar3,uVar7,2);
  uVar6 = FloatVectorAdd(uVar4,uVar6,2);
  local_3c = (undefined4)uVar4;
  local_38 = (undefined4)uVar3;
  local_34 = (undefined4)uVar6;
  local_28 = (undefined4)uVar7;
  local_44 = local_54;
  local_40 = local_48;
  local_30 = local_38;
  local_2c = local_3c;
  local_24 = local_34;
  local_20 = local_28;
  local_1c = iVar2;
  uVar1 = getName(param_1,PTR_s_getName_00382384);
  _glBindTexture(0xde1,uVar1);
  _glVertexPointer(2,0x1406,0,local_5c);
  _glTexCoordPointer(2,0x1406,0,&local_3c);
  _glDrawArrays(5,0,4);
  if (iVar2 != local_1c) {
                    /* WARNING: Subroutine does not return */
    ___stack_chk_fail();
  }
  return;
}



// ===== -[Texture2D drawPolygon:Texels:Count:Mode:] @ 0xe105 =====

/* Function Stack Size: 0x18 bytes */

void Texture2D::drawPolygon_Texels_Count_Mode_
               (ID param_1,SEL param_2,const_float__ param_3,const_float__ param_4,int param_5,
               int param_6)

{
  unsigned_int uVar1;
  
  uVar1 = getName(param_1,PTR_s_getName_00382384);
  _glBindTexture(0xde1,uVar1);
  _glVertexPointer(2,0x1406,0,param_3);
  _glTexCoordPointer(2,0x1406,0,param_4);
                    /* WARNING: Could not recover jumptable at 0x00287686. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((int)&DAT_00287688 + DAT_00287688))(param_6,0,param_5);
  return;
}



// ===== -[Texture2D drawInRect:] @ 0xe151 =====

/* Function Stack Size: 0x18 bytes */

void Texture2D::drawInRect_(ID param_1,SEL param_2,Rectangle param_3)

{
  undefined8 uVar1;
  unsigned_int uVar2;
  undefined4 in_r2;
  undefined4 in_r3;
  int iVar3;
  undefined4 in_stack_00000000;
  undefined4 in_stack_00000004;
  undefined1 local_50 [8];
  undefined4 local_48;
  undefined4 local_3c;
  undefined4 local_38;
  undefined4 local_34;
  undefined8 local_30;
  undefined4 local_28;
  undefined8 local_24;
  undefined4 local_1c;
  undefined4 local_18;
  undefined4 local_14;
  int local_10;
  
  iVar3 = *(int *)PTR____stack_chk_guard_003208fc;
  uVar1 = FloatVectorAdd(CONCAT44(in_r2,in_r2),CONCAT44(param_3.field3_0xc,in_stack_00000000),2);
  local_48 = (undefined4)uVar1;
  local_30 = 0;
  local_28 = *(undefined4 *)(_maxS + param_1);
  local_24 = 0;
  uVar1 = FloatVectorAdd(CONCAT44(in_r3,in_r3),CONCAT44(param_3.field1_0x4,in_stack_00000004),2);
  local_3c = (undefined4)uVar1;
  local_1c = *(undefined4 *)(_maxT + param_1);
  local_38 = local_48;
  local_34 = local_3c;
  local_18 = local_28;
  local_14 = local_1c;
  local_10 = iVar3;
  uVar2 = getName(param_1,PTR_s_getName_00382384);
  _glBindTexture(0xde1,uVar2);
  _glVertexPointer(2,0x1406,0,local_50);
  _glTexCoordPointer(2,0x1406,0,&local_30);
  _glDrawArrays(5,0,4);
  if (iVar3 != local_10) {
                    /* WARNING: Subroutine does not return */
    ___stack_chk_fail();
  }
  return;
}



// ===== -[Texture2D initWithString:dimensions:alignment:font:] @ 0xdb3d =====

/* Function Stack Size: 0x1c bytes */

ID __thiscall
Texture2D::initWithString_dimensions_alignment_font_
          (Texture2D *this,ID param_1,SEL param_2,ID param_3,CGSize param_4,int param_5,ID param_6)

{
  ID IVar1;
  ID IVar2;
  size_t sVar3;
  size_t sVar4;
  undefined4 uVar5;
  SEL pcVar6;
  int iVar7;
  undefined8 uVar8;
  float extraout_s1;
  CGSize CVar9;
  ID in_stack_00000008;
  undefined4 local_28;
  undefined4 local_24;
  
  if (in_stack_00000008 == 0) {
    IVar1 = NSAssertionHandler::currentHandler
                      ((ID)PTR__OBJC_CLASS___NSAssertionHandler_00387f2c,
                       PTR_s_currentHandler_003823ac,param_4.field0_0x0);
    IVar2 = NSString::stringWithUTF8String_
                      ((ID)PTR__OBJC_CLASS___NSString_00387f00,PTR_s_stringWithUTF8String__003823b0,
                       "/Volumes/ZeptoBuildRaid1/buildAgent3/work/25f582fa7f34efce/libs/iframework/iframework/support/Texture2D.m"
                      );
    NSAssertionHandler::handleFailureInMethod_object_file_lineNumber_description_
              (IVar1,PTR_s_handleFailureInMethod_object_fil_003823b4,param_1,this,IVar2,0x22c,
               &cf_Invalidfont);
  }
  uVar8 = FPToFixed(CONCAT44(param_3,param_3),0,1,3,0x20);
  sVar3 = FUN_000b8af8((int)uVar8);
  uVar8 = FPToFixed(CONCAT44(param_5,param_5),0,1,3,0x20);
  sVar4 = FUN_000b8af8((int)uVar8);
  uVar5 = _CGColorSpaceCreateDeviceGray();
  pcVar6 = _calloc(sVar4,sVar3);
  iVar7 = _CGBitmapContextCreate(pcVar6,sVar3,sVar4,8,sVar3,uVar5,0);
  _CGColorSpaceRelease(uVar5);
  if (iVar7 == 0) {
    _free(pcVar6);
    _objc_msgSend((ID)this,PTR_s_release_00382168);
    IVar1 = 0;
  }
  else {
    _CGContextSetGrayFillColor(iVar7,0x3f800000,0x3f800000);
    uVar8 = FixedToFP(CONCAT44(sVar4,sVar4),0,1,0,0x20);
    _CGContextTranslateCTM(iVar7,0,(int)uVar8);
    _CGContextScaleCTM(iVar7,0x3f800000,0xbf800000);
    _UIGraphicsPushContext(iVar7);
    IVar1 = UIFont::class((ID)PTR__OBJC_CLASS___UIFont_00387f30,PTR_s_class_00382398);
    IVar1 = _objc_msgSend(in_stack_00000008,PTR_s_isKindOfClass__003823b8,IVar1);
    if ((IVar1 & 0xff) != 0) {
      if (param_2 == (SEL)0x0) {
        local_24 = 0;
        local_28 = 0;
      }
      else {
        _objc_msgSend_stret((undefined *)&local_28,(ID)param_2,
                            PTR_s_drawInRect_withFont_lineBreakMod_003823bc,0,0,param_3,param_5,
                            in_stack_00000008,0,param_6);
      }
    }
    CVar9.field0_0x0 = (float)_UIGraphicsPopContext();
    CVar9.field1_0x4 = extraout_s1;
    IVar1 = initWithData_pixelFormat_pixelsWide_pixelsHigh_contentSize_
                      (this,(ID)PTR_s_initWithData_pixelFormat_pixelsW_003821fc,pcVar6,&DAT_00000004
                       ,sVar3,sVar4,param_3,CVar9);
    _CGContextRelease(iVar7);
    _free(pcVar6);
  }
  return IVar1;
}



// ===== -[Texture2D initWithString:fontName:fontSize:] @ 0xdd21 =====

/* Function Stack Size: 0x14 bytes */

ID Texture2D::initWithString_fontName_fontSize_
             (ID param_1,SEL param_2,ID param_3,ID param_4,float param_5)

{
  ID IVar1;
  CGSize extraout_d0;
  CGSize extraout_d0_00;
  CGSize CVar2;
  float extraout_s2;
  float extraout_s2_00;
  float fVar3;
  undefined4 in_stack_00000000;
  ID local_24;
  int local_20;
  
  IVar1 = UIFont::fontWithName_size_
                    ((ID)PTR__OBJC_CLASS___UIFont_00387f30,PTR_s_fontWithName_size__003823c0,param_5
                     ,param_4,in_stack_00000000);
  if (param_3 == 0) {
    local_20 = 0;
    local_24 = 0;
    CVar2 = extraout_d0;
    fVar3 = extraout_s2;
  }
  else {
    _objc_msgSend_stret((undefined *)&local_24,param_3,PTR_s_sizeWithFont__003823c4,IVar1);
    CVar2 = extraout_d0_00;
    fVar3 = extraout_s2_00;
  }
  IVar1 = initWithString_dimensions_alignment_fontName_fontSize_
                    ((Texture2D *)param_1,(ID)PTR_s_initWithString_dimensions_alignm_003823c8,
                     (SEL)param_3,local_24,CVar2,local_20,1,fVar3);
  return IVar1;
}



// ===== -[Texture2D initWithString:dimensions:alignment:fontName:fontSize:] @ 0xdda9 =====

/* Function Stack Size: 0x20 bytes */

ID __thiscall
Texture2D::initWithString_dimensions_alignment_fontName_fontSize_
          (Texture2D *this,ID param_1,SEL param_2,ID param_3,CGSize param_4,int param_5,ID param_6,
          float param_7)

{
  ID IVar1;
  CGSize extraout_d0;
  undefined4 in_stack_00000008;
  undefined4 in_stack_0000000c;
  
  IVar1 = UIFont::fontWithName_size_
                    ((ID)PTR__OBJC_CLASS___UIFont_00387f30,PTR_s_fontWithName_size__003823c0,
                     param_4.field0_0x0,in_stack_00000008,in_stack_0000000c);
  if (IVar1 == 0) {
    _objc_msgSend((ID)this,PTR_s_release_00382168);
    return 0;
  }
  IVar1 = initWithString_dimensions_alignment_font_
                    (this,(ID)PTR_s_initWithString_dimensions_alignm_003823cc,param_2,param_3,
                     extraout_d0,param_5,param_6);
  return IVar1;
}



// ===== -[Texture2D initWithImage:] @ 0xd2fd =====

/* Function Stack Size: 0xc bytes */

ID Texture2D::initWithImage_(ID param_1,SEL param_2,ID param_3)

{
  bool bVar1;
  ushort uVar2;
  undefined *puVar3;
  ID IVar4;
  int iVar5;
  uint uVar6;
  int iVar7;
  undefined4 uVar8;
  undefined4 uVar9;
  int iVar10;
  uint *puVar11;
  float *pfVar12;
  uint uVar13;
  undefined4 uVar14;
  uint *puVar15;
  undefined4 uVar16;
  uint *puVar17;
  undefined4 uVar18;
  undefined4 uVar19;
  undefined4 uVar20;
  uint uVar21;
  undefined4 uVar22;
  uint uVar23;
  undefined8 uVar24;
  undefined8 uVar25;
  undefined8 uVar26;
  undefined8 uVar27;
  undefined8 uVar28;
  undefined8 uVar29;
  uint *local_94;
  undefined4 local_68;
  undefined4 uStack_64;
  undefined4 uStack_60;
  undefined4 uStack_5c;
  undefined4 local_58;
  undefined4 local_54;
  
  IVar4 = _objc_msgSend(param_3,PTR_s_CGImage_003823a8);
  if (IVar4 == 0) {
    _objc_msgSend(param_1,PTR_s_release_00382168);
    return 0;
  }
  iVar5 = _CGImageGetAlphaInfo(IVar4);
  uVar6 = _CGImageGetBitsPerComponent(IVar4);
  iVar7 = _CGImageGetColorSpace(IVar4);
  if (iVar7 == 0) {
    iVar7 = 4;
  }
  else {
    iVar7 = DAT_00393500;
    if (3 < iVar5 - 1U && uVar6 < 8) {
      iVar7 = 1;
    }
  }
  uVar8 = _CGImageGetWidth(IVar4);
  puVar3 = PTR__CGAffineTransformIdentity_00320994;
  uVar24 = FixedToFP(CONCAT44(uVar8,uVar8),0,1,0,0x20);
  uVar26 = FPToFixed(uVar24,0,1,3,0x20);
  uVar8 = _CGImageGetHeight(IVar4);
  uVar25 = FixedToFP(CONCAT44(uVar8,uVar8),0,1,0,0x20);
  uVar13 = (uint)uVar26;
  uVar26 = FPToFixed(uVar25,0,1,3,0x20);
  uVar23 = (uint)uVar26;
  uVar6 = uVar13;
  if (uVar13 < 0x1001) {
    uVar6 = uVar23;
  }
  uVar21 = uVar13;
  if (uVar6 < 0x1001) {
    uVar8 = *(undefined4 *)puVar3;
    uVar14 = *(undefined4 *)(puVar3 + 4);
    uVar16 = *(undefined4 *)(puVar3 + 8);
    uVar18 = *(undefined4 *)(puVar3 + 0x14);
    uVar19 = *(undefined4 *)(puVar3 + 0x10);
    uVar22 = *(undefined4 *)(puVar3 + 0xc);
  }
  else {
    do {
      do {
        uVar6 = uVar23;
        _CGAffineTransformScale(&local_68);
        uVar25 = FloatVectorMult(uVar25,0x3f0000003f000000,2,0x20);
        uVar24 = FloatVectorMult(uVar24,0x3f0000003f000000,2,0x20);
        uVar13 = uVar21 >> 1;
        uVar23 = uVar6 >> 1;
        bVar1 = 0x2001 < uVar21;
        uVar21 = uVar13;
      } while (bVar1);
      uVar8 = local_68;
      uVar14 = uStack_64;
      uVar16 = uStack_60;
      uVar18 = local_54;
      uVar19 = local_58;
      uVar22 = uStack_5c;
    } while (0x2001 < uVar6);
  }
  switch(iVar7) {
  case 0:
  case 2:
  case 3:
    uVar9 = _CGColorSpaceCreateDeviceRGB();
    local_94 = _malloc(uVar23 * uVar13 * 4);
    uVar20 = 0x4001;
    goto LAB_0000d488;
  case 1:
    uVar9 = _CGColorSpaceCreateDeviceRGB();
    local_94 = _malloc(uVar23 * uVar13 * 4);
    uVar20 = 0x4005;
LAB_0000d488:
    uVar20 = _CGBitmapContextCreate(local_94,uVar13,uVar23,8,uVar13 << 2,uVar9,uVar20);
    _CGColorSpaceRelease(uVar9);
    break;
  case 4:
    local_94 = _malloc(uVar13 * uVar23);
    uVar20 = _CGBitmapContextCreate(local_94,uVar13,uVar23,8,uVar13,0,7);
    break;
  default:
    NSException::raise_format_
              ((ID)PTR__OBJC_CLASS___NSException_00387f28,PTR_s_raise_format__00382394,
               *(undefined4 *)PTR__NSInternalInconsistencyException_00320998,&cf_Invalidpixelformat)
    ;
    uVar20 = 0;
    local_94 = (uint *)0x0;
  }
  uVar27 = FixedToFP(CONCAT44(uVar13,uVar13),0,1,0,0x20);
  uVar28 = FixedToFP(CONCAT44(uVar23,uVar23),0,1,0,0x20);
  _CGContextClearRect(uVar20,0,0,(float)uVar27,(float)uVar28);
  uVar26 = FloatVectorSub(uVar28,uVar25,2,0x20);
  _CGContextTranslateCTM(uVar20,0,(int)uVar26);
  iVar10 = _CGAffineTransformIsIdentity(uVar8,uVar14,uVar16,uVar22,uVar19,uVar18);
  if (iVar10 == 0) {
    _CGContextConcatCTM(uVar20,uVar8,uVar14,uVar16,uVar22,uVar19,uVar18);
  }
  uVar8 = _CGImageGetWidth(IVar4);
  uVar29 = FixedToFP(CONCAT44(uVar8,uVar8),0,1,0,0x20);
  uVar8 = _CGImageGetHeight(IVar4);
  uVar26 = FixedToFP(CONCAT44(uVar8,uVar8),0,1,0,0x20);
  _CGContextDrawImage((int)uVar26,uVar20,0,0,(int)uVar29,(int)uVar26,IVar4);
  if (iVar7 == 3) {
    iVar10 = uVar13 * uVar23;
    puVar11 = _malloc(iVar10 * 2);
    if (iVar10 != 0) {
      puVar15 = puVar11;
      puVar17 = local_94;
      do {
        uVar6 = *puVar17;
        iVar10 = iVar10 + -1;
        uVar2 = (ushort)(uVar6 >> 0x10);
        *(ushort *)puVar15 =
             uVar2 >> 2 & 0x3e |
             (ushort)((uVar6 & 0xf8) << 8) | (ushort)(uVar6 >> 5) & 0x7c0 | uVar2 >> 0xf;
        puVar15 = (uint *)((int)puVar15 + 2);
        puVar17 = puVar17 + 1;
      } while (iVar10 != 0);
    }
  }
  else {
    if (iVar7 != 2) {
      if (iVar7 == 1) {
        iVar10 = uVar13 * uVar23;
        puVar11 = _malloc(iVar10 * 2);
        if (iVar10 != 0) {
          puVar15 = puVar11;
          puVar17 = local_94;
          do {
            uVar6 = *puVar17;
            iVar10 = iVar10 + -1;
            *(ushort *)puVar15 =
                 (ushort)((uVar6 & 0xf8) << 8) | (ushort)(uVar6 >> 5) & 0x7e0 |
                 ((ushort)(uVar6 >> 0x10) & 0xff) >> 3;
            puVar15 = (uint *)((int)puVar15 + 2);
            puVar17 = puVar17 + 1;
          } while (iVar10 != 0);
        }
        _free(local_94);
        local_94 = puVar11;
      }
      goto LAB_0000d67a;
    }
    iVar10 = uVar13 * uVar23;
    puVar11 = _malloc(iVar10 * 2);
    if (iVar10 != 0) {
      puVar15 = puVar11;
      puVar17 = local_94;
      do {
        uVar6 = *puVar17;
        iVar10 = iVar10 + -1;
        uVar2 = (ushort)(uVar6 >> 0x10);
        *(ushort *)puVar15 =
             uVar2 & 0xf0 |
             (ushort)((uVar6 & 0xf0) << 8) | (ushort)(uVar6 >> 4) & 0xf00 | uVar2 >> 0xc;
        puVar15 = (uint *)((int)puVar15 + 2);
        puVar17 = puVar17 + 1;
      } while (iVar10 != 0);
    }
  }
  _free(local_94);
  local_94 = puVar11;
LAB_0000d67a:
  pfVar12 = (float *)(_size + param_1);
  *pfVar12 = (float)uVar24;
  pfVar12[1] = (float)uVar25;
  *(uint *)(param_1 + _width) = uVar13;
  *(uint *)(param_1 + _height) = uVar23;
  *(int *)(param_1 + _format) = iVar7;
  *(float *)(_maxS + param_1) = (float)uVar24 / (float)uVar27;
  *(float *)(_maxT + param_1) = (float)uVar25 / (float)uVar28;
  iVar7 = _hasPremultipliedAlpha;
  *(undefined1 *)(param_1 + _hasPremultipliedAlpha) = 0;
  *(undefined4 *)(param_1 + _name) = 0xffffffff;
  *(uint **)(param_1 + _data) = local_94;
  *(undefined4 *)(param_1 + quadsCount) = 0;
  calculateForQuickDrawing(param_1,PTR_s_calculateForQuickDrawing_00382388);
  generateGLTexture(param_1,PTR_s_generateGLTexture_0038238c);
  *(bool *)(param_1 + iVar7) = iVar5 == 1 || iVar5 == 2;
  _CGContextRelease(uVar20);
  return param_1;
}



// ===== -[Texture2D calculateForQuickDrawing] @ 0xd7cd =====

/* Function Stack Size: 0x8 bytes */

void Texture2D::calculateForQuickDrawing(ID param_1,SEL param_2)

{
  undefined4 *puVar1;
  undefined4 *puVar2;
  uint in_fpscr;
  undefined8 in_d0;
  undefined4 in_s3;
  undefined8 uVar3;
  double dVar4;
  
  puVar1 = (undefined4 *)(_width + param_1);
  uVar3 = FixedToFP(CONCAT44((int)((ulonglong)in_d0 >> 0x20),*puVar1),0,1,0,0x20);
  uVar3 = FloatVectorMult(uVar3,CONCAT44(in_s3,*(undefined4 *)(_maxS + param_1)),2,0x20);
  puVar2 = (undefined4 *)(_height + param_1);
  uVar3 = FPToFixed(uVar3,0,1,3,0x20);
  *(int *)(_realWidth + param_1) = (int)uVar3;
  uVar3 = FixedToFP(CONCAT44((int)((ulonglong)uVar3 >> 0x20),*puVar2),0,1,0,0x20);
  uVar3 = FloatVectorMult(uVar3,CONCAT44(in_s3,*(undefined4 *)(_maxT + param_1)),2,0x20);
  uVar3 = FPToFixed(uVar3,0,1,3,0x20);
  *(int *)(_realHeight + param_1) = (int)uVar3;
  dVar4 = (double)VectorUnsignedToFloat(*puVar1,(byte)(in_fpscr >> 0x16) & 3);
  *(float *)(_invWidth + param_1) = (float)(1.0 / dVar4);
  dVar4 = (double)VectorUnsignedToFloat(*puVar2,(byte)(in_fpscr >> 0x16) & 3);
  *(float *)(param_1 + _invHeight) = (float)(1.0 / dVar4);
  return;
}



// ===== -[Texture2D setTexels:FromVertices:Count:] @ 0xd8a5 =====

/* Function Stack Size: 0x14 bytes */

void Texture2D::setTexels_FromVertices_Count_
               (ID param_1,SEL param_2,float *param_3,const_float__ param_4,int param_5)

{
  int iVar1;
  float *pfVar2;
  const_float__ pfVar3;
  const_float__ pfVar4;
  undefined4 *puVar5;
  undefined4 *puVar6;
  undefined8 uVar7;
  undefined8 uVar8;
  float fVar9;
  undefined8 in_d2;
  undefined4 in_s7;
  float fVar10;
  undefined8 uVar11;
  
  if (0 < (int)param_5) {
    uVar7 = 0x4f0000004f000000;
    pfVar4 = param_4 + 1;
    iVar1 = 0;
    pfVar3 = pfVar4;
    uVar8 = uVar7;
    do {
      fVar10 = *pfVar3;
      iVar1 = iVar1 + 2;
      fVar9 = pfVar3[-1];
      in_d2 = CONCAT44((int)((ulonglong)in_d2 >> 0x20),fVar9);
      pfVar3 = pfVar3 + 2;
      if (fVar10 < (float)uVar7) {
        uVar7 = CONCAT44((int)((ulonglong)uVar7 >> 0x20),fVar10);
      }
      if (fVar9 < (float)uVar8) {
        uVar8 = CONCAT44((int)((ulonglong)uVar8 >> 0x20),fVar9);
      }
    } while (iVar1 < (int)(param_5 * 2));
    if ((int)param_5 < 1) {
      return;
    }
    pfVar2 = param_3 + 1;
    puVar5 = (undefined4 *)(param_1 + _invHeight);
    puVar6 = (undefined4 *)(param_1 + _invWidth);
    iVar1 = 0;
    do {
      iVar1 = iVar1 + 2;
      uVar11 = FloatVectorSub(CONCAT44((int)((ulonglong)in_d2 >> 0x20),pfVar4[-1]),uVar8,2,0x20);
      uVar11 = FloatVectorMult(CONCAT44(in_s7,*puVar6),uVar11,2,0x20);
      pfVar2[-1] = (float)uVar11;
      fVar9 = *pfVar4;
      pfVar4 = pfVar4 + 2;
      uVar11 = FloatVectorSub(CONCAT44((int)((ulonglong)uVar11 >> 0x20),fVar9),uVar7,2,0x20);
      in_d2 = FloatVectorMult(CONCAT44(in_s7,*puVar5),uVar11,2,0x20);
      *pfVar2 = (float)in_d2;
      pfVar2 = pfVar2 + 2;
    } while (iVar1 < (int)(param_5 * 2));
  }
  return;
}



// ===== -[Texture2D setQuadsCapacity:] @ 0xd959 =====

/* Function Stack Size: 0xc bytes */

void Texture2D::setQuadsCapacity_(ID param_1,SEL param_2,int param_3)

{
  int iVar1;
  int iVar2;
  void *pvVar3;
  
  if (*(int *)(param_1 + quads) != 0) {
    FUN_0006462c(&cf_Assert,
                 "/Volumes/ZeptoBuildRaid1/buildAgent3/work/25f582fa7f34efce/libs/iframework/iframework/support/Texture2D.m"
                 ,0x20c,"-[Texture2D(Image) setQuadsCapacity:]");
  }
  iVar2 = quadsCount;
  iVar1 = quads;
  *(int *)(param_1 + quadsCount) = param_3;
  pvVar3 = _malloc(param_3 << 5);
  *(void **)(param_1 + iVar1) = pvVar3;
  pvVar3 = _malloc(*(int *)(param_1 + iVar2) << 4);
  *(void **)(param_1 + quadRects) = pvVar3;
  pvVar3 = _malloc(*(int *)(param_1 + iVar2) << 3);
  *(void **)(param_1 + quadOffsets) = pvVar3;
  return;
}



// ===== -[Texture2D setQuad:At:] @ 0xd9ed =====

/* Function Stack Size: 0x10 bytes */

void Texture2D::setQuad_At_(ID param_1,SEL param_2,Rectangle *param_3,int param_4)

{
  int iVar1;
  undefined8 *puVar2;
  int iVar3;
  undefined8 uVar4;
  undefined8 local_3c;
  undefined8 uStack_34;
  undefined8 local_2c;
  undefined8 uStack_24;
  
  if (((int)param_4 < 0) || (*(int *)(param_1 + quadsCount) <= (int)param_4)) {
    FUN_0006462c(&cf_Assert,
                 "/Volumes/ZeptoBuildRaid1/buildAgent3/work/25f582fa7f34efce/libs/iframework/iframework/support/Texture2D.m"
                 ,0x215,"-[Texture2D(Image) setQuad:At:]");
  }
  if (param_3 == (Rectangle *)0x0) {
    FUN_0006462c(&cf_Assert,
                 "/Volumes/ZeptoBuildRaid1/buildAgent3/work/25f582fa7f34efce/libs/iframework/iframework/support/Texture2D.m"
                 ,0x216,"-[Texture2D(Image) setQuad:At:]");
  }
  iVar3 = *(int *)(param_1 + quads);
  FUN_0009f1dc(&local_3c,param_1,param_3->field0_0x0,param_3->field1_0x4,param_3->field2_0x8,
               param_3->field3_0xc);
  iVar1 = quadRects;
  puVar2 = (undefined8 *)(iVar3 + param_4 * 0x20);
  puVar2[2] = local_2c;
  puVar2[3] = uStack_24;
  *puVar2 = local_3c;
  puVar2[1] = uStack_34;
  uVar4 = *(undefined8 *)&param_3->field2_0x8;
  puVar2 = (undefined8 *)(*(int *)(param_1 + iVar1) + param_4 * 0x10);
  *puVar2 = *(undefined8 *)param_3;
  puVar2[1] = uVar4;
  iVar1 = *(int *)(param_1 + quadOffsets);
  *(undefined4 *)(iVar1 + param_4 * 8) = 0;
  *(undefined4 *)(iVar1 + param_4 * 8 + 4) = 0;
  return;
}



// ===== -[Texture2D addToQuadOffsetsX:Y:] @ 0xdae5 =====

/* Function Stack Size: 0x10 bytes */

void Texture2D::addToQuadOffsetsX_Y_(ID param_1,SEL param_2,float param_3,float param_4)

{
  undefined4 *puVar1;
  int iVar2;
  undefined4 in_r2;
  int iVar3;
  undefined4 in_r3;
  undefined8 uVar4;
  longlong lVar5;
  
  lVar5 = (ulonglong)(uint)param_4 << 0x20;
  iVar2 = *(int *)(param_1 + quadsCount);
  if (iVar2 < 1) {
    return;
  }
  iVar3 = 0;
  puVar1 = (undefined4 *)(*(int *)(param_1 + quadOffsets) + 4);
  do {
    iVar3 = iVar3 + 1;
    uVar4 = FloatVectorAdd(CONCAT44((int)((ulonglong)lVar5 >> 0x20),puVar1[-1]),
                           CONCAT44(in_r2,in_r2),2);
    puVar1[-1] = (int)uVar4;
    lVar5 = FloatVectorAdd(CONCAT44((int)((ulonglong)uVar4 >> 0x20),*puVar1),CONCAT44(in_r3,in_r3),2
                          );
    *puVar1 = (int)lVar5;
    puVar1 = puVar1 + 2;
  } while (iVar3 < iVar2);
  return;
}



// ===== -[Texture2D initWithData:pixelFormat:pixelsWide:pixelsHigh:contentSize:] @ 0xcc9d =====

/* Function Stack Size: 0x20 bytes */

ID __thiscall
Texture2D::initWithData_pixelFormat_pixelsWide_pixelsHigh_contentSize_
          (Texture2D *this,ID param_1,SEL param_2,const_void__ param_3,int param_4,
          unsigned_int param_5,unsigned_int param_6,CGSize param_7)

{
  ID self;
  int iVar1;
  void *pvVar2;
  size_t sVar3;
  float fVar4;
  undefined8 uVar5;
  undefined8 uVar6;
  float in_stack_0000000c;
  Texture2D *local_28;
  undefined *local_24;
  
  local_24 = PTR_Texture2D_003888e8;
  local_28 = this;
  self = NSObject::init((ID)&local_28,PTR_s_init_00382150,param_7.field0_0x0);
  iVar1 = _size;
  if (self != 0) {
    uVar6 = FixedToFP(CONCAT44(param_4,param_4),0,1,0,0x20);
    *(unsigned_int *)(self + _size) = param_6;
    *(float *)(self + iVar1 + 4) = in_stack_0000000c;
    *(int *)(self + _width) = param_4;
    *(unsigned_int *)(self + _height) = param_5;
    *(const_void__ *)(self + _format) = param_3;
    uVar5 = FixedToFP(CONCAT44(param_5,param_5),0,1,0,0x20);
    *(float *)(_maxS + self) = (float)param_6 / (float)uVar6;
    fVar4 = in_stack_0000000c / (float)uVar5;
    *(float *)(_maxT + self) = fVar4;
    *(undefined1 *)(self + _hasPremultipliedAlpha) = 0;
    *(undefined4 *)(self + quadsCount) = 0;
    *(undefined4 *)(self + _name) = 0xffffffff;
    if (&DAT_00000004 < param_3) {
      FUN_0006462c(fVar4,&cf_Assert,
                   "/Volumes/ZeptoBuildRaid1/buildAgent3/work/25f582fa7f34efce/libs/iframework/iframework/support/Texture2D.m"
                   ,0xcc,"-[Texture2D initWithData:pixelFormat:pixelsWide:pixelsHigh:contentSize:]")
      ;
      iVar1 = 0;
    }
    else {
      iVar1 = *(int *)(&DAT_00315f00 + (int)param_3 * 4);
    }
    sVar3 = param_5 * param_4 * iVar1;
    pvVar2 = _malloc(sVar3);
    *(void **)(self + _data) = pvVar2;
    _memcpy(pvVar2,param_2,sVar3);
    NSObject::calculateForQuickDrawing(self,PTR_s_calculateForQuickDrawing_00382388);
    NSObject::generateGLTexture(self,PTR_s_generateGLTexture_0038238c);
  }
  return self;
}



// ===== -[Texture2D generateGLTexture] @ 0xce29 =====

/* Function Stack Size: 0x8 bytes */

void Texture2D::generateGLTexture(ID param_1,SEL param_2)

{
  int iVar1;
  int iVar2;
  dispatch_queue_t pdVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  undefined *puVar7;
  undefined4 local_18;
  
  iVar1 = _name;
  if (*(int *)(param_1 + _name) != -1) {
    return;
  }
  pdVar3 = _dispatch_get_current_queue();
  iVar2 = _data;
  if (*(int *)(param_1 + _data) == 0) {
    return;
  }
  if (pdVar3 != (dispatch_queue_t)PTR___dispatch_main_q_0032099c) {
    return;
  }
  _glGenTextures(1,param_1 + iVar1);
  _glGetIntegerv(&DAT_00008069,&local_18);
  _glBindTexture(0xde1,*(undefined4 *)(param_1 + iVar1));
  applyTexParameters((ID)PTR_Texture2D_00387edc,PTR_s_applyTexParameters_00382390);
  iVar1 = _width;
  if (((*(uint *)(param_1 + _width) - 1 & *(uint *)(param_1 + _width)) != 0) ||
     ((*(uint *)(param_1 + _height) - 1 & *(uint *)(param_1 + _height)) != 0)) {
    _glPixelStorei(0xcf5,1);
  }
  switch(*(undefined4 *)(param_1 + _format)) {
  case 0:
    puVar7 = (undefined *)0x1401;
    uVar6 = *(undefined4 *)(param_1 + iVar1);
    uVar5 = *(undefined4 *)(param_1 + iVar2);
    uVar4 = *(undefined4 *)(param_1 + _height);
    break;
  case 1:
    _glTexImage2D(0xde1,0,0x1907,*(undefined4 *)(param_1 + iVar1),*(undefined4 *)(param_1 + _height)
                  ,0,0x1907,&DAT_00008363,*(undefined4 *)(param_1 + iVar2));
    goto LAB_0000cff0;
  case 2:
    puVar7 = &DAT_00008033;
    uVar6 = *(undefined4 *)(param_1 + iVar1);
    uVar5 = *(undefined4 *)(param_1 + iVar2);
    uVar4 = *(undefined4 *)(param_1 + _height);
    break;
  case 3:
    puVar7 = &DAT_00008034;
    uVar6 = *(undefined4 *)(param_1 + iVar1);
    uVar5 = *(undefined4 *)(param_1 + iVar2);
    uVar4 = *(undefined4 *)(param_1 + _height);
    break;
  case 4:
    _glTexImage2D(0xde1,0,0x1906,*(undefined4 *)(param_1 + iVar1),*(undefined4 *)(param_1 + _height)
                  ,0,0x1906,0x1401,*(undefined4 *)(param_1 + iVar2));
    goto LAB_0000cff0;
  default:
    NSException::raise_format_
              ((ID)PTR__OBJC_CLASS___NSException_00387f28,PTR_s_raise_format__00382394,
               *(undefined4 *)PTR__NSInternalInconsistencyException_00320998,&cf___);
    goto LAB_0000cff0;
  }
  _glTexImage2D(0xde1,0,0x1908,uVar6,uVar4,0,0x1908,puVar7,uVar5);
LAB_0000cff0:
  _glBindTexture(0xde1,local_18);
  _free(*(void **)(param_1 + iVar2));
  *(undefined4 *)(param_1 + iVar2) = 0;
  return;
}



// ===== -[Texture2D dealloc] @ 0xd009 =====

/* Function Stack Size: 0x8 bytes */

void Texture2D::dealloc(ID param_1,SEL param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  ID local_20;
  undefined *local_1c;
  
  if (*(int *)(param_1 + _name) != -1) {
    _glDeleteTextures(1,param_1 + _name);
  }
  iVar2 = quadRects;
  iVar1 = quads;
  if (*(int *)(param_1 + quads) != 0) {
    if (*(int *)(param_1 + quadRects) == 0) {
      FUN_0006462c(&cf_Assert,
                   "/Volumes/ZeptoBuildRaid1/buildAgent3/work/25f582fa7f34efce/libs/iframework/iframework/support/Texture2D.m"
                   ,0x10f,"-[Texture2D dealloc]");
    }
    iVar3 = quadOffsets;
    if (*(int *)(param_1 + quadOffsets) == 0) {
      FUN_0006462c(&cf_Assert,
                   "/Volumes/ZeptoBuildRaid1/buildAgent3/work/25f582fa7f34efce/libs/iframework/iframework/support/Texture2D.m"
                   ,0x110,"-[Texture2D dealloc]");
    }
    _free(*(void **)(param_1 + iVar1));
    _free(*(void **)(param_1 + iVar2));
    _free(*(void **)(param_1 + iVar3));
  }
  if (*(void **)(param_1 + _data) != (void *)0x0) {
    _free(*(void **)(param_1 + _data));
  }
  local_1c = PTR_Texture2D_003888e8;
  local_20 = param_1;
  NSObject::dealloc((ID)&local_20,PTR_s_dealloc_00382188);
  return;
}



// ===== -[Texture2D getName] @ 0xd109 =====

/* Function Stack Size: 0x8 bytes */

unsigned_int Texture2D::getName(ID param_1,SEL param_2)

{
  if (*(unsigned_int *)(param_1 + _name) == 0xffffffff) {
    generateGLTexture(param_1,PTR_s_generateGLTexture_0038238c);
    return *(unsigned_int *)(param_1 + _name);
  }
  return *(unsigned_int *)(param_1 + _name);
}



// ===== -[Texture2D description] @ 0xd13d =====

/* Function Stack Size: 0x8 bytes */

ID Texture2D::description(ID param_1,SEL param_2)

{
  undefined *self;
  ID IVar1;
  
  self = PTR__OBJC_CLASS___NSString_00387f00;
  IVar1 = _objc_msgSend(param_1,PTR_s_class_00382398);
  IVar1 = NSString::stringWithFormat_
                    ((ID)self,PTR_s_stringWithFormat__003822e8,
                     &cf_<____p_Name__i_Dimensions__ix_i_Coordinates_(__2f,__2f)>,IVar1,param_1,
                     *(undefined4 *)(param_1 + _name),*(undefined4 *)(param_1 + _width),
                     *(undefined4 *)(param_1 + _height),(double)*(float *)(_maxS + param_1),
                     (double)*(float *)(_maxT + param_1));
  return IVar1;
}



// ===== -[Texture2D inMemorySize] @ 0xd1f5 =====

/* Function Stack Size: 0x8 bytes */

int Texture2D::inMemorySize(ID param_1,SEL param_2)

{
  int iVar1;
  unsigned_int uVar2;
  unsigned_int uVar3;
  int iVar4;
  
  iVar1 = pixelFormat(param_1,PTR_s_pixelFormat_0038239c);
  if (iVar1 < 5) {
    iVar4 = *(int *)(&DAT_00315f00 + iVar1 * 4);
  }
  else {
    iVar4 = 1;
  }
  uVar2 = width(param_1,PTR_s_width_003823a0);
  uVar3 = height(param_1,PTR_s_height_003823a4);
  return uVar2 * iVar4 * uVar3;
}



// ===== -[Texture2D contentSize] @ 0xd24d =====

/* Function Stack Size: 0x8 bytes */

CGSize Texture2D::contentSize(ID param_1,SEL param_2)

{
  undefined4 uVar1;
  CGSize in_d0;
  
  uVar1 = *(undefined4 *)(param_2 + _size + 4);
  *(undefined4 *)param_1 = *(undefined4 *)(param_2 + _size);
  *(undefined4 *)(param_1 + 4) = uVar1;
  return in_d0;
}



// ===== -[Texture2D pixelFormat] @ 0xd269 =====

/* Function Stack Size: 0x8 bytes */

int Texture2D::pixelFormat(ID param_1,SEL param_2)

{
  return *(int *)(param_1 + _format);
}



// ===== -[Texture2D width] @ 0xd279 =====

/* Function Stack Size: 0x8 bytes */

unsigned_int Texture2D::width(ID param_1,SEL param_2)

{
  return *(unsigned_int *)(param_1 + _width);
}



// ===== -[Texture2D height] @ 0xd289 =====

/* Function Stack Size: 0x8 bytes */

unsigned_int Texture2D::height(ID param_1,SEL param_2)

{
  return *(unsigned_int *)(param_1 + _height);
}



// ===== -[Texture2D realWidth] @ 0xd299 =====

/* Function Stack Size: 0x8 bytes */

unsigned_int Texture2D::realWidth(ID param_1,SEL param_2)

{
  return *(unsigned_int *)(param_1 + _realWidth);
}



// ===== -[Texture2D realHeight] @ 0xd2a9 =====

/* Function Stack Size: 0x8 bytes */

unsigned_int Texture2D::realHeight(ID param_1,SEL param_2)

{
  return *(unsigned_int *)(param_1 + _realHeight);
}



// ===== -[Texture2D name] @ 0xd2b9 =====

/* Function Stack Size: 0x8 bytes */

unsigned_int Texture2D::name(ID param_1,SEL param_2)

{
  return *(unsigned_int *)(param_1 + _name);
}



// ===== -[Texture2D maxS] @ 0xd2c9 =====

/* Function Stack Size: 0x8 bytes */

float Texture2D::maxS(ID param_1,SEL param_2)

{
  float in_s0;
  
  return in_s0;
}



// ===== -[Texture2D maxT] @ 0xd2d9 =====

/* Function Stack Size: 0x8 bytes */

float Texture2D::maxT(ID param_1,SEL param_2)

{
  float in_s0;
  
  return in_s0;
}



// ===== -[Texture2D hasPremultipliedAlpha] @ 0xd2e9 =====

/* Function Stack Size: 0x8 bytes */

char Texture2D::hasPremultipliedAlpha(ID param_1,SEL param_2)

{
  return *(char *)(param_1 + _hasPremultipliedAlpha);
}



