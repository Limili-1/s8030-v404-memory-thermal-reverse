EFI_STATUS ModuleEntryPoint(EFI_HANDLE ImageHandle, EFI_SYSTEM_TABLE *SystemTable)
{
  signed __int64 v2; // rbx
  _BYTE v4[24]; // [rsp+30h] [rbp-18h] BYREF
  __int64 v5; // [rsp+60h] [rbp+18h]
  char v6; // [rsp+68h] [rbp+20h] BYREF

  sub_418(ImageHandle, SystemTable);
  sub_5F8();
  v2 = (*(__int64 (__fastcall **)(void *, _QWORD, char *))(qword_3B48 + 320))(&unk_2FD0, 0, &v6);
  if ( v2 < 0 )
  {
    (*(void (__fastcall **)(__int64, __int64, __int64 (__fastcall *)(_QWORD, _QWORD)))(qword_3B48 + 368))(
      512,
      16,
      sub_C40);
    return (*(__int64 (__fastcall **)(void *, __int64, _BYTE *))(qword_3B48 + 168))(&unk_2FD0, v5, v4);
  }
  else
  {
    sub_C40(0, 0);
  }
  return v2;
}
