__int64 __fastcall sub_6FF4(__int64 a1, __int64 a2)
{
  unsigned int v2; // ebx
  __int64 v3; // rax
  _QWORD v5[2]; // [rsp+20h] [rbp-28h] BYREF
  _QWORD v6[3]; // [rsp+30h] [rbp-18h] BYREF
  __int64 (__fastcall **v7)(__int64, _QWORD *, __int64); // [rsp+50h] [rbp+8h] BYREF

  v5[0] = a1;
  v6[1] = v5;
  v5[1] = a2;
  v2 = 0;
  v6[0] = 0;
  v3 = (*(__int64 (__fastcall **)(void *, _QWORD, _QWORD))(qword_A2A0 + 320))(&unk_72A0, 0, &v7);
  if ( v3 >= 0 )
    v3 = (*v7)(qword_A2A0, v6, 4294967294LL);
  if ( v3 < 0 )
    return 4;
  return v2;
}
