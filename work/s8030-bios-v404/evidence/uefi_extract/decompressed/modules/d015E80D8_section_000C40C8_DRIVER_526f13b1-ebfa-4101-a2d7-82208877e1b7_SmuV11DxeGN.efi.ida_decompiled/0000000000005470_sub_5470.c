__int64 __fastcall sub_5470(__int64 a1)
{
  __int64 result; // rax
  char v3; // [rsp+40h] [rbp+18h] BYREF

  result = (*(__int64 (__fastcall **)(void *, _QWORD, char *))(qword_A2A0 + 320))(&unk_7160, 0, &v3);
  if ( result >= 0 )
  {
    if ( a1 != 0 )
      (*(void (__fastcall **)(__int64))(qword_A2A0 + 112))(a1);
    result = qword_A2C8;
    *(_BYTE *)qword_A2C8 = 1;
  }
  return result;
}
