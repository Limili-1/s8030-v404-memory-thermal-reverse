char __fastcall sub_5C80(char a1)
{
  _WORD v2[2]; // [rsp+20h] [rbp-28h] BYREF
  int v3; // [rsp+24h] [rbp-24h]
  int v4; // [rsp+28h] [rbp-20h]
  __int64 v5; // [rsp+30h] [rbp-18h]
  __int64 v6; // [rsp+38h] [rbp-10h]
  unsigned __int16 v7; // [rsp+50h] [rbp+8h] BYREF

  LOBYTE(v7) = a1;
  v3 = 2000;
  do
  {
    if ( (unsigned __int64)qword_7A70 <= 0xFFFF )
    {
      v6 = qword_7A70 + 5;
      sub_4E78(1, qword_7A70 + 5, v2);
    }
    else
    {
      v5 = qword_7A70 + 20;
      sub_4ED8(1, (_WORD *)(qword_7A70 + 20), v2);
    }
    v4 = 0;
    --v3;
  }
  while ( (v2[0] & 0x20) == 0 && v3 != 0 );
  if ( v3 == 0 )
    return 0;
  if ( (unsigned __int64)qword_7A70 <= 0xFFFF )
    sub_4EA8(1, qword_7A70, &v7);
  else
    sub_4F0C(1, (_WORD *)qword_7A70, &v7);
  return 1;
}
