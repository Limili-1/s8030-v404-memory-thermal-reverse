char *__fastcall sub_54BC(__int64 a1)
{
  char *result; // rax
  __int64 v2; // rax
  char *v3; // rbx
  __int64 v4; // rax
  __int64 v5; // rax
  __int64 v6; // rcx
  __int64 v7; // rax
  void (__fastcall **v8)(_QWORD, char *, __int64 *); // [rsp+30h] [rbp+8h] BYREF
  __int64 v9; // [rsp+40h] [rbp+18h] BYREF

  if ( a1 != 0 )
    (*(void (**)(void))(qword_A2A0 + 112))();
  sub_4E28(0x4000000000000LL, aAmds3saveclose);
  if ( *(_QWORD *)(qword_A2C8 + 8) == 0 )
    return (char *)sub_4E28(0x4000000000000LL, aMamds3libpriva);
  result = (char *)sub_5328();
  if ( (_DWORD)result == 0 )
  {
    *(_WORD *)(*(_QWORD *)(qword_A2C8 + 8) + *(_QWORD *)(*(_QWORD *)(qword_A2C8 + 8) + 40LL)) = -1;
    v2 = sub_4958();
    result = (char *)(*(__int64 (__fastcall **)(__int64))(v2 + 32))(623);
    v3 = result;
    if ( result != nullptr )
    {
      sub_300(result, 0x28u);
      v4 = qword_A2C8;
      *(_QWORD *)v3 = qword_7200;
      *((_QWORD *)v3 + 1) = qword_7208;
      *((_QWORD *)v3 + 2) = 16;
      *((_QWORD *)v3 + 4) = v4;
      v5 = qword_A2A0;
      *((_DWORD *)v3 + 6) = 1;
      v8 = nullptr;
      (*(void (__fastcall **)(void *, _QWORD, _QWORD))(v5 + 320))(&unk_7120, 0, &v8);
      if ( v8 != nullptr )
      {
        v9 = 40;
        (*v8)(v8, v3, &v9);
        v6 = qword_A2C8;
        v7 = qword_A2A0;
        *(_BYTE *)(qword_A2C8 + 1) = 1;
        return (char *)(*(__int64 (__fastcall **)(_QWORD))(v7 + 72))(*(_QWORD *)(v6 + 8));
      }
      else
      {
        return (char *)sub_4E28(0x4000000000000LL, aAmds3savelibLo);
      }
    }
  }
  return result;
}
