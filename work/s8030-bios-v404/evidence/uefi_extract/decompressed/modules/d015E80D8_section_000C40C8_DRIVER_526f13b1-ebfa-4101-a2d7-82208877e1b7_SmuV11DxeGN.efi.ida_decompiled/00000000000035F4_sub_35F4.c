__int64 __fastcall sub_35F4(int a1, __int64 a2)
{
  __int64 v4; // rax
  __int64 v5; // rax
  __int64 v6; // rax
  __int64 v7; // rax
  __int64 v8; // rax
  __int64 v9; // rax
  __int64 v10; // rax
  __int64 v11; // rax
  __int64 v12; // rax
  __int64 v13; // rax
  __int64 v14; // rax
  __int64 v15; // rax
  __int64 v16; // rax
  __int64 v17; // rax
  __int64 v18; // rax
  __int64 v19; // rax
  __int64 v20; // rax
  __int64 v21; // rax
  __int64 v22; // rax
  __int64 v23; // rax
  __int64 v24; // rax
  __int64 v25; // rax
  __int64 v26; // rax
  __int64 v27; // rax
  __int64 v28; // rax
  __int64 v29; // rax
  __int64 v30; // rax
  __int64 v31; // rax
  char v32; // al
  __int64 v33; // rax
  __int64 v34; // rax
  __int64 v35; // rax
  __int64 v36; // rax
  __int64 v37; // rdx
  double v38; // xmm2_8
  __int64 v39; // rax
  __int64 v40; // rax
  __int64 v41; // rax
  __int64 v42; // rax
  __int64 v43; // rax
  __int64 v44; // rax

  sub_300((char *)a2, 0x304u);
  v4 = sub_4958();
  *(_DWORD *)a2 = (*(__int64 (__fastcall **)(__int64))(v4 + 24))(418);
  v5 = sub_4958();
  *(_DWORD *)(a2 + 4) = (*(__int64 (__fastcall **)(__int64))(v5 + 24))(440);
  v6 = sub_4958();
  *(_DWORD *)(a2 + 16) = (*(__int64 (__fastcall **)(__int64))(v6 + 24))(669);
  v7 = sub_4958();
  *(_DWORD *)(a2 + 8) = (*(__int64 (__fastcall **)(__int64))(v7 + 24))(452);
  v8 = sub_4958();
  *(_DWORD *)(a2 + 12) = (*(__int64 (__fastcall **)(__int64))(v8 + 24))(426);
  v9 = sub_4958();
  *(_DWORD *)(a2 + 20) = (*(__int64 (__fastcall **)(__int64))(v9 + 24))(446);
  v10 = sub_4958();
  *(_DWORD *)(a2 + 24) = (*(__int64 (__fastcall **)(__int64))(v10 + 24))(444);
  v11 = sub_4958();
  *(_DWORD *)(a2 + 28) = (*(__int64 (__fastcall **)(__int64))(v11 + 24))(445);
  v12 = sub_4958();
  *(_DWORD *)(a2 + 32) = (*(__int64 (__fastcall **)(__int64))(v12 + 24))(443);
  v13 = sub_4958();
  *(_DWORD *)(a2 + 48) = (*(unsigned __int8 (__fastcall **)(__int64))(v13 + 8))(642);
  v14 = sub_4958();
  *(_DWORD *)(a2 + 52) = (*(__int64 (__fastcall **)(__int64))(v14 + 24))(711);
  v15 = sub_4958();
  if ( (*(unsigned __int8 (__fastcall **)(__int64))(v15 + 8))(356) != 0 && a1 == 16 )
  {
    *(_BYTE *)(a2 + 61) = 1;
    v16 = sub_4958();
    *(_BYTE *)(a2 + 62) = (*(unsigned __int8 (__fastcall **)(__int64))(v16 + 48))(355) != 0 ? 0x64 : 0;
  }
  else
  {
    *(_WORD *)(a2 + 61) = 0;
  }
  v17 = sub_4958();
  *(_BYTE *)(a2 + 65) = (*(__int64 (__fastcall **)(__int64))(v17 + 48))(460);
  v18 = sub_4958();
  *(_BYTE *)(a2 + 60) = (*(__int64 (__fastcall **)(__int64))(v18 + 8))(773);
  v19 = sub_4958();
  *(_BYTE *)(a2 + 64) = (*(__int64 (__fastcall **)(__int64))(v19 + 8))(424);
  v20 = sub_4958();
  *(_BYTE *)(a2 + 112) = (*(__int64 (__fastcall **)(__int64))(v20 + 8))(428);
  v21 = sub_4958();
  *(_BYTE *)(a2 + 84) = (*(__int64 (__fastcall **)(__int64))(v21 + 8))(341);
  v22 = sub_4958();
  *(_BYTE *)(a2 + 85) = (*(__int64 (__fastcall **)(__int64))(v22 + 8))(340);
  v23 = sub_4958();
  *(_BYTE *)(a2 + 80) = (*(__int64 (__fastcall **)(__int64))(v23 + 8))(343);
  v24 = sub_4958();
  *(_BYTE *)(a2 + 81) = (*(__int64 (__fastcall **)(__int64))(v24 + 8))(342);
  v25 = sub_4958();
  *(_BYTE *)(a2 + 82) = (*(__int64 (__fastcall **)(__int64))(v25 + 8))(725);
  v26 = sub_4958();
  *(_BYTE *)(a2 + 83) = (*(__int64 (__fastcall **)(__int64))(v26 + 8))(724);
  v27 = sub_4958();
  *(_DWORD *)(a2 + 88) = (*(__int64 (__fastcall **)(__int64))(v27 + 24))(797);
  v28 = sub_4958();
  *(_DWORD *)(a2 + 92) = (*(__int64 (__fastcall **)(__int64))(v28 + 24))(796);
  v29 = sub_4958();
  *(_DWORD *)(a2 + 96) = (*(__int64 (__fastcall **)(__int64))(v29 + 24))(795);
  v30 = sub_4958();
  *(_DWORD *)(a2 + 100) = (*(__int64 (__fastcall **)(__int64))(v30 + 24))(794);
  v31 = sub_4958();
  v32 = (*(__int64 (__fastcall **)(__int64))(v31 + 48))(789);
  *(_BYTE *)(a2 + 104) = v32;
  if ( v32 == 0 )
  {
    v33 = sub_4958();
    *(_BYTE *)(a2 + 105) = (*(__int64 (__fastcall **)(__int64))(v33 + 16))(791);
    v34 = sub_4958();
    *(_WORD *)(a2 + 106) = (*(__int64 (__fastcall **)(__int64))(v34 + 16))(790);
  }
  v35 = sub_4958();
  *(_WORD *)(a2 + 110) = (*(__int64 (__fastcall **)(__int64))(v35 + 24))(779);
  v36 = sub_4958();
  if ( (*(unsigned __int8 (__fastcall **)(__int64))(v36 + 48))(602) != 0 )
  {
    v39 = sub_4958();
    *(_WORD *)(a2 + 648) = (*(__int64 (__fastcall **)(__int64))(v39 + 16))(603);
    v40 = sub_4958();
    *(_WORD *)(a2 + 650) = (*(__int64 (__fastcall **)(__int64))(v40 + 16))(600);
    v41 = sub_4958();
    if ( (*(unsigned __int8 (__fastcall **)(__int64))(v41 + 8))(606) == 0xFF )
    {
      *(_BYTE *)(a2 + 652) = 1;
    }
    else
    {
      v42 = sub_4958();
      *(_BYTE *)(a2 + 652) = (*(unsigned __int8 (__fastcall **)(__int64))(v42 + 8))(606) != 0;
    }
    v43 = sub_4958();
    *(_BYTE *)(a2 + 653) = (*(__int64 (__fastcall **)(__int64))(v43 + 8))(601);
    v44 = sub_4958();
    *(_DWORD *)(a2 + 656) = (*(__int64 (__fastcall **)(__int64))(v44 + 24))(605);
  }
  return sub_236C(a2, v37, v38);
}
