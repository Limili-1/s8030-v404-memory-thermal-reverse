unsigned __int64 __fastcall sub_2650(_QWORD *a1, _DWORD *a2)
{
  char v5[32]; // [rsp+20h] [rbp-20h] BYREF
  __int64 v6; // [rsp+50h] [rbp+10h] BYREF

  if ( a1 == nullptr || a2 == nullptr )
    return 0x8000000000000002uLL;
  if ( qword_A280 == 0 )
  {
    sub_2798(&v6);
    qword_A280 = sub_64F4(v6);
  }
  sub_300(v5, 0x18u);
  LODWORD(v6) = *(_DWORD *)(qword_A280 + 14);
  sub_4E28(0x2000000, aNbiosmuservice);
  sub_65C0(&v6, 57, v5);
  dword_7334 = *(_DWORD *)v5;
  byte_7328 = 1;
  dword_732C = 20;
  dword_7330 = 32;
  sub_300(v5, 0x18u);
  LODWORD(v6) = *(_DWORD *)(qword_A280 + 14);
  sub_4E28(0x2000000, aNbiosmuservice);
  sub_65C0(&v6, 58, v5);
  dword_7344 = *(_DWORD *)v5;
  byte_7338 = 1;
  dword_733C = 19;
  dword_7340 = 32;
  *a2 = 2;
  *a1 = &byte_7328;
  return 0;
}
