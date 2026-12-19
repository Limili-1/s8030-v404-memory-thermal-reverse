__int64 __fastcall sub_50F0(__int64 a1, __int64 a2, __int64 a3, __int64 a4)
{
  unsigned int v6; // eax
  __int64 v7; // rdx
  __int64 v8; // r9
  unsigned int v10; // r11d
  __int64 v11; // rax
  unsigned int v12; // r11d
  __int64 v13; // rdx
  __int64 v14; // r8
  unsigned int v15; // eax
  __int16 v16; // r11

  if ( *(_BYTE *)qword_A2C8 != 0 )
  {
    sub_51A4(3, a4);
    v11 = sub_51A4(v10, a3);
    v15 = sub_51D4(v12, v13, v14, v11);
    return sub_537C((unsigned __int16)(v16 + 2), v15, a2);
  }
  else
  {
    v6 = sub_51D4(3, a2, a3, a4);
    return (*(__int64 (__fastcall **)(__int64, __int64, _QWORD, __int64, __int64, __int64, __int64))qword_A2B8)(
             qword_A2B8,
             14,
             v6,
             v7,
             a3,
             v8,
             0x100000004LL) != 0
         ? 7
         : 0;
  }
}
