__int64 __fastcall sub_272C(__int64 a1, __int64 a2)
{
  __int64 v2; // rax
  __int64 v3; // rcx
  __int64 v5; // [rsp+40h] [rbp+18h] BYREF

  v2 = (*(__int64 (__fastcall **)(__int64, __int64, __int64 *))(qword_3B48 + 64))(4, a2, &v5);
  v3 = v5;
  if ( v2 < 0 )
    return 0;
  return v3;
}
