__int64 __fastcall sub_1F9C(_QWORD *a1, __int64 a2)
{
  unsigned __int64 v3; // rdx
  __int64 v5; // rcx
  __int64 result; // rax

  v3 = a1[1];
  if ( a2 + a1[2] > v3 )
  {
    *a1 = sub_2788(a1, v3, v3 + a2 + 512, *a1);
    a1[1] += a2 + 512;
  }
  v5 = a1[2];
  result = v5 + *a1;
  a1[2] = a2 + v5;
  return result;
}
