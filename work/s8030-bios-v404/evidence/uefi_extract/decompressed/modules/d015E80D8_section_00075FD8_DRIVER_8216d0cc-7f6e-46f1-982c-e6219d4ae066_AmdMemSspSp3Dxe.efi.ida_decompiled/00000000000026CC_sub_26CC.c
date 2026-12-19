unsigned __int64 __fastcall sub_26CC(_BYTE *a1)
{
  unsigned __int64 result; // rax

  result = 0;
  if ( a1 != nullptr && *a1 != 0 )
  {
    while ( result < 0x5F5E100 )
    {
      if ( a1[++result] == 0 )
        return result;
    }
    return 100000001;
  }
  return result;
}
