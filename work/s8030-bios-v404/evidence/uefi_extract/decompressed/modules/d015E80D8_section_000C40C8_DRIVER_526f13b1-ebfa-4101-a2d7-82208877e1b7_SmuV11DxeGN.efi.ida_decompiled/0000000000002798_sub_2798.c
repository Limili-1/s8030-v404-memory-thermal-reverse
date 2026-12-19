__int64 __fastcall sub_2798(_QWORD *a1)
{
  __int64 result; // rax
  __int64 v3; // rax
  __int64 v4; // r9
  __int64 v5; // [rsp+38h] [rbp+10h] BYREF

  result = sub_4FB0(&unk_7250, &v5);
  if ( result >= 0 )
  {
    v3 = sub_5830(&unk_7230, v5);
    if ( v3 != 0 )
    {
      *a1 = v3 + 24;
      return v4;
    }
    else
    {
      return 0x800000000000000EuLL;
    }
  }
  return result;
}
