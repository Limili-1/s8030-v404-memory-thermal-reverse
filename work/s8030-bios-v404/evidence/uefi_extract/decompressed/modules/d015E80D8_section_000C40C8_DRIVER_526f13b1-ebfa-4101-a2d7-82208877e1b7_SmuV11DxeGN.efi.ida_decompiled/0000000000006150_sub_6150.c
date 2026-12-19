__int64 __fastcall sub_6150(unsigned __int16 *a1, __int64 a2)
{
  __int64 result; // rax
  __int64 v3[3]; // [rsp+20h] [rbp-18h] BYREF

  result = (unsigned __int8)sub_5ED0();
  if ( (_BYTE)result != 0 )
  {
    if ( sub_5E40(v3) != 0 )
    {
      result = *(unsigned __int8 *)(v3[0] + 10);
      if ( (_DWORD)result == 1 )
      {
        if ( *(_BYTE *)(v3[0] + 18) == 1 )
          return sub_6050(a1, a2, v3[0]);
        else
          return sub_70C0(3233782220LL, (unsigned int)a1, (unsigned int)a2);
      }
    }
    else
    {
      return sub_70C0(3233782220LL, (unsigned int)a1, (unsigned int)a2);
    }
  }
  return result;
}
