__int64 __fastcall sub_5078(__int64 a1, __int64 a2, __int64 a3, __int64 a4)
{
  unsigned int v4; // eax
  __int64 v5; // rdx
  __int64 v6; // r8
  __int64 v8; // rax
  unsigned int v9; // r10d
  __int64 v10; // rdx
  __int64 v11; // r8
  unsigned int v12; // eax
  __int64 v13; // r11

  if ( *(_BYTE *)qword_A2C8 != 0 )
  {
    v8 = sub_51A4(a1, a3);
    v12 = sub_51D4(v9, v10, v11, v8);
    return sub_537C(3, v12, v13);
  }
  else
  {
    v4 = sub_51D4(a1, a2, a3, a4);
    return (*(__int64 (__fastcall **)(__int64, __int64, _QWORD, __int64, __int64, __int64))qword_A2B8)(
             qword_A2B8,
             2,
             v4,
             v5,
             1,
             v6) != 0
         ? 7
         : 0;
  }
}
