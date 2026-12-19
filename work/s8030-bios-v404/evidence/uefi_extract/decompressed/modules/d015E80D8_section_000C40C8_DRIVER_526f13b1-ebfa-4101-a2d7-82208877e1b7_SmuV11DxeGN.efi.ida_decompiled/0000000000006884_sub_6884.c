__int64 __fastcall sub_6884(__int64 a1, __int64 a2, __int64 a3)
{
  char v3; // cl
  unsigned int v6; // ebx
  __int64 (__fastcall **v7)(__int64, __int64, __int64); // rdi
  int v8; // eax
  unsigned int v9; // eax
  __int64 v10; // rax
  _QWORD v12[5]; // [rsp+20h] [rbp-28h] BYREF
  __int64 (__fastcall **v13)(__int64, _QWORD *, __int64); // [rsp+68h] [rbp+20h] BYREF

  v3 = 0;
  v6 = 4;
  if ( dword_7660 != 1396984100 || dword_7664 != 1 )
    goto LABEL_11;
  v7 = (__int64 (__fastcall **)(__int64, __int64, __int64))off_7680;
  v8 = *(_DWORD *)off_7680;
  if ( *(_DWORD *)off_7680 == -1 )
    goto LABEL_9;
  do
  {
    if ( v8 == -1342177262 )
    {
      sub_4E28(0x20000000000000LL, "IdsHookFunc HookId %x\n", -1342177262);
      v9 = v7[1](2952790034LL, a2, a3);
      v3 = 1;
      if ( v9 != 0 )
        v6 = v9;
    }
    v7 += 2;
    v8 = *(_DWORD *)v7;
  }
  while ( *(_DWORD *)v7 != -1 );
  if ( v3 == 0 )
LABEL_9:
    v6 = 1;
  if ( v6 == 1 )
  {
LABEL_11:
    v12[0] = a2;
    v12[1] = a3;
    v10 = (*(__int64 (__fastcall **)(void *, _QWORD, _QWORD))(qword_A2A0 + 320))(&unk_72A0, 0, &v13);
    if ( v10 >= 0 )
      v10 = (*v13)(qword_A2A0, v12, 2952790034LL);
    v6 = 0;
    if ( v10 < 0 )
      return 4;
  }
  return v6;
}
