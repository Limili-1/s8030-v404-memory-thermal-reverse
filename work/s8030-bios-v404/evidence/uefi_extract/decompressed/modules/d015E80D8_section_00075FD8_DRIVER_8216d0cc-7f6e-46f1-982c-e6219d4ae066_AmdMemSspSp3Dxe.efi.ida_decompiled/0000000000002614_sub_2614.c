__int64 __fastcall sub_2614(__int64 a1)
{
  __int64 v3; // rax
  __int64 v4; // rbx
  __int64 v5; // [rsp+38h] [rbp+10h] BYREF
  __int64 v6; // [rsp+40h] [rbp+18h] BYREF

  v6 = 0;
  if ( (*(__int64 (__fastcall **)(__int64, __int64, __int64 *, __int64 *))(qword_3B50 + 24))(qword_3B50, a1, &v5, &v6) != 0x8000000000000005uLL )
    return 0;
  v3 = sub_275C(v6);
  v4 = v3;
  if ( v3 == 0 )
    return 0;
  if ( (*(__int64 (__fastcall **)(__int64, __int64, __int64, __int64 *))(qword_3B50 + 24))(qword_3B50, a1, v3, &v6) < 0 )
  {
    (*(void (__fastcall **)(__int64))(qword_3B48 + 72))(v4);
    return 0;
  }
  return v4;
}
