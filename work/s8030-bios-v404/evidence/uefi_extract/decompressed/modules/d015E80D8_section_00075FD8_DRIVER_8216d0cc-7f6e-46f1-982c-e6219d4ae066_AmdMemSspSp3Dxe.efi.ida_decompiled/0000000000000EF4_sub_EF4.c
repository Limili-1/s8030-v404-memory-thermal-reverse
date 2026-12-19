_BYTE *__fastcall sub_EF4(_BYTE *a1, unsigned __int64 a2, __int64 a3, __int16 a4, __int64 a5)
{
  __int64 i; // r10

  for ( i = 0; i < a3; ++i )
  {
    if ( (unsigned __int64)a1 >= a2 )
      break;
    *a1 = a4;
    if ( a5 != 1 )
      a1[1] = HIBYTE(a4);
    a1 += a5;
  }
  return a1;
}
