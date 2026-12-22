// Cut the Rope 2.6 (iOS) -[ BindableGameObject ] decompiled by Ghidra

// ===== -[BindableGameObject dealloc] @ 0x92de5 =====

/* Function Stack Size: 0x8 bytes */

void BindableGameObject::dealloc(ID param_1,SEL param_2)

{
  ID local_14;
  undefined *local_10;
  
  _objc_msgSend(*(ID *)(param_1 + matPoint),PTR_s_release_00382168);
  local_10 = PTR_BindableGameObject_00388a40;
  local_14 = param_1;
  GameObject::dealloc((ID)&local_14,PTR_s_dealloc_00382188);
  return;
}



// ===== -[BindableGameObject init] @ 0x92e31 =====

/* Function Stack Size: 0x8 bytes */

ID BindableGameObject::init(ID param_1,SEL param_2)

{
  ID IVar1;
  ID local_10;
  undefined *local_c;
  
  local_c = PTR_BindableGameObject_00388a40;
  local_10 = param_1;
  IVar1 = BaseElement::init((ID)&local_10,PTR_s_init_00382150);
  if (IVar1 != 0) {
    *(undefined4 *)(IVar1 + matPoint) = 0;
    *(undefined4 *)(IVar1 + candyNumber) = 0xffffffff;
    *(undefined4 *)(IVar1 + lastRotateDelta) = 0;
    *(undefined1 *)(IVar1 + isHandledRotation) = 0;
    *(undefined4 *)(IVar1 + targetSock) = 0;
    *(undefined4 *)(IVar1 + savedSockSpeed) = 0;
  }
  return IVar1;
}



// ===== -[BindableGameObject setBubble:] @ 0x92ebd =====

/* Function Stack Size: 0xc bytes */

void BindableGameObject::setBubble_(ID param_1,SEL param_2,ID param_3)

{
  if (*(int *)(param_1 + _bubble) != 0) {
    BaseElement::removeChild_
              (param_1,PTR_s_removeChild__00382294,
               *(ID *)(*(int *)(param_1 + _bubble) + *(int *)PTR_animation_00320afc));
  }
  *(ID *)(param_1 + _bubble) = param_3;
  if (param_3 == 0) {
    return;
  }
                    /* WARNING: Could not recover jumptable at 0x00287632. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((int)&DAT_00287634 + DAT_00287634))
            (param_1,PTR_s_addChild__00382194,
             *(undefined4 *)(param_3 + *(int *)PTR_animation_00320afc));
  return;
}



// ===== -[BindableGameObject bubble] @ 0x92f29 =====

/* Function Stack Size: 0x8 bytes */

ID BindableGameObject::bubble(ID param_1,SEL param_2)

{
  return *(ID *)(param_1 + _bubble);
}



