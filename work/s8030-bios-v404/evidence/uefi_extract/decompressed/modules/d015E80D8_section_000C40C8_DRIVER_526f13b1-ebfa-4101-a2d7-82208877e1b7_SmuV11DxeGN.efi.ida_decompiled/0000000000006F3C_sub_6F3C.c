__int64 __fastcall sub_6F3C(__int64 a1)
{
  __int64 v1; // rax
  __int64 v2; // rcx
  __int64 v4; // [rsp+38h] [rbp+10h] BYREF

  v1 = (*(__int64 (__fastcall **)(__int64, __int64, __int64 *))(qword_A2A0 + 64))(4, a1, &v4);
  v2 = v4;
  if ( v1 < 0 )
    return 0;
  return v2;
}
