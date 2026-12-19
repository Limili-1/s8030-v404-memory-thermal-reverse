unsigned __int64 sub_5FF0()
{
  unsigned __int64 result; // rax
  unsigned __int64 v1; // [rsp+20h] [rbp-18h]

  result = (unsigned __int8)sub_5ED0();
  if ( (_BYTE)result != 0 )
  {
    result = sub_5F60();
    if ( (_BYTE)result == 0 )
    {
      sub_6F1C(3221295114LL, 1);
      sub_410(0x99CCu);
      sub_450(0x2000420u);
      v1 = sub_480();
      return sub_430(v1 | 8);
    }
  }
  return result;
}
