__int64 __fastcall sub_4BE8(__int64 a1, unsigned int a2, unsigned __int8 a3, unsigned __int8 a4)
{
  unsigned int v4; // edi
  int v5; // ebp
  __int64 v6; // rbx
  __int64 result; // rax

  if ( a2 != 0 )
  {
    v4 = 0;
    v5 = a3;
    v6 = 0;
    do
    {
      switch ( v5 )
      {
        case 1:
          sub_4E28(0x100000, "%02x ", *(unsigned __int8 *)(v6 + a1));
          v6 = (unsigned int)(v6 + 1);
          break;
        case 2:
          sub_4E28(0x100000, "%04x ", *(unsigned __int16 *)(v6 + a1));
          v6 = (unsigned int)(v6 + 2);
          break;
        case 3:
          sub_4E28(0x100000, "%08x ", *(_DWORD *)(v6 + a1));
          v6 = (unsigned int)(v6 + 4);
          break;
        case 4:
          sub_4E28(0x100000, a08x08, *(unsigned int *)(v6 + a1), *(unsigned int *)(v6 + a1 + 4));
          v6 = (unsigned int)(v6 + 8);
          break;
        default:
          return sub_4E28(0x100000, aErrorIncorrect);
      }
      ++v4;
      result = a4;
      if ( v4 >= a4 )
      {
        result = sub_4E28(0x100000, asc_8F4C);
        v4 = 0;
      }
    }
    while ( (unsigned int)v6 < a2 );
  }
  return result;
}
