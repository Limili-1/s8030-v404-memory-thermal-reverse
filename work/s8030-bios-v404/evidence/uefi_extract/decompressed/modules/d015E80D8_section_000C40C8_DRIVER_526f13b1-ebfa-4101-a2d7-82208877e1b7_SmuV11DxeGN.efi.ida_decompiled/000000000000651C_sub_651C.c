__int64 __fastcall sub_651C(__int64 a1, __int64 (__fastcall *a2)(_DWORD *, __int64, _DWORD *), __int64 a3, _DWORD *a4)
{
  __int64 result; // rax
  _DWORD *v8; // rbx
  _UNKNOWN *retaddr; // [rsp+28h] [rbp+0h] BYREF

  result = (__int64)&retaddr;
  v8 = a4;
  if ( (*a4 & 0x800000) != 0 )
  {
    do
    {
LABEL_4:
      result = v8 != nullptr && (*v8 & 0x10000000) != 0;
      if ( (_DWORD)result != 0 && (*v8 & 0x800000) != 0 )
        result = a2(v8, a3, a4);
      if ( v8 == nullptr )
        break;
      if ( (*v8 & 0x20000000) != 0 )
        break;
      result = *((unsigned __int16 *)v8 + 3);
      v8 = (_DWORD *)((char *)v8 + result);
    }
    while ( v8 != nullptr );
  }
  else
  {
    while ( *((_WORD *)v8 + 4) != 0 )
    {
      result = *((unsigned __int16 *)v8 + 4);
      v8 = (_DWORD *)((char *)v8 + result);
      if ( (*v8 & 0x800000) != 0 )
        goto LABEL_4;
    }
  }
  return result;
}
