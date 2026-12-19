__int64 __fastcall sub_486C(int a1, __int64 a2)
{
  unsigned __int16 v2; // bx
  unsigned int v3; // edi
  __int64 v4; // rax

  v2 = a1;
  v3 = a1 | 0xB0000000;
  __outdword(0x80u, a1 | 0xB0000000);
  v4 = sub_4958();
  (*(void (__fastcall **)(__int64, _QWORD))(v4 + 128))(813, v2);
  if ( (*(__int64 (__fastcall **)(__int64, __int64, __int64 (__fastcall *)()))(qword_A2A0 + 368))(512, 8, nullsub_1) >= 0 )
  {
    (*(void (__fastcall **)(__int64))(qword_A2A0 + 104))(a2);
    (*(void (__fastcall **)(__int64))(qword_A2A0 + 112))(a2);
  }
  return sub_4E28(0x4000000000000LL, "AGESA_TP:[%x]\n", v3);
}
