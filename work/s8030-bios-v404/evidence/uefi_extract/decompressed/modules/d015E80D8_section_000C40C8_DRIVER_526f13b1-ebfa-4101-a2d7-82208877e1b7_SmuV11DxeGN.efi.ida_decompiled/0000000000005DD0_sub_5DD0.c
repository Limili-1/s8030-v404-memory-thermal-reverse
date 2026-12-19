__int64 __fastcall sub_5DD0(char *a1, __int64 a2)
{
  __int64 result; // rax
  __int64 v3; // [rsp+28h] [rbp-10h]

  while ( 1 )
  {
    v3 = a2;
    result = --a2;
    if ( v3 == 0 )
      break;
    if ( *a1 == 10 )
      sub_5C80(13);
    sub_5C80(*a1++);
  }
  return result;
}
