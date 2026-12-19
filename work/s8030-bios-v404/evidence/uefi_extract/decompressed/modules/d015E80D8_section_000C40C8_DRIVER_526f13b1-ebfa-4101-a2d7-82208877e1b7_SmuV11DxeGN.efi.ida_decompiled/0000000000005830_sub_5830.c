__int64 __fastcall sub_5830(_QWORD *a1, __int64 a2)
{
  while ( 1 )
  {
    if ( *(_WORD *)a2 == 0xFFFF )
    {
      a2 = 0;
    }
    else if ( *(_WORD *)a2 != 4 )
    {
      goto LABEL_3;
    }
    if ( a2 == 0 || *a1 == *(_QWORD *)(a2 + 8) && a1[1] == *(_QWORD *)(a2 + 16) )
      return a2;
LABEL_3:
    a2 += *(unsigned __int16 *)(a2 + 2);
  }
}
