// program: Uninstall.exe imagebase=00400000

/* ===== FUN_00401000 @ 00401000 size=381 ===== */

LRESULT FUN_00401000(HWND param_1,UINT param_2,WPARAM param_3,int param_4)

{
  int iVar1;
  LONG LVar2;
  LRESULT LVar3;
  HDC hDC;
  HBRUSH hbr;
  HFONT h;
  HGDIOBJ h_00;
  int iVar4;
  tagPAINTSTRUCT local_60;
  tagRECT local_20;
  LOGBRUSH local_10;
  
  iVar1 = DAT_00429a70;
  if (param_2 == 0xf) {
    hDC = BeginPaint(param_1,&local_60);
    local_10.lbStyle = 0;
    GetClientRect(param_1,&local_20);
    LVar2 = local_20.bottom;
    local_20.bottom = 0;
    for (; local_20.top < LVar2; local_20.top = local_20.top + 4) {
      iVar4 = LVar2 - local_20.top;
      local_10.lbColor =
           (CONCAT31((int3)((int)((uint)*(byte *)(iVar1 + 0x52) * iVar4 +
                                 (uint)*(byte *)(iVar1 + 0x56) * local_20.top) / LVar2),
                     (char)((int)((uint)*(byte *)(iVar1 + 0x51) * iVar4 +
                                 (uint)*(byte *)(iVar1 + 0x55) * local_20.top) / LVar2)) & 0xffff)
           << 8 | (int)((uint)*(byte *)(iVar1 + 0x50) * iVar4 +
                       (uint)*(byte *)(iVar1 + 0x54) * local_20.top) / LVar2 & 0xffU;
      hbr = CreateBrushIndirect(&local_10);
      local_20.bottom = local_20.bottom + 4;
      FillRect(hDC,&local_20,hbr);
      DeleteObject(hbr);
    }
    if (*(int *)(iVar1 + 0x58) != -1) {
      h = CreateFontIndirectW(*(LOGFONTW **)(iVar1 + 0x34));
      if (h != (HFONT)0x0) {
        local_20.left = 0x10;
        local_20.top = 8;
        SetBkMode(hDC,1);
        SetTextColor(hDC,*(COLORREF *)(iVar1 + 0x58));
        h_00 = SelectObject(hDC,h);
        DrawTextW(hDC,(LPCWSTR)&DAT_00428a60,-1,&local_20,0x820);
        SelectObject(hDC,h_00);
        DeleteObject(h);
      }
    }
    EndPaint(param_1,&local_60);
    LVar3 = 0;
  }
  else {
    if (param_2 == 0x46) {
      *(uint *)(param_4 + 0x18) = *(uint *)(param_4 + 0x18) | 0x10;
      *(undefined4 *)(param_4 + 4) = DAT_00429a68;
    }
    LVar3 = DefWindowProcW(param_1,param_2,param_3,param_4);
  }
  return LVar3;
}



/* ===== FUN_0040117d @ 0040117d size=114 ===== */

void FUN_0040117d(int param_1)

{
  uint uVar1;
  uint uVar2;
  uint *puVar3;
  uint uVar4;
  int iVar5;
  int iVar6;
  
  uVar1 = *(uint *)(param_1 * 0x818 + 8 + DAT_00429a88);
  if ((uVar1 & 2) != 0) {
    uVar4 = param_1 + 1;
    if (uVar4 < DAT_00429a8c) {
      puVar3 = (uint *)(uVar4 * 0x818 + 8 + DAT_00429a88);
      iVar5 = 0;
      do {
        uVar2 = *puVar3;
        if ((uVar2 & 2) == 0) {
          if ((uVar2 & 4) == 0) {
            iVar6 = iVar5;
            if ((uVar2 & 0x10) == 0) {
              *puVar3 = (uVar2 ^ uVar1) & 1 ^ uVar2;
            }
          }
          else {
            iVar6 = iVar5 + -1;
            if (iVar5 == 0) {
              return;
            }
          }
        }
        else {
          iVar6 = iVar5 + 1;
        }
        uVar4 = uVar4 + 1;
        puVar3 = puVar3 + 0x206;
        iVar5 = iVar6;
      } while (uVar4 < DAT_00429a8c);
    }
  }
  return;
}



/* ===== FUN_004011ef @ 004011ef size=170 ===== */

uint FUN_004011ef(uint param_1,int param_2)

{
  uint *puVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  int iVar5;
  int local_c;
  int local_8;
  
  iVar2 = DAT_00429a88;
  iVar5 = param_1 * 0x818 + DAT_00429a88;
  local_8 = 0;
  local_c = 0;
  if (((*(uint *)(iVar5 + 8) & 2) != 0) && (param_2 != 0)) {
    param_1 = param_1 + 1;
    *(uint *)(iVar5 + 8) = *(uint *)(iVar5 + 8) & 0xffffffbe;
  }
  if (param_1 < DAT_00429a8c) {
    do {
      puVar1 = (uint *)(param_1 * 0x818 + 8 + iVar2);
      uVar3 = param_1 + 1;
      uVar4 = *puVar1;
      if ((uVar4 & 2) != 0) {
        uVar3 = FUN_004011ef(param_1,1);
        uVar4 = *puVar1;
      }
      if ((uVar4 & 4) != 0) {
        if (local_8 == 0) {
          return uVar3;
        }
        if (local_c == 0) {
          *(uint *)(iVar5 + 8) = *(uint *)(iVar5 + 8) & 0xffffff7f | 1;
          return uVar3;
        }
        *(uint *)(iVar5 + 8) = *(uint *)(iVar5 + 8) | 0x40;
        return uVar3;
      }
      if ((uVar4 & 0x40) != 0) {
        local_8 = local_8 + 1;
      }
      if ((uVar4 & 1) == 0) {
        local_c = local_c + 1;
      }
      else {
        local_8 = local_8 + 1;
      }
      param_1 = uVar3;
    } while (uVar3 < DAT_00429a8c);
  }
  return 0;
}



/* ===== FUN_00401299 @ 00401299 size=73 ===== */

void FUN_00401299(uint param_1)

{
  uint uVar1;
  uint *puVar2;
  uint uVar3;
  
  uVar3 = 0;
  if ((param_1 < 0x20) && (DAT_00429a8c != 0)) {
    puVar2 = (uint *)(DAT_00429a88 + 8);
    do {
      uVar1 = *puVar2;
      if ((uVar1 & 6) == 0) {
        if ((puVar2[-1] & 1 << ((byte)param_1 & 0x1f)) == 0) {
          uVar1 = uVar1 & 0xfffffffe;
        }
        else {
          uVar1 = uVar1 | 1;
        }
        *puVar2 = uVar1;
      }
      uVar3 = uVar3 + 1;
      puVar2 = puVar2 + 0x206;
    } while (uVar3 < DAT_00429a8c);
  }
  return;
}



/* ===== FUN_004012e2 @ 004012e2 size=139 ===== */

uint FUN_004012e2(int param_1)

{
  uint uVar1;
  uint *puVar2;
  bool bVar3;
  int *local_c;
  uint local_8;
  
  local_8 = 0;
  local_c = (int *)(DAT_00429a70 + 0x94);
  do {
    uVar1 = 0;
    if (*local_c != 0) {
      bVar3 = DAT_00429a8c == 0;
      if (DAT_00429a8c != 0) {
        puVar2 = (uint *)(DAT_00429a88 + 8);
        do {
          if (((*puVar2 & 6) == 0) &&
             (((param_1 == 0 || (*(int *)(param_1 + uVar1 * 4) != 0)) &&
              ((puVar2[-1] & 1 << ((byte)local_8 & 0x1f)) != (*puVar2 & 1) << ((byte)local_8 & 0x1f)
              )))) break;
          uVar1 = uVar1 + 1;
          puVar2 = puVar2 + 0x206;
        } while (uVar1 < DAT_00429a8c);
        bVar3 = uVar1 == DAT_00429a8c;
      }
      if (bVar3) {
        return local_8;
      }
    }
    local_8 = local_8 + 1;
    local_c = local_c + 1;
    if (0x1f < local_8) {
      return local_8;
    }
  } while( true );
}



/* ===== FUN_0040136d @ 0040136d size=28 ===== */

void FUN_0040136d(int param_1)

{
  if (param_1 < 0) {
    FUN_00406649((ushort *)(&DAT_0042a000 + (param_1 + 1) * -0x800));
  }
  return;
}



/* ===== FUN_00401389 @ 00401389 size=130 ===== */

undefined4 FUN_00401389(int param_1,HWND param_2)

{
  HWND__ HVar1;
  HWND pHVar2;
  int iVar3;
  int iVar4;
  WPARAM wParam;
  LPARAM lParam;
  
  while ((-1 < param_1 && (HVar1.unused = param_1 * 0x1c + DAT_00429a90, *(int *)HVar1.unused != 1))
        ) {
    pHVar2 = FUN_00401434(HVar1);
    if (pHVar2 == (HWND)0x7fffffff) {
      return 0x7fffffff;
    }
    iVar3 = FUN_0040136d((int)pHVar2);
    if (iVar3 == 0) {
      iVar4 = 1;
      iVar3 = param_1 + 1;
    }
    else {
      iVar3 = iVar3 + -1;
      iVar4 = iVar3 - param_1;
    }
    param_1 = iVar3;
    if (param_2 != (HWND)0x0) {
      DAT_00428a4c = DAT_00428a4c + iVar4;
      lParam = 0;
      wParam = MulDiv(DAT_00428a4c,30000,DAT_00428a34);
      SendMessageW(param_2,0x402,wParam,lParam);
    }
  }
  return 0;
}



/* ===== FUN_0040140b @ 0040140b size=24 ===== */

void FUN_0040140b(int param_1)

{
  FUN_00401389(*(int *)(DAT_00429a70 + 0x6c + param_1 * 4),(HWND)0x0);
  return;
}



/* ===== FUN_00401423 @ 00401423 size=17 ===== */

void FUN_00401423(int param_1)

{
  FUN_0040576e(param_1,(LPCWSTR)&DAT_0040adf8);
  return;
}



/* ===== FUN_00401434 @ 00401434 size=6196 ===== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

HWND FUN_00401434(HWND__ param_1)

{
  short sVar1;
  WCHAR WVar2;
  undefined4 uVar3;
  short *psVar4;
  HWND__ HVar5;
  uint uVar6;
  LRESULT LVar7;
  HWND pHVar8;
  HGDIOBJ ho;
  HDC hdc;
  SIZE_T dwBytes;
  undefined *puVar9;
  LPCWSTR lpFileName;
  LPCWSTR pWVar10;
  HKEY hKey;
  LSTATUS LVar11;
  HANDLE pvVar12;
  LPWSTR pWVar13;
  BOOL BVar14;
  int iVar15;
  HGLOBAL hMem;
  HWND__ HVar16;
  FARPROC pFVar17;
  HRESULT HVar18;
  byte bVar19;
  int iVar20;
  LPCWSTR extraout_EDX;
  LPCWSTR pWVar21;
  WCHAR *pWVar22;
  undefined4 *puVar23;
  int *piVar24;
  LPCWSTR pWVar25;
  DWORD DVar26;
  bool bVar27;
  undefined8 uVar28;
  undefined8 uVar29;
  LONG lDistanceToMove;
  PLONG lpDistanceToMoveHigh;
  uint uVar30;
  _WIN32_FIND_DATAW local_2e0;
  undefined1 local_90 [32];
  HINSTANCE local_70;
  LPCWSTR local_6c;
  LPCWSTR local_68;
  undefined1 local_64 [12];
  uchar auStack_58 [2];
  uchar auStack_56 [2];
  HWND__ local_54;
  FARPROC local_50 [2];
  LPCWSTR local_48;
  FARPROC local_44;
  undefined8 local_40;
  int local_38;
  HWND local_34 [2];
  HWND local_2c;
  FILETIME local_28;
  HWND local_20;
  HWND local_1c;
  undefined8 local_18;
  LPCWSTR local_10;
  HWND local_c;
  HWND local_8;
  
  HVar16.unused = DAT_0040ce58.unused;
  HVar5.unused = param_1.unused;
  piVar24 = &local_38;
  for (iVar20 = 7; iVar20 != 0; iVar20 = iVar20 + -1) {
    *piVar24 = *(int *)HVar5.unused;
    HVar5.unused = HVar5.unused + 4;
    piVar24 = piVar24 + 1;
  }
  local_c = DAT_00429a68;
  pWVar21 = (LPCWSTR)0x0;
  local_10 = (LPCWSTR)(&DAT_0042a000 + (int)local_34[1] * 0x800);
  DAT_0040ce54 = local_34;
  iVar20 = (int)local_34[0] * 0x800;
  pWVar25 = (LPCWSTR)(&DAT_0042a000 + iVar20);
  local_8 = (HWND)0x0;
  switch(local_38) {
  case 2:
    goto switchD_0040148a_caseD_2;
  case 3:
    pWVar25 = (LPCWSTR)0x0;
LAB_00401493:
    FUN_0040576e((int)local_34[0],pWVar25);
    return (HWND)0x7fffffff;
  case 4:
    DAT_00428a2c = DAT_00428a2c + 1;
    if (DAT_00429a68 == (HWND)0x0) {
      return (HWND)0x7fffffff;
    }
    PostQuitMessage(0);
    return (HWND)0x7fffffff;
  case 5:
    iVar20 = FUN_0040136d((int)local_34[0]);
    pHVar8 = (HWND)FUN_00401389(iVar20 + -1,(HWND)0x0);
    return pHVar8;
  case 6:
    FUN_0040576e((int)local_34[0],(LPCWSTR)0x0);
    break;
  case 7:
    uVar29 = FUN_00402db0(0);
    local_18._4_4_ = (HWND)((ulonglong)uVar29 >> 0x20);
    DVar26 = (DWORD)uVar29;
    if ((int)DVar26 < 2) {
      DVar26 = 1;
    }
    Sleep(DVar26);
    break;
  case 8:
    SetForegroundWindow(DAT_00429a68);
    break;
  case 9:
    if (DAT_00428a30 != (HWND)0x0) {
      ShowWindow(DAT_00428a30,(int)local_34[1]);
    }
    if (DAT_00428a44 != (HWND)0x0) {
      ShowWindow(DAT_00428a44,(int)local_34[0]);
    }
    break;
  case 10:
    pWVar25 = FUN_00402dd2(0xfffffff0);
    pWVar13 = (LPWSTR)SetFileAttributesW(pWVar25,(DWORD)local_34[1]);
    goto LAB_004015d9;
  case 0xb:
    param_1.unused = (int)FUN_00402dd2(0xfffffff0);
    pWVar13 = FUN_00406063((LPCWSTR)param_1.unused);
    if (pWVar13 != (LPWSTR)0x0) {
      do {
        psVar4 = (short *)FUN_00405fe5(pWVar13,L'\\');
        sVar1 = *psVar4;
        *psVar4 = 0;
        if (((sVar1 == 0) && (local_2c != (HWND)0x0)) && (iVar20 = FUN_00405cb4(), iVar20 != 0)) {
          DVar26 = FUN_00405c3d((LPCWSTR)param_1.unused);
          if (DVar26 != 0) {
            local_8 = (HWND)((int)&local_8->unused + 1);
            goto LAB_00401638;
          }
        }
        else {
          DVar26 = FUN_00405c97((LPCWSTR)param_1.unused);
LAB_00401638:
          if ((DVar26 != 0) &&
             ((DVar26 != 0xb7 ||
              (DVar26 = GetFileAttributesW((LPCWSTR)param_1.unused), (DVar26 & 0x10) == 0)))) {
            local_8 = (HWND)((int)&local_8->unused + 1);
          }
        }
        *psVar4 = sVar1;
        pWVar13 = psVar4 + 1;
      } while (sVar1 != 0);
    }
    if (local_34[1] == (HWND)0x0) {
      iVar20 = -0xb;
      goto LAB_0040231d;
    }
    FUN_00401423(-0x1a);
    FUN_004066e9((LPWSTR)&DAT_00435000,(LPCWSTR)param_1.unused);
    BVar14 = SetCurrentDirectoryW((LPCWSTR)param_1.unused);
    if (BVar14 == 0) {
      local_8 = (HWND)((int)&local_8->unused + 1);
    }
    break;
  case 0xc:
    pWVar25 = FUN_00402dd2(0);
    puVar9 = FUN_00406a46(pWVar25);
    goto LAB_00401d54;
  case 0xd:
    if ((int)local_2c < 1) {
      if ((int)local_2c < 0) {
        DAT_0040ce5c = (&DAT_00429ae0)[(int)local_34[0]];
      }
      else {
        *(undefined4 *)(&DAT_00429b40 + (int)local_34[0] * 4) = (&DAT_00429ae0)[(int)local_34[0]];
      }
      uVar3 = FUN_00402db0(1);
      (&DAT_00429ae0)[(int)local_34[0]] = uVar3;
    }
    else {
      (&DAT_00429ae0)[(int)local_34[0]] = *(undefined4 *)(&DAT_00429b40 + (int)local_34[0] * 4);
      if ((int)local_28.dwLowDateTime < 0) {
        (&DAT_00429ae0)[(int)local_34[0]] = DAT_0040ce5c;
      }
    }
    break;
  case 0xe:
    uVar30 = (&DAT_00429ae0)[(int)local_2c];
    pHVar8 = local_34[uVar30 == 0];
    (&DAT_00429ae0)[(int)local_2c] = uVar30 & local_28.dwLowDateTime;
    return pHVar8;
  case 0xf:
    HVar16.unused = (&DAT_00429ae0)[(int)local_34[1]];
    goto LAB_00402bd0;
  case 0x10:
    pWVar25 = FUN_00402dd2(0xffffffd0);
    pWVar21 = FUN_00402dd2(0xffffffdf);
    FUN_00402dd2(0x13);
    BVar14 = MoveFileW(pWVar25,pWVar21);
    if (BVar14 == 0) {
      if ((local_2c == (HWND)0x0) || (puVar9 = FUN_00406a46(pWVar25), puVar9 == (undefined *)0x0))
      goto LAB_0040295a;
      FUN_004064a9(pWVar25,pWVar21);
      iVar20 = -0x1c;
    }
    else {
      iVar20 = -0x1d;
    }
    goto LAB_0040231d;
  case 0x11:
    pWVar21 = FUN_00402dd2(0);
    pWVar25 = local_10;
    DVar26 = GetFullPathNameW(pWVar21,0x400,local_10,(LPWSTR *)&param_1);
    if (DVar26 == 0) {
LAB_0040173c:
      local_8 = (HWND)0x1;
      *pWVar25 = L'\0';
    }
    else if ((pWVar21 < (uint)param_1.unused) && (*(short *)param_1.unused != 0)) {
      puVar9 = FUN_00406a46(pWVar21);
      if (puVar9 == (undefined *)0x0) goto LAB_0040173c;
      FUN_004066e9((LPWSTR)param_1.unused,(LPCWSTR)(puVar9 + 0x2c));
    }
    if (local_2c == (HWND)0x0) {
      GetShortPathNameW(pWVar25,pWVar25,0x400);
    }
    break;
  case 0x12:
    pWVar21 = FUN_00402dd2(0xffffffff);
    DVar26 = SearchPathW((LPCWSTR)0x0,pWVar21,(LPCWSTR)0x0,0x400,pWVar25,(LPWSTR *)&param_1);
    bVar27 = DVar26 == 0;
    goto LAB_0040177d;
  case 0x13:
    pWVar21 = FUN_00402dd2(0xffffffef);
    pWVar13 = FUN_00406208(pWVar25,pWVar21);
    goto LAB_004015d9;
  case 0x14:
    local_c = (HWND)FUN_00402dd2(0x31);
    param_1.unused = (uint)local_34[0] & 7;
    iVar20 = FUN_0040602f((ushort *)local_c);
    if (iVar20 == 0) {
      pHVar8 = local_c;
      pWVar25 = (LPCWSTR)FUN_004066e9((LPWSTR)&DAT_0040a5f8,(LPCWSTR)&DAT_00435000);
      pWVar25 = FUN_00405fb8(pWVar25);
      lstrcatW(pWVar25,(LPCWSTR)pHVar8);
    }
    else {
      FUN_004066e9((LPWSTR)&DAT_0040a5f8,(LPCWSTR)local_c);
    }
    FUN_00406997((LPCWSTR)&DAT_0040a5f8);
    do {
      if (2 < param_1.unused) {
        puVar9 = FUN_00406a46((LPCWSTR)&DAT_0040a5f8);
        uVar30 = 0;
        if (puVar9 != (undefined *)0x0) {
          uVar30 = CompareFileTime((FILETIME *)(puVar9 + 0x14),&local_28);
        }
        uVar6 = param_1.unused - 3;
        param_1.unused._1_3_ = 0;
        param_1.unused._0_1_ = ((uVar6 | 0x80000000) & uVar30) == 0;
      }
      if (param_1.unused == 0) {
        FUN_004061b4((LPCWSTR)&DAT_0040a5f8);
      }
      local_40._4_4_ = FUN_004061d9((LPCWSTR)&DAT_0040a5f8,0x40000000,(param_1.unused != 1) + 1);
      if ((HWND)local_40._4_4_ != (HWND)0xffffffff) {
        FUN_0040576e(-0x16,(LPCWSTR)local_c);
        DAT_00429b14 = DAT_00429b14 + 1;
        DVar26 = FUN_004033d0((DWORD)local_2c,(HANDLE)local_40._4_4_,(LPVOID)0x0,0);
        DAT_00429b14 = DAT_00429b14 + -1;
        if (((HWND)local_28.dwLowDateTime != (HWND)0xffffffff) ||
           ((HWND)local_28.dwHighDateTime != (HWND)0xffffffff)) {
          SetFileTime((HANDLE)local_40._4_4_,&local_28,(FILETIME *)0x0,&local_28);
        }
        CloseHandle((HANDLE)local_40._4_4_);
        if (-1 < (int)DVar26) goto switchD_0040148a_caseD_42;
        if (DVar26 == 0xfffffffe) {
          FUN_00406726((LPWSTR)&DAT_0040a5f8,-0x17);
          lstrcatW((LPWSTR)&DAT_0040a5f8,(LPCWSTR)local_c);
        }
        else {
          FUN_00406726((LPWSTR)&DAT_0040a5f8,-0x12);
        }
        uVar30 = 0x200010;
        puVar9 = &DAT_0040a5f8;
        goto LAB_004023c4;
      }
      if (param_1.unused != 0) {
        FUN_0040576e(-0x1e,(LPCWSTR)local_c);
        bVar27 = param_1.unused == 2;
        goto LAB_004015db;
      }
      FUN_004066e9((LPWSTR)&DAT_0040b5f8,(LPCWSTR)&DAT_0042a000);
      FUN_004066e9((LPWSTR)&DAT_0042a000,(LPCWSTR)&DAT_0040a5f8);
      FUN_00406726((LPWSTR)&DAT_0040adf8,(int)local_20);
      FUN_004066e9((LPWSTR)&DAT_0042a000,(LPCWSTR)&DAT_0040b5f8);
      iVar20 = FUN_00405d49(&DAT_0040adf8,(int)local_34[0] >> 3);
    } while (iVar20 == 4);
    if (iVar20 != 5) {
      pWVar25 = (LPCWSTR)&DAT_0040a5f8;
      local_34[0] = (HWND)0xfffffffa;
      goto LAB_00401493;
    }
    _DAT_00429ae8 = _DAT_00429ae8 + 1;
    goto LAB_00402c5f;
  case 0x15:
    uVar30 = 0;
    goto LAB_0040196f;
  case 0x16:
    pWVar25 = FUN_00402dd2(0x31);
    pHVar8 = (HWND)FUN_00405d49(pWVar25,(uint)local_34[0]);
    if (pHVar8 == (HWND)0x0) goto LAB_0040295a;
    if (pHVar8 == local_2c) {
      return (HWND)local_28.dwLowDateTime;
    }
    if (pHVar8 == (HWND)local_28.dwHighDateTime) {
      return local_20;
    }
    break;
  case 0x17:
    uVar30 = 0xfffffff0;
LAB_0040196f:
    pWVar25 = FUN_00402dd2(uVar30);
    FUN_00405df5(pWVar25,(uint)local_34[1]);
    break;
  case 0x18:
    pWVar21 = FUN_00402dd2(1);
    HVar16.unused = lstrlenW(pWVar21);
    goto LAB_00402664;
  case 0x19:
    local_18 = FUN_00402db0(2);
    local_40 = FUN_00402db0(3);
    HVar16.unused = (int)local_40;
    param_1.unused = (int)local_18;
    local_48 = FUN_00402dd2(1);
    HVar5.unused = lstrlenW(local_48);
    *pWVar25 = L'\0';
    if (local_18._4_4_ == (HWND)0x0) {
      param_1.unused = HVar5.unused;
    }
    if ((param_1.unused != 0) &&
       ((-1 < (int)local_40 || (HVar16.unused = HVar5.unused + (int)local_40, -1 < HVar16.unused))))
    {
      if (HVar5.unused < HVar16.unused) {
        HVar16.unused = HVar5.unused;
      }
      FUN_004066e9(pWVar25,local_48 + HVar16.unused);
      if (param_1.unused < 0) {
        iVar20 = lstrlenW(pWVar25);
        param_1.unused = param_1.unused + iVar20;
        if (param_1.unused < 0) {
          param_1.unused = 0;
        }
      }
      if (param_1.unused < 0x400) {
        pWVar25[param_1.unused] = L'\0';
      }
    }
    break;
  case 0x1a:
    pWVar25 = FUN_00402dd2(0x20);
    pWVar21 = FUN_00402dd2(0x31);
    if ((HWND)local_28.dwHighDateTime == (HWND)0x0) {
      iVar20 = lstrcmpiW(pWVar25,pWVar21);
    }
    else {
      iVar20 = lstrcmpW(pWVar25,pWVar21);
    }
    if (iVar20 == 0) {
      return local_2c;
    }
    return (HWND)local_28.dwLowDateTime;
  case 0x1b:
    param_1.unused = (int)FUN_00402dd2(1);
    DVar26 = ExpandEnvironmentStringsW((LPCWSTR)param_1.unused,pWVar25,0x400);
    if ((DVar26 == 0) ||
       ((local_2c != (HWND)0x0 && (iVar15 = lstrcmpW((LPCWSTR)param_1.unused,pWVar25), iVar15 == 0))
       )) {
      local_8 = (HWND)0x1;
      *pWVar25 = L'\0';
    }
    *(undefined2 *)(&DAT_0042a7fe + iVar20) = 0;
    break;
  case 0x1c:
    uVar29 = FUN_00402db0(0);
    local_18._4_4_ = (HWND)((ulonglong)uVar29 >> 0x20);
    uVar30 = (uint)uVar29;
    uVar6 = FUN_00402db0(1);
    if (local_20 != (HWND)0x0) {
      if (uVar30 < uVar6) {
        return (HWND)local_28.dwLowDateTime;
      }
      if (uVar6 < uVar30) {
        return (HWND)local_28.dwHighDateTime;
      }
      return local_2c;
    }
    if ((int)uVar30 < (int)uVar6) {
      return (HWND)local_28.dwLowDateTime;
    }
    if ((int)uVar6 < (int)uVar30) {
      return (HWND)local_28.dwHighDateTime;
    }
    return local_2c;
  case 0x1d:
    uVar29 = FUN_00402db0(1);
    local_18._4_4_ = (HWND)((ulonglong)uVar29 >> 0x20);
    HVar5.unused = (int)uVar29;
    param_1.unused = HVar5.unused;
    uVar29 = FUN_00402db0(2);
    local_18._4_4_ = (HWND)((ulonglong)uVar29 >> 0x20);
    uVar30 = (uint)uVar29;
    bVar19 = (byte)uVar29;
    switch(local_28.dwLowDateTime) {
    case 0:
      HVar16.unused = HVar5.unused + uVar30;
      break;
    case 1:
      HVar16.unused = HVar5.unused - uVar30;
      break;
    case 2:
      HVar16.unused = uVar30 * HVar5.unused;
      break;
    case 3:
      if (uVar30 == 0) {
LAB_00401b78:
        HVar16.unused = 0;
        local_8 = (HWND)0x1;
      }
      else {
        HVar16.unused = HVar5.unused / (int)uVar30;
      }
      break;
    case 4:
      HVar16.unused = uVar30 | HVar5.unused;
      break;
    case 5:
      HVar16.unused = uVar30 & HVar5.unused;
      break;
    case 6:
      HVar16.unused = uVar30 ^ HVar5.unused;
      break;
    case 7:
      HVar16.unused._1_3_ = 0;
      HVar16.unused._0_1_ = HVar5.unused == 0;
      break;
    case 8:
      if (HVar5.unused == 0) {
LAB_00401b5c:
        if (uVar30 == 0) goto LAB_00401b51;
      }
      HVar16.unused = 1;
      break;
    case 9:
      if (HVar5.unused != 0) goto LAB_00401b5c;
LAB_00401b51:
      HVar16.unused = 0;
      break;
    case 10:
      if (uVar30 == 0) goto LAB_00401b78;
      HVar16.unused = HVar5.unused % (int)uVar30;
      break;
    case 0xb:
      HVar16.unused = HVar5.unused << (bVar19 & 0x1f);
      break;
    case 0xc:
      HVar16.unused = HVar5.unused >> (bVar19 & 0x1f);
      break;
    case 0xd:
      HVar16.unused = (uint)HVar5.unused >> (bVar19 & 0x1f);
      break;
    default:
      HVar16.unused = param_1.unused;
    }
LAB_00401e74:
    goto LAB_00402bd0;
  case 0x1e:
    pWVar21 = FUN_00402dd2(1);
    uVar29 = FUN_00402db0(2);
    local_18._4_4_ = (HWND)((ulonglong)uVar29 >> 0x20);
    wsprintfW(pWVar25,pWVar21,(int)uVar29);
    break;
  case 0x1f:
    if (local_2c == (HWND)0x0) {
      if (local_34[1] != (HWND)0x0) {
        if (DAT_0040ce58.unused != 0) {
          FUN_004066e9(pWVar25,(LPCWSTR)(DAT_0040ce58.unused + 4));
          DAT_0040ce58.unused = *(int *)HVar16.unused;
          goto LAB_00401c37;
        }
        goto LAB_0040295a;
      }
      HVar16.unused = (int)GlobalAlloc(0x40,0x804);
      FUN_00406726((LPWSTR)(HVar16.unused + 4),(int)local_34[0]);
      *(int *)HVar16.unused = DAT_0040ce58.unused;
      DAT_0040ce58.unused = HVar16.unused;
    }
    else {
      do {
        local_2c = (HWND)((int)&local_2c[-1].unused + 3);
        if ((int *)HVar16.unused == (int *)0x0) goto LAB_004023b6;
        HVar16.unused = *(int *)HVar16.unused;
      } while (local_2c != (HWND)0x0);
      if (HVar16.unused == 0) goto LAB_004023b6;
      FUN_004066e9((LPWSTR)&DAT_0040a5f8,(LPCWSTR)(HVar16.unused + 4));
      FUN_004066e9((LPCWSTR)(HVar16.unused + 4),(LPCWSTR)(DAT_0040ce58.unused + 4));
      pWVar22 = (WCHAR *)&DAT_0040a5f8;
      pWVar25 = (LPCWSTR)(DAT_0040ce58.unused + 4);
LAB_00402ac0:
      FUN_004066e9(pWVar25,pWVar22);
    }
    break;
  case 0x20:
  case 0x21:
    uVar29 = FUN_00402db0(3);
    local_18._4_4_ = (HWND)((ulonglong)uVar29 >> 0x20);
    local_1c = (HWND)uVar29;
    uVar29 = FUN_00402db0(4);
    local_18._4_4_ = (HWND)((ulonglong)uVar29 >> 0x20);
    param_1.unused = (int)uVar29;
    if (((uint)local_20 & 1) != 0) {
      local_1c = (HWND)FUN_00402dd2(0x33);
      uVar29 = CONCAT44(local_18._4_4_,param_1.unused);
    }
    local_18._4_4_ = (HWND)((ulonglong)uVar29 >> 0x20);
    param_1.unused = (int)uVar29;
    if (((uint)local_20 & 2) != 0) {
      pWVar21 = FUN_00402dd2(0x44);
      uVar29 = CONCAT44(local_18._4_4_,pWVar21);
    }
    local_18._4_4_ = (HWND)((ulonglong)uVar29 >> 0x20);
    param_1.unused = (int)uVar29;
    if (local_38 == 0x21) {
      uVar29 = FUN_00402db0(1);
      local_18._4_4_ = (HWND)((ulonglong)uVar29 >> 0x20);
      uVar28 = FUN_00402db0(2);
      local_18._4_4_ = (HWND)((ulonglong)uVar28 >> 0x20);
      if ((int)local_20 >> 2 == 0) {
        local_40._4_4_ = SendMessageW((HWND)uVar29,(UINT)uVar28,(WPARAM)local_1c,param_1.unused);
      }
      else {
        LVar7 = SendMessageTimeoutW((HWND)uVar29,(UINT)uVar28,(WPARAM)local_1c,param_1.unused,0,
                                    (int)local_20 >> 2,(PDWORD_PTR)((int)&local_40 + 4));
        local_8 = (HWND)(uint)(LVar7 == 0);
      }
    }
    else {
      pWVar21 = FUN_00402dd2(1);
      pWVar10 = FUN_00402dd2(0x12);
      local_40._4_4_ =
           (int)FindWindowExW(local_1c,(HWND)param_1.unused,
                              (LPCWSTR)(-(uint)(*pWVar21 != L'\0') & (uint)pWVar21),
                              (LPCWSTR)(-(uint)(*pWVar10 != L'\0') & (uint)pWVar10));
    }
    if (-1 < (int)local_34[0]) {
      HVar16.unused = local_40._4_4_;
      goto LAB_00402bd0;
    }
    break;
  case 0x22:
    uVar29 = FUN_00402db0(0);
    local_18._4_4_ = (HWND)((ulonglong)uVar29 >> 0x20);
    puVar9 = (undefined *)IsWindow((HWND)uVar29);
LAB_00401d54:
    if (puVar9 == (undefined *)0x0) {
      return local_2c;
    }
    return local_34[1];
  case 0x23:
    uVar29 = FUN_00402db0(2);
    local_18._4_4_ = (HWND)((ulonglong)uVar29 >> 0x20);
    uVar28 = FUN_00402db0(1);
    local_18._4_4_ = (HWND)((ulonglong)uVar28 >> 0x20);
    HVar16.unused = (int)GetDlgItem((HWND)uVar28,(int)uVar29);
    goto LAB_00402664;
  case 0x24:
    iVar20 = (int)&local_34[1]->unused + DAT_00429aa8;
    uVar29 = FUN_00402db0(0);
    local_18._4_4_ = (HWND)((ulonglong)uVar29 >> 0x20);
    SetWindowLongW((HWND)uVar29,-0x15,iVar20);
    break;
  case 0x25:
    if ((local_28.dwLowDateTime & 0x100) == 0) {
      pHVar8 = GetDlgItem(DAT_00429a68,(int)local_2c);
      uVar29 = CONCAT44(local_18._4_4_,pHVar8);
    }
    else {
      uVar29 = FUN_00402db0(2);
    }
    local_18._4_4_ = (HWND)((ulonglong)uVar29 >> 0x20);
    param_1.unused = (int)uVar29;
    local_40._4_4_ = local_28.dwLowDateTime & 3;
    uVar30 = local_28.dwLowDateTime & 4;
    local_1c = (HWND)(local_28.dwLowDateTime >> 0x1f);
    local_44 = (FARPROC)(local_28.dwLowDateTime >> 0x1e & 1);
    if ((local_28.dwLowDateTime & 0x10000) == 0) {
      local_48 = (LPCWSTR)((uint)local_34[1] & 0xffff);
    }
    else {
      local_48 = FUN_00402dd2(0x11);
      uVar29 = CONCAT44(local_18._4_4_,param_1.unused);
    }
    local_18._4_4_ = (HWND)((ulonglong)uVar29 >> 0x20);
    param_1.unused = (int)uVar29;
    GetClientRect((HWND)param_1.unused,(LPRECT)local_64);
    HVar16.unused =
         (int)LoadImageW((HINSTANCE)(-(uint)(uVar30 != 0) & DAT_00429a60),local_48,local_40._4_4_,
                         CONCAT22(local_64._10_2_,local_64._8_2_) * (int)local_1c,
                         CONCAT22(auStack_56,auStack_58) * (int)local_44,
                         local_28.dwLowDateTime & 0xfef0);
    ho = (HGDIOBJ)SendMessageW((HWND)param_1.unused,0x172,local_40._4_4_,HVar16.unused);
    if ((ho != (HGDIOBJ)0x0) && ((HWND)local_40._4_4_ == (HWND)0x0)) {
      DeleteObject(ho);
    }
    if (-1 < (int)local_34[0]) goto LAB_00401e74;
    break;
  case 0x26:
    hdc = GetDC(DAT_00429a68);
    uVar29 = FUN_00402db0(2);
    local_18._4_4_ = (HWND)((ulonglong)uVar29 >> 0x20);
    iVar15 = 0x48;
    iVar20 = GetDeviceCaps(hdc,0x5a);
    _DAT_0040cdf8 = MulDiv((int)uVar29,iVar20,iVar15);
    _DAT_0040cdf8 = -_DAT_0040cdf8;
    ReleaseDC(local_c,hdc);
    uVar29 = FUN_00402db0(3);
    local_18._4_4_ = (HWND)((ulonglong)uVar29 >> 0x20);
    _DAT_0040ce08 = (undefined4)uVar29;
    DAT_0040ce0c = (byte)local_28.dwHighDateTime & 1;
    DAT_0040ce0f = 1;
    DAT_0040ce0d = (byte)local_28.dwHighDateTime & 2;
    DAT_0040ce0e = (byte)local_28.dwHighDateTime & 4;
    FUN_00406726((LPWSTR)&DAT_0040ce14,(int)local_34[1]);
    HVar16.unused = (int)CreateFontIndirectW((LOGFONTW *)&DAT_0040cdf8);
    goto LAB_00402664;
  case 0x27:
    uVar29 = FUN_00402db0(0);
    local_18._4_4_ = (HWND)((ulonglong)uVar29 >> 0x20);
    uVar28 = FUN_00402db0(1);
    local_18._4_4_ = (HWND)((ulonglong)uVar28 >> 0x20);
    if ((HWND)local_28.dwLowDateTime == (HWND)0x0) {
      ShowWindow((HWND)uVar29,(int)uVar28);
    }
    else {
      EnableWindow((HWND)uVar29,(int)uVar28);
    }
    break;
  case 0x28:
    pWVar25 = FUN_00402dd2(0);
    pWVar21 = FUN_00402dd2(0x31);
    pWVar10 = FUN_00402dd2(0x22);
    FUN_00402dd2(0x15);
    FUN_00401423(-0x14);
    local_90._4_4_ = local_28.dwHighDateTime;
    local_90._8_4_ = local_c;
    local_90._28_4_ = local_28.dwLowDateTime;
    local_90._12_4_ = -(uint)(*pWVar25 != L'\0') & (uint)pWVar25;
    local_90._24_4_ = &DAT_00435000;
    local_90._20_4_ = -(uint)(*pWVar10 != L'\0') & (uint)pWVar10;
    local_90._16_4_ = pWVar21;
    iVar20 = FUN_00405d0f((SHELLEXECUTEINFOW *)local_90);
    if (iVar20 == 0) goto LAB_0040295a;
    if (((byte)local_90[4] & 0x40) != 0) {
      FUN_00406b88((HANDLE)CONCAT22(auStack_56,auStack_58));
      pvVar12 = (HANDLE)CONCAT22(auStack_56,auStack_58);
      goto LAB_00402017;
    }
    break;
  case 0x29:
    pWVar25 = FUN_00402dd2(0);
    FUN_0040576e(-0x15,pWVar25);
    pvVar12 = FUN_00405ccc(pWVar25);
    if (pvVar12 == (HANDLE)0x0) goto LAB_0040295a;
    if (local_2c != (HWND)0x0) {
      DVar26 = FUN_00406b88(pvVar12);
      if ((int)local_34[1] < 0) {
        if (DVar26 != 0) {
          local_8 = (HWND)0x1;
        }
      }
      else {
        FUN_00406630(local_10,DVar26);
      }
    }
LAB_00402017:
    CloseHandle(pvVar12);
    break;
  case 0x2a:
    pWVar21 = FUN_00402dd2(2);
    puVar9 = FUN_00406a46(pWVar21);
    if (puVar9 != (undefined *)0x0) {
      FUN_00406630(local_10,*(undefined4 *)(puVar9 + 0x14));
      HVar16.unused = *(int *)(puVar9 + 0x18);
      goto LAB_00402bd0;
    }
    *pWVar25 = L'\0';
    *local_10 = L'\0';
    goto LAB_0040295a;
  case 0x2b:
    HVar16.unused = (int)FUN_00402dd2(0xffffffee);
    iVar20 = (int)&local_18 + 4;
    local_40._4_4_ = HVar16.unused;
    pFVar17 = FUN_00406add(0xb);
    dwBytes = (*pFVar17)(HVar16.unused,iVar20);
    *pWVar25 = L'\0';
    *local_10 = L'\0';
    local_8 = (HWND)0x1;
    if (dwBytes != 0) {
      param_1.unused = (int)GlobalAlloc(0x40,dwBytes);
      if ((HGLOBAL)param_1.unused != (HGLOBAL)0x0) {
        local_44 = FUN_00406add(0xc);
        local_1c = (HWND)FUN_00406add(0xd);
        iVar20 = (*local_44)(local_40._4_4_,0,dwBytes,param_1.unused);
        if ((iVar20 != 0) &&
           (iVar20 = (*(code *)local_1c)(param_1.unused,&DAT_0040a014,&local_48,local_50),
           iVar20 != 0)) {
          FUN_00406630(pWVar25,*(undefined4 *)(local_48 + local_28.dwLowDateTime * 2 + 4));
          FUN_00406630(local_10,*(undefined4 *)(local_48 + local_28.dwLowDateTime * 2 + 6));
          local_8 = (HWND)0x0;
        }
        HVar16.unused = param_1.unused;
LAB_00401c37:
        GlobalFree((HGLOBAL)HVar16.unused);
      }
    }
    break;
  case 0x2c:
    local_8 = (HWND)0x1;
    if (DAT_00429b20 < 0) {
      iVar20 = -0x19;
    }
    else {
      pWVar25 = FUN_00402dd2(0xfffffff0);
      local_48 = FUN_00402dd2(1);
      if ((((HWND)local_28.dwHighDateTime != (HWND)0x0) &&
          (param_1.unused = (int)GetModuleHandleW(pWVar25), (HMODULE)param_1.unused != (HMODULE)0x0)
          ) || (param_1.unused = (int)LoadLibraryExW(pWVar25,(HANDLE)0x0,8),
               (HMODULE)param_1.unused != (HMODULE)0x0)) {
        pFVar17 = FUN_00406b4c((HMODULE)param_1.unused,local_48);
        if (pFVar17 == (FARPROC)0x0) {
          FUN_0040576e(-9,local_48);
        }
        else {
          local_8 = (HWND)0x0;
          if (local_2c == (HWND)0x0) {
            (*pFVar17)(local_c,0x400,&DAT_0042a000,&DAT_0040ce58,&PTR_DAT_0040a000);
          }
          else {
            FUN_00401423((int)local_2c);
            iVar20 = (*pFVar17)();
            if (iVar20 != 0) {
              local_8 = (HWND)0x1;
            }
          }
        }
        if ((HWND)local_28.dwLowDateTime == (HWND)0x0) {
          iVar20 = FUN_00403d5b(param_1.unused);
          if (iVar20 != 0) {
            FreeLibrary((HMODULE)param_1.unused);
          }
        }
        break;
      }
      iVar20 = -10;
      param_1.unused = 0;
    }
    goto LAB_0040231d;
  case 0x2d:
    local_18._4_4_ = (HWND)FUN_00402dd2(0xfffffff0);
    local_48 = FUN_00402dd2(0xffffffdf);
    local_c = (HWND)FUN_00402dd2(2);
    local_50[0] = (FARPROC)FUN_00402dd2(0xffffffcd);
    local_10 = FUN_00402dd2(0x45);
    local_54.unused = local_28.dwHighDateTime & 0xfff;
    local_44 = (FARPROC)((int)local_28.dwHighDateTime >> 0x10 & 0xffff);
    uVar30 = (int)local_28.dwHighDateTime >> 0xc & 7;
    iVar20 = FUN_0040602f((ushort *)local_48);
    if (iVar20 == 0) {
      FUN_00402dd2(0x21);
    }
    HVar18 = CoCreateInstance((IID *)&DAT_004084dc,(LPUNKNOWN)0x0,1,(IID *)&DAT_004084cc,
                              (LPVOID *)&param_1);
    if (-1 < HVar18) {
      local_1c = (HWND)(*(code *)**(undefined4 **)param_1.unused)
                                 (param_1.unused,&DAT_004084ec,(int)&local_40 + 4);
      if (-1 < (int)local_1c) {
        local_1c = (HWND)(**(code **)(*(int *)param_1.unused + 0x50))(param_1.unused,local_48);
        if ((local_28.dwHighDateTime & 0x8000) == 0) {
          (**(code **)(*(int *)param_1.unused + 0x24))(param_1.unused,&DAT_00435000);
        }
        if (uVar30 != 0) {
          (**(code **)(*(int *)param_1.unused + 0x3c))(param_1.unused,uVar30);
        }
        (**(code **)(*(int *)param_1.unused + 0x34))(param_1.unused,local_44);
        if (*(WCHAR *)local_50[0] != L'\0') {
          (**(code **)(*(int *)param_1.unused + 0x44))(param_1.unused,local_50[0],local_54.unused);
        }
        (**(code **)(*(int *)param_1.unused + 0x2c))(param_1.unused,local_c);
        (**(code **)(*(int *)param_1.unused + 0x1c))(param_1.unused,local_10);
        if (-1 < (int)local_1c) {
          local_1c = (HWND)(**(code **)(*(int *)local_40._4_4_ + 0x18))
                                     (local_40._4_4_,local_18._4_4_,1);
        }
        (**(code **)(*(int *)local_40._4_4_ + 8))(local_40._4_4_);
      }
      (**(code **)(*(int *)param_1.unused + 8))(param_1.unused);
      if (-1 < (int)local_1c) {
        iVar20 = -0xc;
        goto LAB_0040231d;
      }
    }
    local_8 = (HWND)0x1;
    iVar20 = -0x10;
    goto LAB_0040231d;
  case 0x2e:
    pWVar25 = FUN_00402dd2(0);
    pWVar21 = FUN_00402dd2(0x11);
    param_1.unused = (int)FUN_00402dd2(0x23);
    puVar9 = FUN_00406a46(pWVar25);
    if (puVar9 != (undefined *)0x0) {
      local_90._28_4_ = local_c;
      local_70 = (HINSTANCE)0x2;
      iVar20 = lstrlenW(pWVar25);
      pWVar25[iVar20 + 1] = L'\0';
      iVar20 = lstrlenW(pWVar21);
      pWVar21[iVar20 + 1] = L'\0';
      local_64._10_2_ = SUB42(param_1.unused,0);
      auStack_58 = SUB42((uint)param_1.unused >> 0x10,0);
      local_64._0_2_ = local_2c._0_2_;
      local_6c = pWVar25;
      local_68 = pWVar21;
      FUN_0040576e(0,(LPCWSTR)param_1.unused);
      iVar20 = SHFileOperationW((LPSHFILEOPSTRUCTW)(local_90 + 0x1c));
      if (iVar20 == 0) break;
    }
    FUN_0040576e(-7,(LPCWSTR)0x0);
    goto LAB_0040295a;
  case 0x2f:
    if (local_34[0] != (HWND)0xbadf00d) {
LAB_004023b6:
      uVar30 = 0x200010;
      puVar9 = (undefined *)FUN_00406726((LPWSTR)0x0,-0x18);
LAB_004023c4:
      FUN_00405d49(puVar9,uVar30);
      return (HWND)0x7fffffff;
    }
    DAT_00429af4 = DAT_00429af4 + 1;
    break;
  case 0x30:
    pWVar25 = (LPCWSTR)0x0;
    pWVar10 = (LPCWSTR)0x0;
    if (local_34[0] != (HWND)0x0) {
      pWVar25 = FUN_00402dd2(0);
    }
    if (local_34[1] != (HWND)0x0) {
      pWVar10 = FUN_00402dd2(0x11);
    }
    if ((HWND)local_28.dwHighDateTime != (HWND)0x0) {
      pWVar21 = FUN_00402dd2(0x22);
    }
    lpFileName = FUN_00402dd2(0xffffffcd);
    pWVar13 = (LPWSTR)WritePrivateProfileStringW(pWVar25,pWVar10,pWVar21,lpFileName);
LAB_004015d9:
    bVar27 = pWVar13 == (LPWSTR)0x0;
LAB_004015db:
    if (bVar27) goto LAB_0040295a;
    break;
  case 0x31:
    param_1.unused = DAT_0040a010;
    pWVar21 = FUN_00402dd2(1);
    local_18._4_4_ = (HWND)FUN_00402dd2(0x12);
    pWVar10 = FUN_00402dd2(0xffffffdd);
    GetPrivateProfileStringW
              (pWVar21,(LPCWSTR)local_18._4_4_,(LPCWSTR)&param_1,pWVar25,0x3ff,pWVar10);
    bVar27 = *pWVar25 == L'\n';
LAB_0040177d:
    if (bVar27) {
LAB_00402928:
      local_8 = (HWND)0x1;
      *pWVar25 = L'\0';
    }
    break;
  case 0x32:
    if ((HWND)local_28.dwHighDateTime == (HWND)0x0) {
      hKey = (HKEY)FUN_00402e12((HKEY)0x2);
      if (hKey == (HKEY)0x0) goto LAB_0040295a;
      pWVar25 = FUN_00402dd2(0x33);
      LVar11 = RegDeleteValueW(hKey,pWVar25);
      RegCloseKey(hKey);
    }
    else {
      pWVar25 = FUN_00402dd2(0x22);
      LVar11 = FUN_00402e90((int)local_34[1],pWVar25,(int)local_28.dwHighDateTime >> 1);
    }
    if (LVar11 != 0) goto LAB_0040295a;
    break;
  case 0x33:
    local_18._4_4_ = local_20;
    local_48 = FUN_00402dd2(2);
    pWVar25 = FUN_00402dd2(0x11);
    local_8 = (HWND)0x1;
    param_1.unused = FUN_00402e62((int)local_34[0],pWVar25,(HKEY)0x2);
    if (param_1.unused != 0) {
      DVar26 = 0;
      if ((HWND)local_28.dwHighDateTime == (HWND)0x1) {
        FUN_00402dd2(0x23);
        iVar20 = lstrlenW((LPCWSTR)&DAT_0040b5f8);
        DVar26 = iVar20 * 2 + 2;
      }
      uVar29 = CONCAT44(local_40._4_4_,_DAT_0040b5f8);
      if ((HWND)local_28.dwHighDateTime == (HWND)0x4) {
        uVar29 = FUN_00402db0(3);
        DVar26 = 4;
      }
      local_40._4_4_ = (int)((ulonglong)uVar29 >> 0x20);
      _DAT_0040b5f8 = (undefined4)uVar29;
      if ((HWND)local_28.dwHighDateTime == (HWND)0x3) {
        DVar26 = FUN_004033d0(local_28.dwLowDateTime,(HANDLE)0x0,&DAT_0040b5f8,0x1800);
        uVar29 = CONCAT44(local_40._4_4_,_DAT_0040b5f8);
      }
      local_40._4_4_ = (int)((ulonglong)uVar29 >> 0x20);
      _DAT_0040b5f8 = (undefined4)uVar29;
      LVar11 = RegSetValueExW((HKEY)param_1.unused,local_48,0,(DWORD)local_18._4_4_,&DAT_0040b5f8,
                              DVar26);
      if (LVar11 == 0) {
        local_8 = (HWND)0x0;
      }
      HVar16 = param_1;
LAB_00402629:
      RegCloseKey((HKEY)HVar16.unused);
    }
    break;
  case 0x34:
    HVar16.unused = FUN_00402e12((HKEY)0x20019);
    pWVar21 = FUN_00402dd2(0x33);
    *pWVar25 = L'\0';
    if ((HKEY)HVar16.unused != (HKEY)0x0) {
      local_18._4_4_ = (HWND)0x800;
      LVar11 = RegQueryValueExW((HKEY)HVar16.unused,pWVar21,(LPDWORD)0x0,(LPDWORD)&param_1,
                                (LPBYTE)pWVar25,(LPDWORD)((int)&local_18 + 4));
      if (LVar11 == 0) {
        if (param_1.unused == 4) {
          local_8 = (HWND)(uint)((HWND)local_28.dwHighDateTime == (HWND)0x0);
          FUN_00406630(pWVar25,*(undefined4 *)pWVar25);
          goto LAB_00402628;
        }
        if ((param_1.unused == 1) || (param_1.unused == 2)) {
          local_8 = (HWND)local_28.dwHighDateTime;
          goto LAB_00402621;
        }
      }
      *pWVar25 = L'\0';
      local_8 = (HWND)0x1;
LAB_00402628:
      goto LAB_00402629;
    }
    goto LAB_0040295a;
  case 0x35:
    HVar16.unused = FUN_00402e12((HKEY)0x20019);
    uVar29 = FUN_00402db0(3);
    local_18._4_4_ = (HWND)((ulonglong)uVar29 >> 0x20);
    *pWVar25 = L'\0';
    if ((HKEY)HVar16.unused != (HKEY)0x0) {
      param_1.unused = 0x3ff;
      if ((HWND)local_28.dwHighDateTime == (HWND)0x0) {
        LVar11 = RegEnumValueW((HKEY)HVar16.unused,(DWORD)uVar29,pWVar25,(LPDWORD)&param_1,
                               (LPDWORD)0x0,(LPDWORD)0x0,(LPBYTE)0x0,(LPDWORD)0x0);
        if (LVar11 != 0) {
          local_8 = (HWND)0x1;
        }
      }
      else {
        RegEnumKeyW((HKEY)HVar16.unused,(DWORD)uVar29,pWVar25,0x3ff);
      }
LAB_00402621:
      *(undefined2 *)(&DAT_0042a7fe + iVar20) = 0;
      goto LAB_00402628;
    }
    goto LAB_0040295a;
  case 0x36:
    pvVar12 = (HANDLE)FUN_00406649((ushort *)pWVar25);
    if (pvVar12 != (HANDLE)0x0) goto LAB_00402017;
    break;
  case 0x37:
    pWVar21 = FUN_00402dd2(0xffffffed);
    HVar16.unused = FUN_004061d9(pWVar21,(DWORD)local_34[1],(DWORD)local_2c);
    if ((HWND)HVar16.unused == (HWND)0xffffffff) goto LAB_00402957;
LAB_00402664:
LAB_00402bd0:
    FUN_00406630(pWVar25,HVar16.unused);
    break;
  case 0x38:
  case 0x44:
    local_18._4_4_ = local_2c;
    if (local_2c == (HWND)0x0) {
      if (local_38 == 0x38) {
        FUN_00402dd2(0x21);
        FUN_0040670b((LPCWSTR)&DAT_0040b5f8,&DAT_0040adf8,0x400);
        param_1.unused = lstrlenA(&DAT_0040adf8);
      }
      else {
        pWVar21 = FUN_00402dd2(0x11);
        iVar20 = lstrlenW(pWVar21);
        param_1.unused = iVar20 * 2;
      }
    }
    else {
      _DAT_0040adf8 = FUN_00402db0(1);
      param_1.unused = (local_38 != 0x38) + 1;
      local_48 = extraout_EDX;
    }
    if ((*pWVar25 != L'\0') &&
       (((pvVar12 = (HANDLE)FUN_00406649((ushort *)pWVar25),
         local_38 == 0x38 || local_18._4_4_ != (HWND)0x0 ||
         ((HWND)local_28.dwLowDateTime == (HWND)0x0)) ||
        (iVar20 = FUN_004062ba(pvVar12,(int)pvVar12), -1 < iVar20)))) {
      pWVar13 = (LPWSTR)FUN_0040628b(pvVar12,&DAT_0040adf8,param_1.unused);
      goto LAB_004015d9;
    }
    goto LAB_0040295a;
  case 0x39:
  case 0x45:
    local_c = (HWND)0x0;
    local_50[0] = (FARPROC)0x2;
    uVar29 = FUN_00402db0(2);
    local_18._4_4_ = (HWND)((ulonglong)uVar29 >> 0x20);
    local_48 = (LPCWSTR)uVar29;
    if ((int)local_48 < 1) break;
    if (0x3ff < (int)local_48) {
      local_48 = (LPCWSTR)0x3ff;
    }
    if (*pWVar25 != L'\0') {
      local_40._4_4_ = 0;
      local_1c = (HWND)FUN_00406649((ushort *)pWVar25);
      if (0 < (int)local_48) {
        do {
          if (local_38 == 0x39) {
            BVar14 = ReadFile(local_1c,(LPVOID)((int)&param_1.unused + 2),2 - local_28.dwLowDateTime
                              ,(LPDWORD)&local_44,(LPOVERLAPPED)0x0);
            if ((BVar14 != 0) && (local_44 != (FARPROC)0x0)) {
              local_54.unused._2_2_ = (undefined2)((uint)BVar14 >> 0x10);
              local_54.unused._0_2_ = (ushort)param_1.unused._2_1_;
              local_50[0] = local_44;
              if ((HWND)local_28.dwLowDateTime == (HWND)0x0) {
                iVar20 = MultiByteToWideChar(0,8,(LPCSTR)((int)&param_1.unused + 2),(int)local_44,
                                             (LPWSTR)&local_54,1);
                if (iVar20 == 0) {
                  iVar20 = -(int)local_50[0];
                  do {
                    local_44 = local_44 + -1;
                    local_54.unused = 0xfffd;
                    if (local_44 == (FARPROC)0x0) break;
                    local_50[0] = local_50[0] + -1;
                    iVar20 = iVar20 + 1;
                    SetFilePointer(local_1c,iVar20,(PLONG)0x0,1);
                    iVar15 = MultiByteToWideChar(0,8,(LPCSTR)((int)&param_1.unused + 2),
                                                 (int)local_44,(LPWSTR)&local_54,1);
                  } while (iVar15 == 0);
                }
                goto LAB_00402830;
              }
LAB_00402866:
              FUN_00406630(local_10,local_54.unused & 0xffff);
              goto LAB_00402c5f;
            }
            break;
          }
          if (((HWND)local_28.dwLowDateTime == (HWND)0x0) && (local_c == (HWND)0x0)) {
            iVar20 = FUN_004062ba(local_1c,0);
            if (iVar20 < 0) break;
          }
          iVar20 = FUN_0040625c(local_1c,&local_54,2);
          if (iVar20 == 0) break;
LAB_00402830:
          if ((HWND)local_28.dwLowDateTime != (HWND)0x0) goto LAB_00402866;
          WVar2 = (WCHAR)local_54.unused;
          if ((local_40._4_2_ == L'\r') || (local_40._4_2_ == L'\n')) {
            if ((local_40._4_2_ == WVar2) || ((WVar2 != L'\r' && (WVar2 != L'\n')))) {
              SetFilePointer(local_1c,-(int)local_50[0],(PLONG)0x0,1);
            }
            else {
              local_10[(int)local_c] = WVar2;
              local_c = (HWND)((int)local_c + 1);
            }
            break;
          }
          iVar20 = (int)local_c + 1;
          local_10[(int)local_c] = WVar2;
          local_c = (HWND)iVar20;
          if ((WVar2 == L'\0') || (local_40._4_4_ = local_54.unused, (int)local_48 <= iVar20))
          break;
        } while( true );
      }
    }
    bVar27 = local_c == (HWND)0x0;
    local_10[(int)local_c] = L'\0';
    goto LAB_004015db;
  case 0x3a:
    if (*pWVar25 != L'\0') {
      uVar29 = FUN_00402db0(2);
      local_18._4_4_ = (HWND)((ulonglong)uVar29 >> 0x20);
      lDistanceToMove = (LONG)uVar29;
      lpDistanceToMoveHigh = (PLONG)0x0;
      pvVar12 = (HANDLE)FUN_00406649((ushort *)pWVar25);
      HVar16.unused =
           SetFilePointer(pvVar12,lDistanceToMove,lpDistanceToMoveHigh,local_28.dwLowDateTime);
      if (-1 < (int)local_34[1]) {
LAB_00402bcd:
        pWVar25 = local_10;
        goto LAB_00402bd0;
      }
    }
    break;
  case 0x3b:
    pvVar12 = (HANDLE)FUN_00406649((ushort *)pWVar25);
    if (pvVar12 != (HANDLE)0x0) {
      FindClose(pvVar12);
    }
    break;
  case 0x3c:
    pvVar12 = (HANDLE)FUN_00406649((ushort *)local_10);
    if ((pvVar12 != (HANDLE)0x0) && (BVar14 = FindNextFileW(pvVar12,&local_2e0), BVar14 != 0)) {
LAB_0040296f:
      pWVar22 = local_2e0.cFileName;
      goto LAB_00402ac0;
    }
    goto LAB_00402928;
  case 0x3d:
    pWVar21 = FUN_00402dd2(2);
    pvVar12 = FindFirstFileW(pWVar21,&local_2e0);
    if (pvVar12 != (HANDLE)0xffffffff) {
      FUN_00406630(local_10,pvVar12);
      goto LAB_0040296f;
    }
    *local_10 = L'\0';
LAB_00402957:
    *pWVar25 = L'\0';
LAB_0040295a:
    local_8 = (HWND)0x1;
    break;
  case 0x3e:
    DVar26 = 0xfffffd66;
    pFVar17 = (FARPROC)FUN_00402dd2(0xfffffff0);
    local_44 = pFVar17;
    iVar20 = FUN_0040602f((ushort *)pFVar17);
    if (iVar20 == 0) {
      FUN_00402dd2(0xffffffed);
    }
    FUN_004061b4((LPCWSTR)pFVar17);
    param_1.unused = FUN_004061d9((LPCWSTR)pFVar17,0x40000000,2);
    if (param_1.unused != -1) {
      local_40._4_4_ = (int)local_34[1];
      if (local_2c != (HWND)0x0) {
        local_48 = DAT_00429a74;
        hMem = GlobalAlloc(0x40,(SIZE_T)DAT_00429a74);
        if (hMem != (HGLOBAL)0x0) {
          FUN_00403657(0);
          FUN_00403641(hMem,(DWORD)local_48);
          pWVar25 = GlobalAlloc(0x40,(SIZE_T)local_2c);
          local_18._4_4_ = (HWND)pWVar25;
          if (pWVar25 != (LPCWSTR)0x0) {
            FUN_004033d0((DWORD)local_34[1],(HANDLE)0x0,pWVar25,(DWORD)local_2c);
            for (; (char)*pWVar25 != '\0'; pWVar25 = (LPCWSTR)((int)(pWVar25 + 4) + (int)local_40))
            {
              local_40._0_4_ = *(int *)pWVar25;
              FUN_00406194((undefined1 *)(*(int *)(pWVar25 + 2) + (int)hMem),(int)(pWVar25 + 4),
                           (int)local_40);
            }
            GlobalFree(local_18._4_4_);
          }
          FUN_0040628b((HANDLE)param_1.unused,hMem,(DWORD)local_48);
          GlobalFree(hMem);
          local_40._4_4_ = -1;
        }
      }
      DVar26 = FUN_004033d0(local_40._4_4_,(HANDLE)param_1.unused,(LPVOID)0x0,0);
      CloseHandle((HANDLE)param_1.unused);
    }
    iVar20 = -0xd;
    if ((int)DVar26 < 0) {
      iVar20 = -0x11;
      DeleteFileW((LPCWSTR)local_44);
      local_8 = (HWND)0x1;
    }
LAB_0040231d:
    FUN_00401423(iVar20);
    break;
  case 0x3f:
    uVar29 = FUN_00402db0(0);
    local_18._4_4_ = (HWND)((ulonglong)uVar29 >> 0x20);
    uVar30 = (uint)uVar29;
    if (DAT_00429a8c <= uVar30) goto LAB_0040295a;
    iVar20 = uVar30 * 0x818 + DAT_00429a88;
    if (-1 < (int)local_2c) {
      HVar16.unused = *(int *)(iVar20 + (int)local_2c * 4);
      if (local_2c != (HWND)0x0) goto LAB_00402bcd;
      pWVar22 = (WCHAR *)(iVar20 + 0x18);
      pWVar25 = local_10;
      goto LAB_00402ac0;
    }
    local_2c = (HWND)(-1 - (int)local_2c);
    if (local_2c == (HWND)0x0) {
      FUN_00406726((LPWSTR)(iVar20 + 0x18),local_28.dwHighDateTime);
      uVar29 = CONCAT44(local_18._4_4_,local_34[1]);
      *(byte *)(iVar20 + 9) = *(byte *)(iVar20 + 9) | 1;
    }
    else {
      uVar29 = FUN_00402db0(1);
    }
    local_18._4_4_ = (HWND)((ulonglong)uVar29 >> 0x20);
    local_34[1] = (HWND)uVar29;
    *(HWND *)(iVar20 + (int)local_2c * 4) = local_34[1];
    if ((HWND)local_28.dwLowDateTime != (HWND)0x0) {
      FUN_0040117d(uVar30);
    }
    break;
  case 0x40:
    uVar29 = FUN_00402db0(0);
    local_18._4_4_ = (HWND)((ulonglong)uVar29 >> 0x20);
    uVar30 = (uint)uVar29;
    if (0x1f < uVar30) goto LAB_0040295a;
    if ((HWND)local_28.dwLowDateTime == (HWND)0x0) {
      if (local_2c == (HWND)0x0) {
        FUN_00406726(local_10,*(int *)(DAT_00429a70 + 0x94 + uVar30 * 4));
      }
      else {
        *(HWND *)(DAT_00429a70 + 0x94 + uVar30 * 4) = local_34[1];
      }
    }
    else {
      if (local_2c == (HWND)0x0) {
        HVar16.unused = FUN_004012e2(0);
        goto LAB_00402bcd;
      }
      FUN_00401299(uVar30);
      FUN_004011ef(0,0);
    }
    break;
  case 0x41:
    if ((HWND)local_28.dwLowDateTime == (HWND)0x0) {
      pFVar17 = FUN_00406add(5);
      pWVar25 = FUN_00402dd2(0x22);
      if (((pFVar17 == (FARPROC)0x0) ||
          (HVar18 = IIDFromString(pWVar25,(LPIID)local_64), HVar18 < 0)) ||
         (iVar20 = (*pFVar17)(local_64,local_28.dwLowDateTime,0,&param_1), iVar20 < 0)) {
        local_8 = (HWND)0x1;
        *local_10 = L'\0';
      }
      else {
        FUN_004066e9(local_10,(LPCWSTR)param_1.unused);
        CoTaskMemFree((LPVOID)param_1.unused);
      }
    }
    else if ((HWND)local_28.dwLowDateTime == (HWND)0x1) {
      uVar29 = FUN_00402db0(2);
      local_18._4_4_ = (HWND)((ulonglong)uVar29 >> 0x20);
      puVar23 = (undefined4 *)uVar29;
      uVar29 = FUN_00402db0(4);
      local_18._4_4_ = (HWND)((ulonglong)uVar29 >> 0x20);
      param_1.unused = 0;
      if (puVar23 == (undefined4 *)0x0) {
        puVar23 = &DAT_00429ae0;
      }
      FUN_00406194((undefined1 *)&param_1,((uint)uVar29 >> 0x18) + (int)puVar23,(uint)uVar29 & 0xff)
      ;
      HVar16 = param_1;
      goto LAB_00402bcd;
    }
    break;
  case 0x43:
    SendMessageW(DAT_00429a68,0xb,DAT_00424f50 & (uint)local_34[0],0);
    if (local_34[0] != (HWND)0x0) {
      InvalidateRect(local_c,(RECT *)0x0,0);
    }
  }
switchD_0040148a_caseD_42:
  _DAT_00429ae8 = (int)&local_8->unused + _DAT_00429ae8;
LAB_00402c5f:
  local_34[0] = (HWND)0x0;
switchD_0040148a_caseD_2:
  return local_34[0];
}



/* ===== FUN_00402db0 @ 00402db0 size=34 ===== */

void __cdecl FUN_00402db0(int param_1)

{
  ushort *puVar1;
  
  puVar1 = (ushort *)FUN_00406726((LPWSTR)0x0,*(int *)(DAT_0040ce54 + param_1 * 4));
  FUN_00406649(puVar1);
  return;
}



/* ===== FUN_00402dd2 @ 00402dd2 size=64 ===== */

LPCWSTR FUN_00402dd2(uint param_1)

{
  uint uVar1;
  LPCWSTR pWVar2;
  
  uVar1 = param_1;
  if ((int)param_1 < 0) {
    uVar1 = -param_1;
  }
  pWVar2 = (LPCWSTR)FUN_00406726((LPWSTR)(&DAT_0040a5f8 + ((int)uVar1 >> 4) * 0x800),
                                 *(int *)(DAT_0040ce54 + (uVar1 & 0xf) * 4));
  if ((int)param_1 < 0) {
    FUN_00406997(pWVar2);
  }
  return pWVar2;
}



/* ===== FUN_00402e12 @ 00402e12 size=56 ===== */

uint FUN_00402e12(HKEY param_1)

{
  uint uVar1;
  LPCWSTR pWVar2;
  uint uVar3;
  LSTATUS LVar4;
  HKEY *ppHVar5;
  
  ppHVar5 = &param_1;
  uVar1 = (uint)param_1 | 0x100020;
  pWVar2 = FUN_00402dd2(0x22);
  uVar3 = FUN_00402e4a(*(int *)(DAT_0040ce54 + 4));
  LVar4 = FUN_00406556(uVar3,pWVar2,uVar1,ppHVar5);
  return ~-(uint)(LVar4 != 0) & (uint)param_1;
}



/* ===== FUN_00402e4a @ 00402e4a size=24 ===== */

int FUN_00402e4a(int param_1)

{
  if (-1 < param_1) {
    param_1 = DAT_00429ae4 + -0x7fffffff + param_1;
  }
  return param_1;
}



/* ===== FUN_00402e62 @ 00402e62 size=46 ===== */

uint FUN_00402e62(int param_1,LPCWSTR param_2,HKEY param_3)

{
  uint uVar1;
  uint uVar2;
  LSTATUS LVar3;
  HKEY *ppHVar4;
  
  ppHVar4 = &param_3;
  uVar1 = (uint)param_3 | 0x100020;
  uVar2 = FUN_00402e4a(param_1);
  LVar3 = FUN_00406584(uVar2,param_2,uVar1,ppHVar4);
  return ~-(uint)(LVar3 != 0) & (uint)param_3;
}



/* ===== FUN_00402e90 @ 00402e90 size=69 ===== */

LSTATUS FUN_00402e90(int param_1,LPCWSTR param_2,uint param_3)

{
  LSTATUS LVar1;
  uint uVar2;
  HKEY pHVar3;
  uint *puVar4;
  
  if (*param_2 == L'\0') {
    LVar1 = 0x3eb;
  }
  else {
    param_3 = param_3 | 0x100020;
    puVar4 = &param_3;
    uVar2 = FUN_00402e4a(param_1);
    pHVar3 = (HKEY)FUN_004064d5(uVar2,puVar4);
    if (pHVar3 == (HKEY)0x0) {
      LVar1 = 6;
    }
    else {
      LVar1 = FUN_00402ed5(pHVar3,param_2,param_3);
    }
  }
  return LVar1;
}



/* ===== FUN_00402ed5 @ 00402ed5 size=234 ===== */

LSTATUS FUN_00402ed5(HKEY param_1,LPCWSTR param_2,uint param_3)

{
  LSTATUS LVar1;
  FARPROC pFVar2;
  WCHAR local_218 [262];
  DWORD local_c;
  HKEY local_8;
  
  LVar1 = FUN_00406556((uint)param_1,param_2,CONCAT31((int3)((param_3 & 0x300) >> 8),9),&local_8);
  if (LVar1 == 0) {
    if ((param_3 & 2) != 0) {
      local_c = 0;
      LVar1 = RegEnumValueW(local_8,0,local_218,&local_c,(LPDWORD)0x0,(LPDWORD)0x0,(LPBYTE)0x0,
                            (LPDWORD)0x0);
      if (LVar1 != 0x103) {
LAB_00402f9d:
        RegCloseKey(local_8);
        return 0x3eb;
      }
    }
    do {
      LVar1 = RegEnumKeyW(local_8,0,local_218,0x105);
      if (LVar1 != 0) break;
      if ((param_3 & 1) != 0) goto LAB_00402f9d;
      LVar1 = FUN_00402ed5(local_8,local_218,param_3);
    } while (LVar1 == 0);
    RegCloseKey(local_8);
    pFVar2 = FUN_00406add(3);
    if (pFVar2 == (FARPROC)0x0) {
      LVar1 = RegDeleteKeyW(param_1,param_2);
    }
    else {
      LVar1 = (*pFVar2)(param_1,param_2,param_3 & 0x300,0);
    }
  }
  return LVar1;
}



/* ===== FUN_00402fbf @ 00402fbf size=127 ===== */

undefined4 FUN_00402fbf(HWND param_1,int param_2)

{
  undefined4 uVar1;
  wchar_t *pwVar2;
  WCHAR local_84 [64];
  
  if (param_2 == 0x110) {
    SetTimer(param_1,1,0xfa,(TIMERPROC)0x0);
    param_2 = 0x113;
  }
  if (param_2 == 0x113) {
    uVar1 = FUN_0040303e();
    pwVar2 = u_unpacking_data___d___0040a054;
    if (DAT_00429a70 == 0) {
      pwVar2 = u_verifying_installer___d___0040a020;
    }
    wsprintfW(local_84,pwVar2,uVar1);
    SetWindowTextW(param_1,local_84);
    SetDlgItemTextW(param_1,0x406,local_84);
  }
  return 0;
}



/* ===== FUN_0040303e @ 0040303e size=28 ===== */

void FUN_0040303e(void)

{
  uint nNumber;
  
  nNumber = DAT_00418ef0;
  if (DAT_00420f04 <= DAT_00418ef0) {
    nNumber = DAT_00420f04;
  }
  MulDiv(nNumber,100,DAT_00420f04);
  return;
}



/* ===== FUN_0040305a @ 0040305a size=162 ===== */

void __cdecl FUN_0040305a(int param_1)

{
  DWORD DVar1;
  undefined4 uVar2;
  WCHAR local_84 [64];
  
  if (param_1 == 0) {
    if (DAT_00420f00 == (HWND)0x0) {
      DVar1 = GetTickCount();
      if (DAT_00429a6c < DVar1) {
        if (DAT_00429a68 == 0) {
          DAT_00420f00 = CreateDialogParamW(DAT_00429a60,(LPCWSTR)0x6f,(HWND)0x0,FUN_00402fbf,0);
          ShowWindow(DAT_00420f00,5);
        }
        else if (((byte)DAT_00429b14 & 1) != 0) {
          uVar2 = FUN_0040303e();
          wsprintfW(local_84,u______d___0040a080,uVar2);
          FUN_0040576e(0,local_84);
        }
      }
    }
    else {
      FUN_00406b19(0);
    }
  }
  else {
    if (DAT_00420f00 != (HWND)0x0) {
      DestroyWindow(DAT_00420f00);
    }
    DAT_00420f00 = (HWND)0x0;
  }
  return;
}



/* ===== FUN_004030fc @ 004030fc size=724 ===== */

wchar_t * FUN_004030fc(uint param_1)

{
  DWORD DVar1;
  HANDLE hFile;
  LPCWSTR pWVar2;
  uint uVar3;
  uint uVar4;
  int iVar5;
  undefined4 *puVar6;
  int *piVar7;
  uint uVar8;
  WCHAR local_234 [260];
  uint local_2c;
  int local_28;
  int local_24;
  int local_20;
  int local_1c;
  SIZE_T local_18;
  uint local_14;
  int local_10;
  uint local_c;
  uint local_8;
  
  local_8 = 0;
  local_10 = 0;
  local_c = 0;
  DVar1 = GetTickCount();
  DAT_00429a6c = DVar1 + 1000;
  GetModuleFileNameW((HMODULE)0x0,(LPWSTR)&DAT_00437800,0x400);
  while (hFile = (HANDLE)FUN_004061d9((LPCWSTR)&DAT_00437800,0x80000000,3), DAT_0040a018 = hFile,
        hFile == (HANDLE)0xffffffff) {
    DVar1 = GetLastError();
    if ((DVar1 != 0x20) || (local_c = local_c + 1, 6 < local_c)) {
      return u_Error_launching_installer_0040a2b8;
    }
    Sleep(0xfa);
  }
  FUN_004066e9((LPWSTR)&DAT_00435800,(LPCWSTR)&DAT_00437800);
  pWVar2 = FUN_00406004((LPCWSTR)&DAT_00435800);
  FUN_004066e9((LPWSTR)&DAT_00438000,pWVar2);
  uVar3 = GetFileSize(hFile,(LPDWORD)0x0);
  DAT_00420f04 = uVar3;
  for (; uVar3 != 0; uVar3 = uVar3 - uVar8) {
    uVar4 = (-(uint)(DAT_00429a74 != 0) & 0x7e00) + 0x200;
    uVar8 = uVar3;
    if (uVar4 <= uVar3) {
      uVar8 = uVar4;
    }
    iVar5 = FUN_00403641(&DAT_00418ef8,uVar8);
    if (iVar5 == 0) {
      FUN_0040305a(1);
      goto LAB_00403381;
    }
    if (DAT_00429a74 == 0) {
      FUN_00406194((undefined1 *)&local_2c,0x418ef8,0x1c);
      if (((((local_2c & 0xfffffff0) == 0) && (local_28 == -0x21524111)) && (local_1c == 0x74736e49)
          ) && ((local_20 == 0x74666f73 && (local_24 == 0x6c6c754e)))) {
        param_1 = param_1 | local_2c;
        DAT_00429b00 = DAT_00429b00 | param_1 & 2;
        DAT_00429a74 = DAT_00418ef0;
        if (uVar3 < local_14) goto LAB_00403381;
        if (((param_1 & 8) == 0) && ((param_1 & 4) != 0)) break;
        local_10 = local_10 + 1;
        uVar3 = local_14 - 4;
        if (uVar3 < uVar8) {
          uVar8 = uVar3;
        }
      }
    }
    else if ((param_1 & 2) == 0) {
      FUN_0040305a(0);
    }
    if (uVar3 < DAT_00420f04) {
      local_8 = FUN_00406bca(local_8,&DAT_00418ef8,uVar8);
    }
    DAT_00418ef0 = DAT_00418ef0 + uVar8;
  }
  FUN_0040305a(1);
  if (DAT_00429a74 != 0) {
    if (local_10 != 0) {
      FUN_00403657(DAT_00418ef0);
      iVar5 = FUN_00403641(&param_1,4);
      if ((iVar5 == 0) || (local_8 != param_1)) goto LAB_00403381;
    }
    puVar6 = GlobalAlloc(0x40,local_18);
    FUN_00406c38(0x40ce68);
    FUN_00406208(local_234,(LPCWSTR)&DAT_00436800);
    DAT_0040a01c = CreateFileW(local_234,0xc0000000,0,(LPSECURITY_ATTRIBUTES)0x0,2,0x4000100,
                               (HANDLE)0x0);
    if (DAT_0040a01c == (HANDLE)0xffffffff) {
      return u_Error_writing_temporary_file__Ma_0040a230;
    }
    DAT_00420f08 = FUN_00403657(DAT_00429a74 + 0x1c);
    DAT_00420efc = (DAT_00420f08 - (~local_2c & 4)) + -0x1c + local_14;
    DVar1 = FUN_004033d0(0xffffffff,(HANDLE)0x0,puVar6,local_18);
    if (DVar1 == local_18) {
      DAT_00429a78 = *puVar6;
      if ((local_2c & 1) != 0) {
        DAT_00429a7c = DAT_00429a7c + 1;
      }
      piVar7 = puVar6 + 0x11;
      iVar5 = 8;
      DAT_00429a70 = puVar6;
      do {
        piVar7 = piVar7 + -2;
        *piVar7 = *piVar7 + (int)puVar6;
        iVar5 = iVar5 + -1;
      } while (iVar5 != 0);
      puVar6[0xf] = DAT_00420ef8;
      FUN_00406194(&DAT_00429a80,(int)(puVar6 + 1),0x40);
      return (wchar_t *)0x0;
    }
  }
LAB_00403381:
  return u_Installer_integrity_check_has_fa_0040a098;
}



/* ===== FUN_004033d0 @ 004033d0 size=264 ===== */

DWORD FUN_004033d0(DWORD param_1,HANDLE param_2,LPVOID param_3,DWORD param_4)

{
  DWORD DVar1;
  int iVar2;
  BOOL BVar3;
  DWORD local_8;
  
  if (-1 < (int)param_1) {
    DAT_00420ef8 = param_1 + DAT_00429ab8;
    SetFilePointer(DAT_0040a01c,DAT_00420ef8,(PLONG)0x0,0);
  }
  DVar1 = FUN_004034d8(4);
  if ((int)DVar1 < 0) {
    return DVar1;
  }
  iVar2 = FUN_0040625c(DAT_0040a01c,&param_1,4);
  if (iVar2 != 0) {
    DAT_00420ef8 = DAT_00420ef8 + 4;
    DVar1 = FUN_004034d8(param_1);
    if ((int)DVar1 < 0) goto LAB_004034d2;
    if (param_3 == (LPVOID)0x0) {
      param_3 = (LPVOID)0x0;
      for (; 0 < (int)param_1; param_1 = param_1 - local_8) {
        local_8 = param_1;
        if (0x3fff < (int)param_1) {
          local_8 = 0x4000;
        }
        iVar2 = FUN_0040625c(DAT_0040a01c,&DAT_00414ef0,local_8);
        if (iVar2 == 0) goto LAB_004034c2;
        iVar2 = FUN_0040628b(param_2,&DAT_00414ef0,local_8);
        if (iVar2 == 0) {
          DVar1 = 0xfffffffe;
          break;
        }
        DAT_00420ef8 = DAT_00420ef8 + local_8;
        DVar1 = DVar1 + local_8;
      }
      goto LAB_004034d2;
    }
    DVar1 = param_1;
    if ((int)param_4 <= (int)param_1) {
      DVar1 = param_4;
    }
    BVar3 = ReadFile(DAT_0040a01c,param_3,DVar1,&local_8,(LPOVERLAPPED)0x0);
    if (BVar3 != 0) {
      DAT_00420ef8 = DAT_00420ef8 + local_8;
      DVar1 = local_8;
      goto LAB_004034d2;
    }
  }
LAB_004034c2:
  DVar1 = 0xfffffffd;
LAB_004034d2:
  return DVar1;
}



/* ===== FUN_004034d8 @ 004034d8 size=361 ===== */

/* WARNING: Type propagation algorithm not settling */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_004034d8(int param_1)

{
  DWORD DVar1;
  int iVar2;
  undefined *puVar3;
  
  iVar2 = (DAT_00420ef8 - DAT_0040ce60) + param_1;
  DVar1 = GetTickCount();
  DAT_00429a6c = DVar1 + 500;
  if (0 < iVar2) {
    FUN_00403657(DAT_00420f08);
    SetFilePointer(DAT_0040a01c,DAT_0040ce60,(PLONG)0x0,0);
    DAT_00418ef0 = 0;
    DAT_00420f04 = iVar2;
    do {
      DVar1 = 0x4000;
      if (DAT_00420efc - DAT_00420f08 < 0x4001) {
        DVar1 = DAT_00420efc - DAT_00420f08;
      }
      iVar2 = FUN_00403641(&DAT_00414ef0,DVar1);
      if (iVar2 == 0) {
        return 0xffffffff;
      }
      DAT_00420f08 = DAT_00420f08 + DVar1;
      _DAT_0040ce80 = &DAT_00414ef0;
      DAT_0040ce84 = DVar1;
      do {
        if ((DAT_00429a70 != 0) && (DAT_00429b00 == 0)) {
          DAT_00418ef0 = DAT_0040ce60 + ((DAT_00420f04 - DAT_00420ef8) - param_1);
          FUN_0040305a(0);
        }
        DAT_0040ce88 = &DAT_0040cef0;
        _DAT_0040ce8c = 0x8000;
        iVar2 = FUN_00406c58((SIZE_T *)&DAT_0040ce68);
        if (iVar2 < 0) {
          return 0xfffffffd;
        }
        puVar3 = DAT_0040ce88 + -0x40cef0;
        if (puVar3 == (undefined *)0x0) {
          if (DAT_0040ce84 != 0) {
            return 0xfffffffd;
          }
          if (DVar1 == 0) {
            return 0xfffffffd;
          }
          break;
        }
        iVar2 = FUN_0040628b(DAT_0040a01c,&DAT_0040cef0,(DWORD)puVar3);
        if (iVar2 == 0) {
          return 0xfffffffe;
        }
        DAT_0040ce60 = DAT_0040ce60 + (int)puVar3;
      } while (DAT_0040ce84 != 0);
    } while (0 < (DAT_00420ef8 - DAT_0040ce60) + param_1);
    SetFilePointer(DAT_0040a01c,DAT_00420ef8,(PLONG)0x0,0);
  }
  FUN_0040305a(1);
  return 0;
}



/* ===== FUN_00403641 @ 00403641 size=22 ===== */

void FUN_00403641(LPVOID param_1,DWORD param_2)

{
  FUN_0040625c(DAT_0040a018,param_1,param_2);
  return;
}



/* ===== FUN_00403657 @ 00403657 size=23 ===== */

void FUN_00403657(LONG param_1)

{
  SetFilePointer(DAT_0040a018,param_1,(PLONG)0x0,0);
  return;
}



/* ===== FUN_0040366e @ 0040366e size=49 ===== */

void FUN_0040366e(void)

{
  int iVar1;
  
  FUN_00406997((LPCWSTR)&DAT_00436800);
  iVar1 = FUN_0040602f((ushort *)&DAT_00436800);
  if (iVar1 == 0) {
    return;
  }
  FUN_00405fb8((LPCWSTR)&DAT_00436800);
  FUN_00405c97((LPCWSTR)&DAT_00436800);
  FUN_00406208((LPWSTR)&DAT_00436000,(LPCWSTR)&DAT_00436800);
  return;
}



/* ===== entry @ 0040369f size=1578 ===== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void entry(void)

{
  ushort uVar1;
  bool bVar2;
  BOOL BVar3;
  FARPROC pFVar4;
  int iVar5;
  LPWSTR pWVar6;
  short *psVar7;
  LPCWSTR pWVar8;
  WCHAR *pWVar9;
  int *piVar10;
  undefined3 extraout_var;
  undefined *puVar11;
  HANDLE pvVar12;
  WCHAR *pWVar13;
  char *lpString;
  WCHAR WVar14;
  DWORD DVar15;
  HANDLE *TokenHandle;
  int iStack_3f8;
  uint local_3f4;
  wchar_t *local_3f0;
  UINT local_3e8;
  HANDLE pvStack_3e4;
  _TOKEN_PRIVILEGES _Stack_3e0;
  _OSVERSIONINFOW local_3d0;
  uint local_2bc;
  undefined4 local_2b8;
  SHFILEINFOW SStack_2b4;
  
  local_3e8 = 0;
  local_3f0 = u_Error_writing_temporary_file__Ma_0040a230;
  local_3f4 = 0;
  SetErrorMode(0x8001);
  local_3d0.szCSDVersion[0] = L'\0';
  local_3d0.szCSDVersion[1] = L'\0';
  local_2bc = 0;
  local_2b8 = 0;
  local_3d0.dwOSVersionInfoSize = 0x11c;
  BVar3 = GetVersionExW(&local_3d0);
  if (BVar3 == 0) {
    local_3d0.dwOSVersionInfoSize = 0x114;
    GetVersionExW(&local_3d0);
    local_2b8._0_3_ = CONCAT12(4,(undefined2)local_2b8);
    local_2bc = CONCAT22(local_2bc._2_2_,
                         ~-(ushort)(local_3d0.szCSDVersion[0] != L'S') &
                         local_3d0.szCSDVersion[0xd] + L'￐');
  }
  if (local_3d0.dwMajorVersion < 10) {
    local_3d0.dwBuildNumber = local_3d0.dwBuildNumber & 0xffff;
  }
  _DAT_00429b18 = local_3d0.dwBuildNumber;
  _DAT_00429b1c =
       (uint)CONCAT11((undefined1)local_3d0.dwMajorVersion,(undefined1)local_3d0.dwMinorVersion) <<
       0x10 | (local_2bc & 0xff) << 8 | local_2b8 >> 0x10 & 0xff;
  if ((CONCAT11((undefined1)local_3d0.dwMajorVersion,(undefined1)local_3d0.dwMinorVersion) != 0x600)
     && (pFVar4 = FUN_00406add(0), pFVar4 != (FARPROC)0x0)) {
    (*pFVar4)(0xc00);
  }
  lpString = "UXTHEME";
  do {
    FUN_00406a6d(lpString);
    iVar5 = lstrlenA(lpString);
    lpString = lpString + iVar5 + 1;
  } while (*lpString != '\0');
  FUN_00406add(0xc);
  DAT_00429a64 = FUN_00406add(10);
  pFVar4 = FUN_00406add(8);
  if ((pFVar4 != (FARPROC)0x0) && (iVar5 = (*pFVar4)(0x1e), iVar5 != 0)) {
    _DAT_00429b1c = _DAT_00429b1c | 0x80;
  }
  InitCommonControls();
  DAT_00429b20 = OleInitialize((LPVOID)0x0);
  SHGetFileInfoW((LPCWSTR)&DAT_00420f0c,0,&SStack_2b4,0x2b4,0);
  FUN_004066e9((LPWSTR)&DAT_00428a60,u_NSIS_Error_0040a378);
  pWVar6 = GetCommandLineW();
  FUN_004066e9(&DAT_00434000,pWVar6);
  DAT_00429a60 = 0x400000;
  psVar7 = &DAT_00434000;
  WVar14 = L' ';
  if (DAT_00434000 == 0x22) {
    psVar7 = (short *)&DAT_00434002;
    WVar14 = L'\"';
  }
  pWVar8 = (LPCWSTR)FUN_00405fe5(psVar7,WVar14);
  pWVar6 = CharNextW(pWVar8);
  pWVar9 = pWVar6;
  while( true ) {
    WVar14 = *pWVar9;
    if (WVar14 == L'\0') break;
    while (WVar14 == L' ') {
      pWVar9 = pWVar9 + 1;
      WVar14 = *pWVar9;
    }
    iStack_3f8._0_2_ = L' ';
    if (*pWVar9 == L'\"') {
      pWVar9 = pWVar9 + 1;
      iStack_3f8._0_2_ = L'\"';
    }
    pWVar13 = pWVar9;
    if (*pWVar9 == L'/') {
      pWVar13 = pWVar9 + 1;
      if ((*pWVar13 == L'S') && ((pWVar9[2] == L' ' || (pWVar9[2] == L'\0')))) {
        DAT_00429b00 = 1;
      }
      if (((*(int *)pWVar13 == CONCAT22(DAT_0040a36e,DAT_0040a36c)) &&
          (*(uint *)(pWVar9 + 3) == (CONCAT22(DAT_0040a372,DAT_0040a370) | (int)DAT_0040a36e >> 0xf)
          )) && ((pWVar9[5] == L' ' || (pWVar9[5] == L'\0')))) {
        local_3f4 = 4;
      }
      if ((*(int *)(pWVar9 + -1) == CONCAT22(DAT_0040a362,DAT_0040a360)) &&
         (*(uint *)pWVar13 == (CONCAT22(DAT_0040a366,DAT_0040a364) | (int)DAT_0040a362 >> 0xf))) {
        pWVar9[-1] = L'\0';
        FUN_004066e9(&DAT_00434800,pWVar9 + 3);
        break;
      }
    }
    pWVar9 = (WCHAR *)FUN_00405fe5(pWVar13,(WCHAR)iStack_3f8);
    if (*pWVar9 == L'\"') {
      pWVar9 = pWVar9 + 1;
    }
  }
  GetTempPathW(0x400,(LPWSTR)&DAT_00436800);
  iVar5 = FUN_0040366e();
  if (iVar5 == 0) {
    GetWindowsDirectoryW((LPWSTR)&DAT_00436800,0x3fb);
    lstrcatW((LPWSTR)&DAT_00436800,u__Temp_0040a354);
    iVar5 = FUN_0040366e();
    if (iVar5 == 0) {
      iVar5 = FUN_00405cb4();
      if (iVar5 != 0) goto LAB_00403bf7;
      GetTempPathW(0x3fc,(LPWSTR)&DAT_00436800);
      lstrcatW((LPWSTR)&DAT_00436800,(LPCWSTR)&DAT_0040a34c);
      SetEnvironmentVariableW(u_TEMP_0040a340,(LPCWSTR)&DAT_00436800);
      SetEnvironmentVariableW((LPCWSTR)&DAT_0040a338,(LPCWSTR)&DAT_00436800);
      iVar5 = FUN_0040366e();
      if (iVar5 == 0) goto LAB_00403bf7;
    }
  }
  DeleteFileW((LPCWSTR)&DAT_00436000);
  local_3f0 = FUN_004030fc(local_3f4);
  if (local_3f0 != (wchar_t *)0x0) goto LAB_00403bf7;
  if (DAT_00429a7c != 0) {
    piVar10 = (int *)FUN_00405fe5(&DAT_00434000,L'\0');
    if ((int *)0x433fff < piVar10) {
      do {
        if ((*piVar10 == CONCAT22(DAT_0040a32e,DAT_0040a32c)) &&
           (piVar10[1] == (CONCAT22(DAT_0040a332,DAT_0040a330) | (int)DAT_0040a32e >> 0xf))) break;
        piVar10 = (int *)((int)piVar10 + -2);
      } while ((int *)0x433fff < piVar10);
    }
    local_3f0 = u_Error_launching_installer_0040a2b8;
    if (piVar10 < &DAT_00434000) {
      pvStack_3e4 = (HANDLE)FUN_00405cb4();
      iVar5 = lstrlenW((LPCWSTR)&DAT_00436800);
      FUN_004066e9((LPWSTR)&DAT_0042a000,pWVar6);
      if (DAT_00434800 == 0) {
        FUN_004066e9(&DAT_00434800,(LPCWSTR)&DAT_00435800);
      }
      uVar1 = 1;
      do {
        iStack_3f8 = 0;
        do {
          while( true ) {
            wsprintfW((LPWSTR)(&DAT_00436800 + iVar5 * 2),u__nsu_X_tmp_0040a314,(uint)uVar1);
            FUN_00406726((LPWSTR)&DAT_0042c800,*(int *)(DAT_00429a70 + 0x120));
            if (pvStack_3e4 == (HANDLE)0x0) {
              DVar15 = FUN_00405c97((LPCWSTR)&DAT_00436800);
            }
            else {
              DVar15 = FUN_00405c3d((LPCWSTR)&DAT_00436800);
            }
            if (DVar15 != 0) break;
            SetCurrentDirectoryW((LPCWSTR)&DAT_00436800);
            FUN_004064a9((LPCWSTR)&DAT_00436800,(LPCWSTR)0x0);
            BVar3 = CopyFileW((LPCWSTR)&DAT_00437800,(LPCWSTR)&DAT_0042c800,1);
            if (BVar3 == 0) goto LAB_00403bf7;
            FUN_004064a9((LPCWSTR)&DAT_0042c800,(LPCWSTR)0x0);
            FUN_00406726((LPWSTR)&DAT_0042d000,*(int *)(DAT_00429a70 + 0x124));
            pvVar12 = FUN_00405ccc((LPWSTR)&DAT_0042d000);
            if (pvVar12 != (HANDLE)0x0) {
              CloseHandle(pvVar12);
              local_3f0 = (wchar_t *)0x0;
              goto LAB_00403bf7;
            }
            if (iStack_3f8 != 0) goto LAB_00403bf7;
            puVar11 = FUN_00406a46((LPCWSTR)&DAT_0042c800);
            iStack_3f8 = 1;
            if (puVar11 != (undefined *)0x0) goto LAB_00403bf7;
          }
          DVar15 = GetFileAttributesW((LPCWSTR)&DAT_0042c800);
          if (((DVar15 & 0x400) != 0) || (BVar3 = DeleteFileW((LPCWSTR)&DAT_0042c800), BVar3 == 0))
          break;
          FUN_00405df5((LPCWSTR)&DAT_00436800,1);
          bVar2 = iStack_3f8 == 0;
          iStack_3f8 = iStack_3f8 + 1;
        } while (bVar2);
        uVar1 = uVar1 + 1;
      } while (uVar1 != 0);
      goto LAB_00403bf7;
    }
    *(undefined2 *)piVar10 = 0;
    pWVar8 = (LPCWSTR)(piVar10 + 2);
    bVar2 = FUN_004060c0(pWVar8);
    if (CONCAT31(extraout_var,bVar2) == 0) goto LAB_00403bf7;
    FUN_004066e9(&DAT_00434800,pWVar8);
    FUN_004066e9((LPWSTR)&DAT_00435000,pWVar8);
    local_3f0 = (wchar_t *)0x0;
  }
  DAT_00429b0c = -1;
  local_3e8 = FUN_00403dbb();
LAB_00403bf7:
  FUN_00403cc9();
  OleUninitialize();
  if (local_3f0 != (wchar_t *)0x0) {
    FUN_00405d49(local_3f0,0x200010);
                    /* WARNING: Subroutine does not return */
    ExitProcess(2);
  }
  if (DAT_00429af4 != 0) {
    TokenHandle = &pvStack_3e4;
    DVar15 = 0x28;
    pvVar12 = GetCurrentProcess();
    BVar3 = OpenProcessToken(pvVar12,DVar15,TokenHandle);
    if (BVar3 != 0) {
      LookupPrivilegeValueW
                ((LPCWSTR)0x0,u_SeShutdownPrivilege_0040a2ec,&_Stack_3e0.Privileges[0].Luid);
      _Stack_3e0.PrivilegeCount = 1;
      _Stack_3e0.Privileges[0].Attributes = 2;
      AdjustTokenPrivileges(pvStack_3e4,0,&_Stack_3e0,0,(PTOKEN_PRIVILEGES)0x0,(PDWORD)0x0);
    }
    pFVar4 = FUN_00406add(4);
    if (((pFVar4 != (FARPROC)0x0) && (iVar5 = (*pFVar4)(0,0,0,0x25,0x80040002), iVar5 == 0)) ||
       (BVar3 = ExitWindowsEx(2,0x80040002), BVar3 == 0)) {
      FUN_0040140b(9);
    }
  }
  if (DAT_00429b0c != -1) {
    local_3e8 = DAT_00429b0c;
  }
                    /* WARNING: Subroutine does not return */
  ExitProcess(local_3e8);
}



/* ===== FUN_00403cc9 @ 00403cc9 size=66 ===== */

void FUN_00403cc9(void)

{
  if (DAT_0040a018 != (HANDLE)0xffffffff) {
    CloseHandle(DAT_0040a018);
    DAT_0040a018 = (HANDLE)0xffffffff;
  }
  if (DAT_0040a01c != (HANDLE)0xffffffff) {
    CloseHandle(DAT_0040a01c);
    DAT_0040a01c = (HANDLE)0xffffffff;
  }
  FUN_00403d26();
  FUN_00405df5((LPCWSTR)&DAT_00437000,7);
  return;
}



/* ===== FUN_00403d0b @ 00403d0b size=27 ===== */

void FUN_00403d0b(undefined4 param_1)

{
  undefined4 *puVar1;
  
  for (puVar1 = DAT_00420f10; puVar1 != (undefined4 *)0x0; puVar1 = (undefined4 *)*puVar1) {
    (*(code *)puVar1[1])(param_1);
  }
  return;
}



/* ===== FUN_00403d26 @ 00403d26 size=53 ===== */

void FUN_00403d26(void)

{
  undefined4 *puVar1;
  undefined4 *hMem;
  
  hMem = DAT_00420f10;
  FUN_00403d0b(0);
  while (hMem != (undefined4 *)0x0) {
    puVar1 = (undefined4 *)*hMem;
    FreeLibrary((HMODULE)hMem[2]);
    GlobalFree(hMem);
    hMem = puVar1;
  }
  DAT_00420f10 = (undefined4 *)0x0;
  return;
}



/* ===== FUN_00403d5b @ 00403d5b size=30 ===== */

undefined4 FUN_00403d5b(int param_1)

{
  undefined4 *puVar1;
  
  puVar1 = DAT_00420f10;
  while( true ) {
    if (puVar1 == (undefined4 *)0x0) {
      return 1;
    }
    if (puVar1[2] == param_1) break;
    puVar1 = (undefined4 *)*puVar1;
  }
  return 0;
}



/* ===== FUN_00403d79 @ 00403d79 size=66 ===== */

undefined4 FUN_00403d79(int param_1,undefined4 param_2)

{
  int iVar1;
  undefined4 uVar2;
  undefined4 *puVar3;
  
  iVar1 = FUN_00403d5b(param_1);
  if (iVar1 == 0) {
    uVar2 = 1;
  }
  else {
    puVar3 = GlobalAlloc(0x40,0xc);
    if (puVar3 == (undefined4 *)0x0) {
      uVar2 = 0xffffffff;
    }
    else {
      puVar3[2] = param_1;
      puVar3[1] = param_2;
      *puVar3 = DAT_00420f10;
      uVar2 = 0;
      DAT_00420f10 = puVar3;
    }
  }
  return uVar2;
}



/* ===== FUN_00403dbb @ 00403dbb size=726 ===== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

INT_PTR FUN_00403dbb(void)

{
  bool bVar1;
  ATOM AVar2;
  FARPROC pFVar3;
  uint uVar4;
  undefined3 extraout_var;
  undefined2 *puVar5;
  int iVar6;
  DWORD DVar7;
  LPCWSTR pWVar8;
  undefined3 extraout_var_00;
  int iVar9;
  BOOL BVar10;
  INT_PTR IVar11;
  short *lpString;
  int iStack_10;
  int iStack_c;
  int iStack_8;
  int iStack_4;
  
  iVar9 = DAT_00429a70;
  pFVar3 = FUN_00406add(2);
  if (pFVar3 == (FARPROC)0x0) {
    _DAT_00436000 = 0x30;
    _DAT_00436002 = 0x78;
    _DAT_00436004 = 0;
    FUN_004065b7(0x80000001,L"Control Panel\\Desktop\\ResourceLocale",(LPCWSTR)0x0,
                 (LPBYTE)&DAT_00422f50,(HKEY)0x0);
    if (DAT_00422f50 == 0) {
      FUN_004065b7(0x80000003,L".DEFAULT\\Control Panel\\International",L"Locale",
                   (LPBYTE)&DAT_00422f50,(HKEY)0x0);
    }
    lstrcatW((LPWSTR)&DAT_00436000,&DAT_00422f50);
  }
  else {
    uVar4 = (*pFVar3)();
    FUN_00406630((LPWSTR)&DAT_00436000,uVar4 & 0xffff);
  }
  FUN_00404091();
  DAT_00429ae0 = DAT_00429a78 & 0x20;
  _DAT_00429afc = 0x10000;
  bVar1 = FUN_004060c0(&DAT_00434800);
  if ((CONCAT31(extraout_var,bVar1) == 0) && (*(int *)(iVar9 + 0x48) != 0)) {
    lpString = &DAT_00427a00;
    FUN_004065b7(*(uint *)(iVar9 + 0x44),(LPCWSTR)(DAT_00429a98 + *(int *)(iVar9 + 0x48) * 2),
                 (LPCWSTR)(DAT_00429a98 + *(int *)(iVar9 + 0x4c) * 2),(LPBYTE)&DAT_00427a00,
                 (HKEY)0x0);
    if (DAT_00427a00 != 0) {
      if (DAT_00427a00 == 0x22) {
        lpString = (short *)&DAT_00427a02;
        puVar5 = (undefined2 *)FUN_00405fe5((LPCWSTR)&DAT_00427a02,L'\"');
        *puVar5 = 0;
      }
      iVar6 = lstrlenW(lpString);
      if (((lpString < lpString + iVar6 + -4) &&
          (iVar6 = lstrcmpiW(lpString + iVar6 + -4,u__exe_0040a3b0), iVar6 == 0)) &&
         ((DVar7 = GetFileAttributesW(lpString), DVar7 == 0xffffffff || ((DVar7 & 0x10) == 0)))) {
        FUN_00406004(lpString);
      }
      pWVar8 = FUN_00405fb8(lpString);
      FUN_004066e9(&DAT_00434800,pWVar8);
    }
  }
  bVar1 = FUN_004060c0(&DAT_00434800);
  if (CONCAT31(extraout_var_00,bVar1) == 0) {
    FUN_00406726(&DAT_00434800,*(int *)(iVar9 + 0x118));
  }
  DAT_00428a48 = LoadImageW(DAT_00429a60,(LPCWSTR)0x67,1,0,0,0x8040);
  if (*(int *)(iVar9 + 0x50) == -1) {
LAB_00403fb8:
    iVar9 = FUN_0040140b(0);
    if (iVar9 == 0) {
      FUN_00404091();
      if (DAT_00429b00 == 0) {
        ShowWindow(DAT_00422f30,5);
        iVar9 = FUN_00406a6d("RichEd20");
        if (iVar9 == 0) {
          FUN_00406a6d("RichEd32");
        }
        BVar10 = GetClassInfoW((HINSTANCE)0x0,L"RichEdit20W",(LPWNDCLASSW)&DAT_00428a00);
        if (BVar10 == 0) {
          GetClassInfoW((HINSTANCE)0x0,L"RichEdit",(LPWNDCLASSW)&DAT_00428a00);
          _DAT_00428a24 = L"RichEdit20W";
          RegisterClassW((WNDCLASSW *)&DAT_00428a00);
        }
        IVar11 = DialogBoxParamW(DAT_00429a60,(LPCWSTR)(DAT_00428a40 + 0x69U & 0xffff),(HWND)0x0,
                                 (DLGPROC)&LAB_00404169,0);
        FUN_0040140b(5);
        FUN_00403d0b(1);
        return IVar11;
      }
      iVar9 = FUN_00405841((HWND)0x0);
      if (iVar9 == 0) {
        FUN_0040140b(1);
        goto LAB_00404087;
      }
      if (DAT_00428a2c == 0) {
        FUN_0040140b(2);
      }
    }
    IVar11 = 2;
  }
  else {
    _DAT_00428a04 = FUN_00401000;
    _DAT_00428a10 = DAT_00429a60;
    _DAT_00428a24 = (wchar_t *)&DAT_0040a3a8;
    _DAT_00428a14 = DAT_00428a48;
    AVar2 = RegisterClassW((WNDCLASSW *)&DAT_00428a00);
    if (AVar2 != 0) {
      SystemParametersInfoW(0x30,0,&iStack_10,0);
      DAT_00422f30 = CreateWindowExW(0x80,(LPCWSTR)&DAT_0040a3a8,(LPCWSTR)0x0,0x80000000,iStack_10,
                                     iStack_c,iStack_8 - iStack_10,iStack_4 - iStack_c,(HWND)0x0,
                                     (HMENU)0x0,DAT_00429a60,(LPVOID)0x0);
      goto LAB_00403fb8;
    }
LAB_00404087:
    IVar11 = 0;
  }
  return IVar11;
}



/* ===== FUN_00404091 @ 00404091 size=185 ===== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00404091(void)

{
  int iVar1;
  ushort *puVar2;
  ushort uVar3;
  int iVar4;
  int *piVar5;
  
  uVar3 = 0xffff;
  iVar1 = FUN_00406649((ushort *)&DAT_00436000);
  do {
    if (DAT_00429aa4 != 0) {
      puVar2 = (ushort *)(*(int *)(DAT_00429a70 + 100) * DAT_00429aa4 + _DAT_00429aa0);
      iVar4 = DAT_00429aa4;
      do {
        puVar2 = (ushort *)((int)puVar2 - *(int *)(DAT_00429a70 + 100));
        iVar4 = iVar4 + -1;
        if (((*puVar2 ^ (ushort)iVar1) & uVar3) == 0) {
          DAT_00428a40 = *(undefined4 *)(puVar2 + 1);
          DAT_00429b08 = *(undefined4 *)(puVar2 + 3);
          DAT_00428a3c = puVar2 + 5;
          if (DAT_00428a3c != (ushort *)0x0) {
            FUN_00406630((LPWSTR)&DAT_00436000,(uint)*puVar2);
            FUN_0040414a();
            if (DAT_00429a8c != 0) {
              piVar5 = DAT_00429a88;
              iVar1 = DAT_00429a8c;
              do {
                if (*piVar5 != 0) {
                  FUN_00406726((LPWSTR)(piVar5 + 6),*piVar5);
                }
                piVar5 = piVar5 + 0x206;
                iVar1 = iVar1 + -1;
              } while (iVar1 != 0);
            }
            return;
          }
          break;
        }
      } while (iVar4 != 0);
    }
    if (uVar3 == 0xffff) {
      uVar3 = 0x3ff;
    }
    else {
      uVar3 = 0;
    }
  } while( true );
}



/* ===== FUN_0040414a @ 0040414a size=31 ===== */

undefined * FUN_0040414a(void)

{
  FUN_00406726((LPWSTR)&DAT_00428a60,-2);
  SetWindowTextW(DAT_00422f30,(LPCWSTR)&DAT_00428a60);
  return &DAT_00428a60;
}



/* ===== FUN_00404641 @ 00404641 size=39 ===== */

void FUN_00404641(WPARAM param_1)

{
  if (param_1 == 0x78) {
    DAT_00428a2c = DAT_00428a2c + 1;
  }
  SendMessageW(DAT_00429a68,0x408,param_1,0);
  return;
}



/* ===== FUN_00404668 @ 00404668 size=34 ===== */

void FUN_00404668(HWND param_1,int param_2,int param_3)

{
  LPCWSTR lpString;
  
  lpString = (LPCWSTR)FUN_00406726((LPWSTR)0x0,param_3);
  SetDlgItemTextW(param_1,param_2 + 1000,lpString);
  return;
}



/* ===== FUN_0040468a @ 0040468a size=19 ===== */

void FUN_0040468a(BOOL param_1)

{
  EnableWindow(DAT_00422f4c,param_1);
  return;
}



/* ===== FUN_0040469d @ 0040469d size=23 ===== */

void FUN_0040469d(WPARAM param_1)

{
  SendMessageW(DAT_00429a68,0x28,param_1,1);
  return;
}



/* ===== FUN_004046b4 @ 004046b4 size=27 ===== */

void FUN_004046b4(UINT param_1)

{
  if (DAT_00428a38 != (HWND)0x0) {
    SendMessageW(DAT_00428a38,param_1,0,0);
  }
  return;
}



/* ===== FUN_004046cf @ 004046cf size=207 ===== */

COLORREF FUN_004046cf(int param_1,HDC param_2,HWND param_3)

{
  COLORREF *pCVar1;
  COLORREF color;
  HBRUSH pHVar2;
  LOGBRUSH local_10;
  
  if ((((5 < param_1 - 0x133U) ||
       (pCVar1 = (COLORREF *)GetWindowLongW(param_3,-0x15), pCVar1 == (COLORREF *)0x0)) ||
      (1 < pCVar1[2])) || ((2 < pCVar1[4] || ((pCVar1[5] & 0xffffffe0) != 0)))) {
    return 0;
  }
  color = *pCVar1;
  if ((pCVar1[5] & 2) != 0) {
    color = GetSysColor(color);
  }
  if ((pCVar1[5] & 1) != 0) {
    SetTextColor(param_2,color);
  }
  SetBkMode(param_2,pCVar1[4]);
  local_10.lbColor = pCVar1[1];
  if ((pCVar1[5] & 8) != 0) {
    local_10.lbColor = GetSysColor(local_10.lbColor);
  }
  if ((pCVar1[5] & 4) != 0) {
    SetBkColor(param_2,local_10.lbColor);
  }
  if ((pCVar1[5] & 0x10) != 0) {
    local_10.lbStyle = pCVar1[2];
    if ((HGDIOBJ)pCVar1[3] != (HGDIOBJ)0x0) {
      DeleteObject((HGDIOBJ)pCVar1[3]);
    }
    pHVar2 = CreateBrushIndirect(&local_10);
    pCVar1[3] = (COLORREF)pHVar2;
  }
  return pCVar1[3];
}



/* ===== FUN_0040479e @ 0040479e size=58 ===== */

undefined4 FUN_0040479e(int param_1,LPWSTR param_2,uint param_3,int *param_4)

{
  int iVar1;
  
  lstrcpynW(param_2,(LPCWSTR)(DAT_00420f1c + param_1),param_3 >> 1);
  iVar1 = lstrlenW(param_2);
  *param_4 = iVar1 * 2;
  DAT_00420f1c = DAT_00420f1c + iVar1 * 2;
  return 0;
}



/* ===== FUN_004047d8 @ 004047d8 size=79 ===== */

undefined4 FUN_004047d8(int param_1,LPSTR param_2,uint param_3,int *param_4)

{
  uint cchWideChar;
  int iVar1;
  
  cchWideChar = lstrlenW((LPCWSTR)(param_1 + DAT_00420f1c * 2));
  if (param_3 >> 1 <= cchWideChar) {
    cchWideChar = param_3 >> 1;
  }
  iVar1 = WideCharToMultiByte(0,0,(LPCWSTR)(param_1 + DAT_00420f1c * 2),cchWideChar,param_2,param_3,
                              (LPCSTR)0x0,(LPBOOL)0x0);
  *param_4 = iVar1;
  DAT_00420f1c = DAT_00420f1c + iVar1;
  return 0;
}



/* ===== FUN_00404827 @ 00404827 size=651 ===== */

COLORREF FUN_00404827(HWND param_1,int param_2,HDC param_3,HWND param_4)

{
  uint *puVar1;
  ushort *puVar2;
  HWND__ lpString;
  HWND pHVar3;
  DWORD lParam;
  int iVar4;
  HCURSOR pHVar5;
  COLORREF CVar6;
  uint uVar7;
  uint uVar8;
  UINT Msg;
  WPARAM wParam;
  LPARAM lParam_00;
  HWND__ local_10;
  int local_c;
  code *local_8;
  
  if (param_2 == 0x110) {
    iVar4 = param_4[0xc].unused;
    if (iVar4 < 0) {
      iVar4 = *(int *)(DAT_00428a3c - (iVar4 * 4 + 4));
    }
    puVar2 = (ushort *)(DAT_00429a98 + iVar4 * 2);
    uVar7 = (uint)*puVar2;
    lpString.unused = (int)(puVar2 + 1);
    local_c = 0;
    local_8 = FUN_004047d8;
    if (uVar7 != 2) {
      local_8 = FUN_0040479e;
    }
    uVar8 = (uint)~param_4[5].unused >> 5 & 1 | param_4[5].unused & 1U;
    local_10.unused = lpString.unused;
    FUN_00404668(param_1,0x22,param_4[0xd].unused);
    FUN_00404668(param_1,0x23,param_4[0xe].unused);
    CheckDlgButton(param_1,(uVar8 == 0) + 0x40a,1);
    FUN_0040468a(uVar8);
    pHVar3 = GetDlgItem(param_1,1000);
    FUN_0040469d((WPARAM)pHVar3);
    SendMessageW(pHVar3,0x45b,1,0);
    lParam = *(DWORD *)(DAT_00429a70 + 0x68);
    if ((int)lParam < 0) {
      lParam = GetSysColor(-lParam);
    }
    SendMessageW(pHVar3,0x443,0,lParam);
    SendMessageW(pHVar3,0x445,0,0x4010000);
    iVar4 = lstrlenW((LPCWSTR)lpString.unused);
    SendMessageW(pHVar3,0x435,0,iVar4);
    DAT_00420f1c = 0;
    SendMessageW(pHVar3,0x449,uVar7,(LPARAM)&local_10);
    DAT_00420f1c = 0;
    return 0;
  }
  if (param_2 == 0x111) {
    if ((((short)((uint)param_3 >> 0x10) != 0) || (DAT_00420f1c != 0)) ||
       (puVar1 = (uint *)(DAT_00421f28 + 0x14), (*(byte *)puVar1 & 0x20) == 0)) goto LAB_00404a9f;
    lParam_00 = 0;
    wParam = 0;
    Msg = 0xf0;
    pHVar3 = GetDlgItem(param_1,0x40a);
    uVar7 = SendMessageW(pHVar3,Msg,wParam,lParam_00);
    *puVar1 = *puVar1 & 0xfffffffe | uVar7 & 1;
    FUN_0040468a(uVar7 & 1);
    FUN_00404ab2();
  }
  if (param_2 == 0x4e) {
    pHVar3 = GetDlgItem(param_1,1000);
    if ((param_4[2].unused == 0x70b) && (param_4[3].unused == 0x201)) {
      local_c = param_4[7].unused;
      local_10.unused = param_4[6].unused;
      local_8 = (code *)&DAT_00427a00;
      if ((uint)(local_c - local_10.unused) < 0x800) {
        SendMessageW(pHVar3,1099,0,(LPARAM)&local_10);
        pHVar5 = LoadCursorW((HINSTANCE)0x0,(LPCWSTR)0x7f02);
        SetCursor(pHVar5);
        FUN_00404ad6(param_1,(LPCWSTR)local_8);
        pHVar5 = LoadCursorW((HINSTANCE)0x0,(LPCWSTR)0x7f00);
        SetCursor(pHVar5);
      }
    }
    if ((param_4[2].unused == 0x700) && (param_4[3].unused == 0x100)) {
      if (param_4[4].unused == 0xd) {
        SendMessageW(DAT_00429a68,0x111,1,0);
      }
      if (param_4[4].unused == 0x1b) {
        SendMessageW(DAT_00429a68,0x10,0,0);
      }
      return 1;
    }
  }
  else if (param_2 == 0x40b) {
    DAT_00420f1c = DAT_00420f1c + 1;
  }
LAB_00404a9f:
  CVar6 = FUN_004046cf(param_2,param_3,param_4);
  return CVar6;
}



/* ===== FUN_00404ab2 @ 00404ab2 size=36 ===== */

void FUN_00404ab2(void)

{
  HWND hWnd;
  
  hWnd = DAT_00420f18;
  if (DAT_00429aec == 0) {
    hWnd = DAT_00422f4c;
  }
  SendMessageW(hWnd,0xf4,1,1);
  return;
}



/* ===== FUN_00404ad6 @ 00404ad6 size=60 ===== */

void FUN_00404ad6(HWND param_1,LPCWSTR param_2)

{
  SHELLEXECUTEINFOW local_40;
  
  local_40.lpParameters = (LPCWSTR)0x0;
  local_40.lpDirectory = (LPCWSTR)0x0;
  local_40.hwnd = param_1;
  local_40.fMask = 0x500;
  local_40.lpFile = param_2;
  local_40.nShow = 1;
  local_40.lpVerb = u_open_0040a3bc;
  FUN_00405d0f(&local_40);
  return;
}



/* ===== FUN_00404b12 @ 00404b12 size=71 ===== */

void FUN_00404b12(HWND param_1,int param_2,HDC param_3,HWND param_4)

{
  if (param_2 == 0x110) {
    FUN_00404668(param_1,0x1d,param_4[0xc].unused);
    SetDlgItemTextW(param_1,1000,(LPCWSTR)(&DAT_0042a000 + param_4[0xf].unused * 0x800));
  }
  FUN_004046cf(param_2,param_3,param_4);
  return;
}



/* ===== FUN_00404b59 @ 00404b59 size=854 ===== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00404b59(HWND param_1,int param_2,HDC param_3,HWND param_4)

{
  bool bVar1;
  HWND hWnd;
  int iVar2;
  LPWSTR pWVar3;
  FARPROC pFVar4;
  LPITEMIDLIST pv;
  undefined3 extraout_var;
  BOOL BVar5;
  uint uVar6;
  int iVar7;
  LPWSTR pWVar8;
  LPCITEMIDLIST *ppIVar9;
  LPCWSTR pWVar10;
  _browseinfoW local_50;
  uint local_30;
  uint local_2c;
  undefined1 local_28 [4];
  DWORD local_24;
  int local_20;
  undefined1 local_1c [4];
  DWORD local_18;
  DWORD local_14;
  FARPROC local_10;
  int local_c;
  int local_8;
  
  local_20 = DAT_00421f28;
  local_c = *(int *)(DAT_00421f28 + 0x38);
  pWVar8 = (LPWSTR)(&DAT_0042a000 + *(int *)(DAT_00421f28 + 0x3c) * 0x800);
  if (param_2 == 0x40b) {
    FUN_00405d2d(0x3fb,pWVar8);
    FUN_00406997(pWVar8);
  }
  if (param_2 == 0x110) {
    hWnd = GetDlgItem(param_1,0x3fb);
    iVar2 = FUN_0040602f((ushort *)pWVar8);
    if ((iVar2 != 0) && (pWVar3 = FUN_00406063(pWVar8), pWVar3 == (LPWSTR)0x0)) {
      FUN_00405fb8(pWVar8);
    }
    DAT_00428a38 = param_1;
    SetWindowTextW(hWnd,pWVar8);
    FUN_00404668(param_1,1,param_4[0xd].unused);
    FUN_00404668(param_1,0x14,param_4[0xc].unused);
    FUN_0040469d((WPARAM)hWnd);
    pFVar4 = FUN_00406add(9);
    if (pFVar4 == (FARPROC)0x0) goto LAB_00404e9a;
    (*pFVar4)(hWnd,1);
  }
  iVar2 = local_c;
  if (param_2 == 0x111) {
    if (((uint)param_3 & 0xffff) == 0x3fb) {
      if ((short)((uint)param_3 >> 0x10) != 0x300) goto LAB_00404e9a;
      param_2 = 0x40f;
    }
    if (((uint)param_3 & 0xffff) == 0x3e9) {
      ppIVar9 = &local_50.pidlRoot;
      for (iVar7 = 7; iVar7 != 0; iVar7 = iVar7 + -1) {
        *ppIVar9 = (LPCITEMIDLIST)0x0;
        ppIVar9 = ppIVar9 + 1;
      }
      local_50.hwndOwner = param_1;
      local_50.pszDisplayName = &DAT_00422f50;
      local_50.lpfn = FUN_00404eaf;
      local_50.lParam = (LPARAM)pWVar8;
      local_50.lpszTitle = (LPCWSTR)FUN_00406726((LPWSTR)&DAT_00421728,iVar2);
      local_50.ulFlags = 0x41;
      pv = SHBrowseForFolderW(&local_50);
      if (pv == (LPITEMIDLIST)0x0) {
        param_2 = 0x40f;
      }
      else {
        CoTaskMemFree(pv);
        FUN_00405fb8(pWVar8);
        if ((*(int *)(DAT_00429a70 + 0x11c) != 0) && (pWVar8 == &DAT_00434800)) {
          FUN_00406726((LPWSTR)0x0,*(int *)(DAT_00429a70 + 0x11c));
          iVar2 = lstrcmpiW(&DAT_00427a00,&DAT_00422f50);
          if (iVar2 != 0) {
            lstrcatW(&DAT_00434800,&DAT_00427a00);
          }
        }
        DAT_00422f40 = DAT_00422f40 + 1;
        SetDlgItemTextW(param_1,0x3fb,pWVar8);
      }
    }
  }
  if ((param_2 == 0x40f) || (param_2 == 0x405)) {
    local_8 = 0;
    local_c = 0;
    FUN_00405d2d(0x3fb,pWVar8);
    bVar1 = FUN_004060c0(pWVar8);
    if (CONCAT31(extraout_var,bVar1) == 0) {
      local_8 = 1;
    }
    FUN_004066e9((LPWSTR)&DAT_00420f20,pWVar8);
    local_10 = FUN_00406add(1);
    if (local_10 != (FARPROC)0x0) {
      pWVar10 = (LPCWSTR)0x0;
      do {
        iVar2 = (*local_10)(&DAT_00420f20,&local_30,local_1c,local_28);
        if (iVar2 != 0) {
          local_30 = local_30 >> 10 | local_2c << 0x16;
          local_2c = local_2c >> 10;
          local_c = 1;
          goto LAB_00404df3;
        }
        if (pWVar10 != (LPCWSTR)0x0) {
          *pWVar10 = L'\0';
        }
        pWVar10 = FUN_00406004((LPCWSTR)&DAT_00420f20);
        *pWVar10 = L'\0';
        pWVar10 = pWVar10 + -1;
        *pWVar10 = L'\\';
      } while (pWVar10 != (LPCWSTR)&DAT_00420f20);
    }
    FUN_004066e9((LPWSTR)&DAT_00420f20,pWVar8);
    pWVar8 = FUN_00406063((LPCWSTR)&DAT_00420f20);
    if (pWVar8 != (LPWSTR)0x0) {
      *pWVar8 = L'\0';
    }
    BVar5 = GetDiskFreeSpaceW((LPCWSTR)&DAT_00420f20,&local_14,&local_18,(LPDWORD)&local_10,
                              &local_24);
    if (BVar5 != 0) {
      local_30 = MulDiv(local_14 * local_18,(int)local_10,0x400);
      local_2c = (int)local_30 >> 0x1f;
      local_c = 1;
    }
LAB_00404df3:
    uVar6 = FUN_00404ff6(5);
    if (((local_c != 0) && (local_2c == 0)) && (local_30 < uVar6)) {
      local_8 = 2;
    }
    if (*(int *)(DAT_00428a3c + 0x10) != 0) {
      FUN_00404fde(0x3ff,-5,uVar6);
      if (local_c == 0) {
        SetDlgItemTextW(param_1,0x400,(LPCWSTR)&DAT_00420f0c);
      }
      else {
        FUN_00404f15(0x400,-4,local_30,local_2c);
      }
    }
    _DAT_00429b04 = local_8;
    if (local_8 == 0) {
      local_8 = FUN_0040140b(7);
    }
    if ((*(uint *)(local_20 + 0x14) & 0x400) != 0) {
      local_8 = 0;
    }
    FUN_0040468a((uint)(local_8 == 0));
    if ((local_8 == 0) && (DAT_00422f40 == 0)) {
      FUN_00404ab2();
    }
    DAT_00422f40 = 0;
  }
LAB_00404e9a:
  FUN_004046cf(param_2,param_3,param_4);
  return;
}



/* ===== FUN_00404eaf @ 00404eaf size=102 ===== */

undefined4 FUN_00404eaf(HWND param_1,int param_2,LPCITEMIDLIST param_3,LPWSTR param_4)

{
  BOOL BVar1;
  int iVar2;
  LPARAM lParam;
  
  if (param_2 == 1) {
    FUN_00405d2d(0x3fb,param_4);
    SendMessageW(param_1,0x467,1,(LPARAM)param_4);
  }
  if (param_2 != 2) {
    return 0;
  }
  BVar1 = SHGetPathFromIDListW(param_3,param_4);
  if ((BVar1 == 0) || (iVar2 = FUN_0040140b(7), iVar2 != 0)) {
    lParam = 0;
  }
  else {
    lParam = 1;
  }
  SendMessageW(param_1,0x465,0,lParam);
  return 0;
}



/* ===== FUN_00404f15 @ 00404f15 size=201 ===== */

void FUN_00404f15(int param_1,int param_2,uint param_3,int param_4)

{
  undefined4 uVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  sbyte sVar5;
  uint uVar6;
  uint uVar7;
  wchar_t *pwVar8;
  WCHAR local_84 [32];
  WCHAR local_44 [32];
  
  iVar3 = -0x24;
  if (param_4 == 0) {
    sVar5 = 0x14;
    if (param_3 < 0x100000) {
      sVar5 = 10;
      iVar3 = -0x23;
    }
    if (param_3 < 0x400) {
      sVar5 = 0;
      iVar3 = -0x22;
    }
    if (param_3 < 0xffff3333) {
      param_3 = (1 << sVar5) / 0x14 + param_3;
    }
    uVar6 = param_3 >> sVar5;
    uVar7 = ((param_3 & 0xffffff) * 10 >> sVar5) % 10;
  }
  else {
    uVar6 = param_3 >> 0x14 | param_4 << 0xc;
    uVar7 = 0;
  }
  uVar1 = FUN_00406726(local_44,-0x21);
  uVar2 = FUN_00406726(local_84,iVar3);
  pwVar8 = u__u__u_s_s_0040a3c8;
  iVar3 = FUN_00406726(&DAT_00422f50,param_2);
  iVar4 = lstrlenW(&DAT_00422f50);
  wsprintfW((LPWSTR)(iVar3 + iVar4 * 2),pwVar8,uVar6,uVar7,uVar2,uVar1);
  SetDlgItemTextW(DAT_00428a38,param_1,&DAT_00422f50);
  return;
}



/* ===== FUN_00404fde @ 00404fde size=24 ===== */

void FUN_00404fde(int param_1,int param_2,uint param_3)

{
  FUN_00404f15(param_1,param_2,param_3,0);
  return;
}



/* ===== FUN_00404ff6 @ 00404ff6 size=45 ===== */

int FUN_00404ff6(int param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  
  iVar1 = 0;
  iVar2 = DAT_00429a88;
  for (iVar3 = DAT_00429a8c; iVar3 != 0; iVar3 = iVar3 + -1) {
    if ((*(byte *)(iVar2 + 8) & 1) != 0) {
      iVar1 = iVar1 + *(int *)(iVar2 + param_1 * 4);
    }
    iVar2 = iVar2 + 0x818;
  }
  return iVar1;
}



/* ===== FUN_00405023 @ 00405023 size=128 ===== */

undefined4 FUN_00405023(HWND param_1,int param_2)

{
  DWORD DVar1;
  undefined4 local_3c;
  LRESULT local_38;
  undefined4 local_18;
  tagPOINT local_14;
  byte local_c;
  LRESULT local_8;
  
  local_38 = SendMessageW(param_1,0x110a,9,0);
  if (param_2 != 0) {
    DVar1 = GetMessagePos();
    local_14.x = (LONG)(short)DVar1;
    local_14.y = (LONG)(short)(DVar1 >> 0x10);
    ScreenToClient(param_1,&local_14);
    SendMessageW(param_1,0x1111,0,(LPARAM)&local_14);
    if ((local_c & 0x66) == 0) {
      return 0xffffffff;
    }
    local_38 = local_8;
  }
  local_3c = 4;
  SendMessageW(param_1,0x113e,0,(LPARAM)&local_3c);
  return local_18;
}



/* ===== FUN_004050a3 @ 004050a3 size=50 ===== */

void FUN_004050a3(int param_1,undefined4 param_2)

{
  FUN_004066e9(&DAT_00422f50,(LPCWSTR)&DAT_0042a000);
  FUN_00406630((LPWSTR)&DAT_0042a000,param_2);
  FUN_0040140b(param_1);
  FUN_004066e9((LPWSTR)&DAT_0042a000,&DAT_00422f50);
  return;
}



/* ===== FUN_004050d5 @ 004050d5 size=1549 ===== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_004050d5(HWND param_1,int param_2,HDC param_3,HWND param_4)

{
  int iVar1;
  uint uVar2;
  HBITMAP hbmImage;
  LRESULT LVar3;
  LPARAM lParam;
  WPARAM WVar4;
  uint uVar5;
  HDC pHVar6;
  HWND hWnd;
  int iVar7;
  uint *puVar8;
  HWND local_58;
  undefined4 local_54;
  undefined4 local_50;
  undefined4 local_4c;
  uint local_48;
  uint local_44;
  uint *local_40;
  uint *local_3c;
  undefined4 local_30;
  int local_2c;
  HGLOBAL local_24;
  uint *local_20;
  int local_1c;
  int local_18;
  int local_14;
  HWND local_10;
  HWND local_c;
  HWND local_8;
  
  local_c = GetDlgItem(param_1,0x3f9);
  local_8 = GetDlgItem(param_1,0x408);
  local_18 = DAT_00429a88;
  local_1c = DAT_00429a70 + 0x94;
  if (param_2 == 0x110) {
    local_24 = (HGLOBAL)0x0;
    local_14 = 2;
    _DAT_00429ac0 = param_1;
    DAT_00422f48 = GlobalAlloc(0x40,DAT_00429a8c << 2);
    hbmImage = LoadImageW(DAT_00429a60,(LPCWSTR)0x6e,0,0,0,0);
    DAT_00422f3c = 0xffffffff;
    DAT_00422f44 = SetWindowLongW(local_8,-4,0x4056e2);
    DAT_00422f34 = ImageList_Create(0x10,0x10,0x21,6,0);
    ImageList_AddMasked(DAT_00422f34,hbmImage,0xff00ff);
    SendMessageW(local_8,0x1109,2,(LPARAM)DAT_00422f34);
    LVar3 = SendMessageW(local_8,0x111c,0,0);
    if (LVar3 < 0x10) {
      SendMessageW(local_8,0x111b,0x10,0);
    }
    DeleteObject(hbmImage);
    iVar7 = 0;
    do {
      iVar1 = *(int *)(local_1c + iVar7 * 4);
      if (iVar1 != 0) {
        if (iVar7 != 0x20) {
          local_14 = 0;
        }
        lParam = FUN_00406726((LPWSTR)0x0,iVar1);
        WVar4 = SendMessageW(local_c,0x143,0,lParam);
        SendMessageW(local_c,0x151,WVar4,iVar7);
      }
      iVar7 = iVar7 + 1;
    } while (iVar7 < 0x21);
    FUN_00404668(param_1,0x15,param_4[local_14 + 0xc].unused);
    FUN_00404668(param_1,0x16,param_4[local_14 + 0xd].unused);
    iVar7 = 0;
    local_10 = (HWND)0x0;
    if (DAT_00429a8c < 1) {
LAB_0040530e:
      uVar5 = GetWindowLongW(local_8,-0x10);
      SetWindowLongW(local_8,-0x10,uVar5 & 0xfffffffb);
    }
    else {
      local_20 = (uint *)(local_18 + 8);
      do {
        puVar8 = local_20 + 4;
        if ((short)*puVar8 != 0) {
          uVar5 = *local_20;
          local_58 = local_10;
          local_54 = 0xffff0002;
          local_48 = uVar5 & 0x20;
          local_50 = 0xd;
          local_44 = 0x20;
          local_40 = puVar8;
          local_2c = iVar7;
          if ((uVar5 & 2) == 0) {
            if ((uVar5 & 4) == 0) {
              LVar3 = SendMessageW(local_8,0x1132,0,(LPARAM)&local_58);
              *(LRESULT *)((int)DAT_00422f48 + iVar7 * 4) = LVar3;
            }
            else {
              local_10 = (HWND)SendMessageW(local_8,0x110a,3,(LPARAM)local_10);
            }
          }
          else {
            local_50 = 0x4d;
            local_30 = 1;
            LVar3 = SendMessageW(local_8,0x1132,0,(LPARAM)&local_58);
            local_24 = (HGLOBAL)0x1;
            *(LRESULT *)((int)DAT_00422f48 + iVar7 * 4) = LVar3;
            local_10 = *(HWND *)((int)DAT_00422f48 + iVar7 * 4);
          }
        }
        iVar7 = iVar7 + 1;
        local_20 = local_20 + 0x206;
      } while (iVar7 < DAT_00429a8c);
      if (local_24 == (HGLOBAL)0x0) goto LAB_0040530e;
    }
    if (local_14 == 0) {
      ShowWindow(local_c,5);
      FUN_0040469d((WPARAM)local_c);
      goto LAB_004056cd;
    }
    FUN_0040469d((WPARAM)local_8);
  }
  if (param_2 == 0x405) {
    param_3 = (HDC)0x0;
    param_2 = 0x40f;
    param_4 = (HWND)0x1;
  }
  if (((param_2 == 0x4e) || (param_2 == 0x413)) &&
     ((local_10 = param_4, param_2 == 0x413 || (param_4[1].unused == 0x408)))) {
    if (((DAT_00429a78 & 0x200) == 0) &&
       (((param_2 == 0x413 || (param_4[2].unused == -2)) &&
        (iVar7 = FUN_00405023(local_8,(uint)(param_2 != 0x413)), -1 < iVar7)))) {
      puVar8 = (uint *)(iVar7 * 0x818 + 8 + local_18);
      uVar5 = *puVar8;
      if ((uVar5 & 0x10) == 0) {
        if ((uVar5 & 0x40) == 0) {
          uVar5 = uVar5 ^ 1;
        }
        else if ((char)((byte)uVar5 ^ 0x80) < '\0') {
          uVar5 = uVar5 ^ 0x80 | 1;
        }
        else {
          uVar5 = (uVar5 ^ 0x80) & 0xfffffffe;
        }
        *puVar8 = uVar5;
        FUN_0040117d(iVar7);
        param_3 = (HDC)(iVar7 + 1);
        param_4 = (HWND)(~DAT_00429a78 >> 8 & 1);
        param_2 = 0x40f;
      }
    }
    if (local_10 != (HWND)0x0) {
      if (local_10[2].unused == -0x1c3) {
        SendMessageW(local_8,0x419,0,local_10[0x17].unused);
      }
      if (local_10[2].unused == -0x1c7) {
        if (local_10[3].unused == 2) {
          puVar8 = (uint *)(local_10[0x17].unused * 0x818 + 8 + local_18);
          *puVar8 = *puVar8 | 0x20;
        }
        else {
          puVar8 = (uint *)(local_10[0x17].unused * 0x818 + 8 + local_18);
          *puVar8 = *puVar8 & 0xffffffdf;
        }
      }
    }
  }
  if (param_2 == 0x111) {
    if ((((short)param_3 != 0x3f9) || ((short)((uint)param_3 >> 0x10) != 1)) ||
       (WVar4 = SendMessageW(local_c,0x147,0,0), WVar4 == 0xffffffff)) goto LAB_004056cd;
    uVar5 = SendMessageW(local_c,0x150,WVar4,0);
    if ((uVar5 == 0xffffffff) || (*(int *)(local_1c + uVar5 * 4) == 0)) {
      uVar5 = 0x20;
    }
    FUN_00401299(uVar5);
    SendMessageW(param_1,0x420,0,uVar5);
    param_3 = (HDC)0xffffffff;
    param_4 = (HWND)0x0;
    param_2 = 0x40f;
  }
  if (param_2 == 0x200) {
    SendMessageW(local_8,0x200,0,0);
  }
  if (param_2 == 0x40b) {
    if (DAT_00422f34 != (HIMAGELIST)0x0) {
      ImageList_Destroy(DAT_00422f34);
    }
    if (DAT_00422f48 != (HGLOBAL)0x0) {
      GlobalFree(DAT_00422f48);
    }
    DAT_00422f34 = (HIMAGELIST)0x0;
    DAT_00422f48 = (HGLOBAL)0x0;
    _DAT_00429ac0 = (HWND)0x0;
  }
  if (param_2 == 0x40f) {
    FUN_004011ef(0,0);
    if (param_3 != (HDC)0x0) {
      pHVar6 = param_3;
      if (param_3 != (HDC)0xffffffff) {
        pHVar6 = (HDC)((int)&param_3[-1].unused + 3);
      }
      FUN_004050a3(8,pHVar6);
    }
    if (param_4 != (HWND)0x0) {
      param_4 = (HWND)FUN_004012e2((int)DAT_00422f48);
      FUN_00401299((uint)param_4);
      iVar7 = 0;
      WVar4 = 0;
      if (0 < (int)param_4) {
        do {
          if (*(int *)(local_1c + iVar7 * 4) != 0) {
            WVar4 = WVar4 + 1;
          }
          iVar7 = iVar7 + 1;
        } while (iVar7 < (int)param_4);
      }
      SendMessageW(local_c,0x14e,WVar4,0);
      param_2 = 0x420;
    }
    FUN_004011ef(0,0);
    local_24 = DAT_00422f48;
    local_40 = (uint *)0xf030;
    local_18 = 0;
    if (0 < DAT_00429a8c) {
      puVar8 = (uint *)(DAT_00429a88 + 8);
      do {
        uVar5 = *(uint *)((int)local_24 + local_18 * 4);
        if (uVar5 != 0) {
          uVar2 = *puVar8;
          local_4c = 8;
          if ((uVar2 & 0x100) != 0) {
            local_3c = puVar8 + 4;
            local_4c = 9;
            *(byte *)((int)puVar8 + 1) = *(byte *)((int)puVar8 + 1) & 0xfe;
          }
          if ((uVar2 & 0x40) == 0) {
            iVar7 = (uVar2 & 1) + 1;
            if ((uVar2 & 0x10) != 0) {
              iVar7 = (uVar2 & 1) + 4;
            }
          }
          else {
            iVar7 = 3;
          }
          local_44 = (iVar7 << 0xb | uVar2 & 8) * 2 | uVar2 & 0x20;
          local_48 = uVar5;
          SendMessageW(local_8,0x1102,((int)uVar2 >> 5 & 1U) + 1,uVar5);
          SendMessageW(local_8,0x113f,0,(LPARAM)&local_4c);
        }
        local_18 = local_18 + 1;
        puVar8 = puVar8 + 0x206;
      } while (local_18 < DAT_00429a8c);
    }
    if (DAT_00429b1e == 0x400) {
      InvalidateRect(local_8,(RECT *)0x0,1);
    }
    if (*(int *)(DAT_00428a3c + 0x10) != 0) {
      uVar5 = FUN_00404ff6(5);
      FUN_00404fde(0x3ff,-5,uVar5);
    }
  }
  if ((param_2 == 0x420) && ((DAT_00429a78 & 0x100) != 0)) {
    iVar7 = (uint)(param_4 == (HWND)0x20) << 3;
    ShowWindow(local_8,iVar7);
    hWnd = GetDlgItem(param_1,0x3fe);
    ShowWindow(hWnd,iVar7);
  }
LAB_004056cd:
  FUN_004046cf(param_2,param_3,param_4);
  return;
}



/* ===== FUN_004056e2 @ 004056e2 size=140 ===== */

LRESULT FUN_004056e2(HWND param_1,UINT param_2,WPARAM param_3,int param_4)

{
  BOOL BVar1;
  LRESULT LVar2;
  
  if (param_2 == 0x102) {
    if (param_3 == 0x20) {
      FUN_004046b4(0x413);
      return 0;
    }
  }
  else {
    if (param_2 == 0x200) {
      BVar1 = IsWindowVisible(param_1);
      if (BVar1 == 0) goto LAB_00405754;
      param_4 = FUN_00405023(param_1,1);
      param_2 = 0x419;
    }
    if ((param_2 == 0x419) && (DAT_00422f3c != param_4)) {
      DAT_00422f3c = param_4;
      FUN_004050a3(6,param_4);
    }
  }
LAB_00405754:
  LVar2 = CallWindowProcW(DAT_00422f44,param_1,param_2,param_3,param_4);
  return LVar2;
}



/* ===== FUN_0040576e @ 0040576e size=211 ===== */

void FUN_0040576e(int param_1,LPCWSTR param_2)

{
  int iVar1;
  int iVar2;
  LRESULT LVar3;
  uint uVar4;
  undefined4 local_34;
  WPARAM local_30;
  undefined4 local_2c;
  undefined *local_20;
  uint local_c;
  HWND local_8;
  
  local_8 = DAT_00428a44;
  if (DAT_00428a44 != (HWND)0x0) {
    local_c = DAT_00429b14;
    uVar4 = DAT_00429b14 & 1;
    if (uVar4 == 0) {
      FUN_00406726((LPWSTR)&DAT_00421f30,param_1);
    }
    iVar1 = lstrlenW((LPCWSTR)&DAT_00421f30);
    if (param_2 != (LPCWSTR)0x0) {
      iVar2 = lstrlenW(param_2);
      if (0xfff < (uint)(iVar2 + iVar1)) {
        return;
      }
      lstrcatW((LPWSTR)&DAT_00421f30,param_2);
    }
    if ((local_c & 4) == 0) {
      SetWindowTextW(DAT_00428a28,(LPCWSTR)&DAT_00421f30);
    }
    if ((local_c & 2) == 0) {
      local_20 = &DAT_00421f30;
      local_34 = 1;
      LVar3 = SendMessageW(local_8,0x1004,0,0);
      local_30 = LVar3 - uVar4;
      local_2c = 0;
      SendMessageW(local_8,0x104d - uVar4,0,(LPARAM)&local_34);
      SendMessageW(local_8,0x1013,local_30,0);
    }
    if (uVar4 != 0) {
      *(undefined2 *)(&DAT_00421f30 + iVar1 * 2) = 0;
    }
  }
  return;
}



/* ===== FUN_00405841 @ 00405841 size=108 ===== */

int FUN_00405841(HWND param_1)

{
  uint uVar1;
  int iVar2;
  int *piVar3;
  int iVar4;
  
  iVar4 = DAT_00429a8c;
  iVar2 = DAT_00429a88;
  uVar1 = OleInitialize((LPVOID)0x0);
  DAT_00429b20 = DAT_00429b20 | uVar1;
  FUN_004046b4(0);
  if (iVar4 != 0) {
    piVar3 = (int *)(iVar2 + 0xc);
    do {
      iVar4 = iVar4 + -1;
      if (((*(byte *)(piVar3 + -1) & 1) != 0) && (iVar2 = FUN_00401389(*piVar3,param_1), iVar2 != 0)
         ) {
        DAT_00429aec = DAT_00429aec + 1;
        break;
      }
      piVar3 = piVar3 + 0x206;
    } while (iVar4 != 0);
  }
  FUN_004046b4(0x404);
  OleUninitialize();
  return DAT_00429aec;
}



/* ===== FUN_004058ad @ 004058ad size=912 ===== */

COLORREF FUN_004058ad(HWND param_1,int param_2,HDC param_3,HWND param_4)

{
  HWND pHVar1;
  HWND lpParameter;
  HANDLE hObject;
  HMENU hMenu;
  LPCWSTR lpNewItem;
  int iVar2;
  BOOL BVar3;
  LRESULT LVar4;
  HGLOBAL hMem;
  undefined2 *puVar5;
  COLORREF CVar6;
  int y;
  WPARAM wParam;
  int iVar7;
  DWORD dwCreationFlags;
  DWORD *lpThreadId;
  undefined1 local_44 [8];
  undefined4 local_3c;
  undefined4 local_38;
  int local_34;
  undefined2 *local_30;
  undefined4 local_2c;
  undefined4 local_28;
  undefined4 local_24;
  undefined4 uStack_20;
  tagRECT local_1c;
  DWORD local_c;
  HWND local_8;
  
  pHVar1 = DAT_00428a44;
  wParam = 0;
  local_8 = DAT_00428a44;
  if (param_2 == 0x110) {
    local_34 = 0xffffffff;
    local_28 = 0xffffffff;
    local_3c = 2;
    local_38 = 0;
    local_30 = (undefined2 *)0x0;
    local_2c = 0;
    local_24 = 0;
    uStack_20 = 0;
    iVar7 = *(int *)(DAT_00429a70 + 0x5c);
    iVar2 = *(int *)(DAT_00429a70 + 0x60);
    DAT_00428a30 = GetDlgItem(param_1,0x403);
    DAT_00428a28 = GetDlgItem(param_1,0x3ee);
    DAT_00428a44 = GetDlgItem(param_1,0x3f8);
    local_8 = DAT_00428a44;
    FUN_0040469d((WPARAM)DAT_00428a30);
    DAT_00428a34 = FUN_00404ff6(4);
    DAT_00428a4c = 0;
    GetClientRect(local_8,&local_1c);
    local_34 = GetSystemMetrics(2);
    local_34 = local_1c.right - local_34;
    SendMessageW(local_8,0x1061,0,(LPARAM)&local_3c);
    SendMessageW(local_8,0x1036,0x4000,0x4000);
    if (-1 < iVar7) {
      SendMessageW(local_8,0x1001,0,iVar7);
      SendMessageW(local_8,0x1026,0,iVar7);
    }
    if (-1 < iVar2) {
      SendMessageW(local_8,0x1024,0,iVar2);
    }
    FUN_00404668(param_1,0x1b,param_4[0xc].unused);
    if (((byte)DAT_00429a78 & 3) != 0) {
      ShowWindow(DAT_00428a30,0);
      if (((byte)DAT_00429a78 & 2) == 0) {
        ShowWindow(local_8,8);
      }
      else {
        DAT_00428a30 = (HWND)0x0;
      }
      FUN_0040469d((WPARAM)DAT_00428a28);
    }
    pHVar1 = GetDlgItem(param_1,0x3ec);
    SendMessageW(pHVar1,0x401,0,0x75300000);
    if (((byte)DAT_00429a78 & 4) != 0) {
      SendMessageW(pHVar1,0x409,0,iVar2);
      SendMessageW(pHVar1,0x2001,0,iVar7);
    }
LAB_00405c36:
    CVar6 = 0;
  }
  else {
    if (param_2 == 0x405) {
      lpThreadId = &local_c;
      dwCreationFlags = 0;
      lpParameter = GetDlgItem(param_1,0x3ec);
      hObject = CreateThread((LPSECURITY_ATTRIBUTES)0x0,0,FUN_00405841,lpParameter,dwCreationFlags,
                             lpThreadId);
      CloseHandle(hObject);
    }
    if (param_2 == 0x111) {
      if ((short)param_3 == 0x403) {
        ShowWindow(DAT_00428a30,0);
        ShowWindow(pHVar1,8);
        FUN_0040469d((WPARAM)pHVar1);
        goto LAB_00405ab3;
      }
    }
    else {
LAB_00405ab3:
      iVar7 = 1;
      if (param_2 == 0x404) {
        if (DAT_00428a2c != 0) {
          DAT_00421720 = 2;
          FUN_00404641(0x78);
          goto LAB_00405ad8;
        }
        ShowWindow(DAT_00429a68,8);
        if (DAT_00429aec == 0) {
          FUN_0040576e(*(int *)(DAT_00421f28 + 0x34),(LPCWSTR)0x0);
        }
        FUN_00404641(1);
      }
      if ((param_2 == 0x7b) && (param_3 == (HDC)local_8)) {
        pHVar1 = (HWND)SendMessageW(local_8,0x1004,0,0);
        if (0 < (int)pHVar1) {
          hMenu = CreatePopupMenu();
          lpNewItem = (LPCWSTR)FUN_00406726((LPWSTR)0x0,-0x1f);
          AppendMenuW(hMenu,0,1,lpNewItem);
          iVar2 = (int)(short)param_4;
          y = (int)(short)((uint)param_4 >> 0x10);
          if (param_4 == (HWND)0xffffffff) {
            GetWindowRect(local_8,&local_1c);
            iVar2 = local_1c.left;
            y = local_1c.top;
          }
          BVar3 = TrackPopupMenu(hMenu,0x180,iVar2,y,0,param_1,(RECT *)0x0);
          if (BVar3 == 1) {
            local_3c = 0;
            local_30 = &DAT_00422f50;
            local_2c = 0x1000;
            param_1 = pHVar1;
            do {
              param_1 = (HWND)((int)&param_1[-1].unused + 3);
              LVar4 = SendMessageW(local_8,0x1073,(WPARAM)param_1,(LPARAM)local_44);
              iVar7 = iVar7 + 2 + LVar4;
            } while (param_1 != (HWND)0x0);
            OpenClipboard((HWND)0x0);
            EmptyClipboard();
            hMem = GlobalAlloc(0x42,iVar7 * 2);
            puVar5 = GlobalLock(hMem);
            do {
              local_30 = puVar5;
              LVar4 = SendMessageW(local_8,0x1073,wParam,(LPARAM)local_44);
              puVar5 = puVar5 + LVar4;
              *puVar5 = 0xd;
              puVar5[1] = 10;
              puVar5 = puVar5 + 2;
              wParam = wParam + 1;
            } while ((int)wParam < (int)pHVar1);
            GlobalUnlock(hMem);
            SetClipboardData(0xd,hMem);
            CloseClipboard();
          }
        }
        goto LAB_00405c36;
      }
    }
LAB_00405ad8:
    CVar6 = FUN_004046cf(param_2,param_3,param_4);
  }
  return CVar6;
}



/* ===== FUN_00405c3d @ 00405c3d size=90 ===== */

DWORD FUN_00405c3d(LPCWSTR param_1)

{
  BOOL BVar1;
  DWORD DVar2;
  undefined1 local_24;
  undefined1 local_23;
  undefined2 local_22;
  undefined *local_20;
  undefined *local_1c;
  undefined4 local_18;
  undefined *local_14;
  _SECURITY_ATTRIBUTES local_10;
  
  local_23 = 0;
  local_20 = &DAT_004083f0;
  local_1c = &DAT_004083f0;
  local_10.lpSecurityDescriptor = &local_24;
  local_18 = 0;
  local_10.bInheritHandle = 0;
  local_24 = 1;
  local_22 = 4;
  local_14 = &DAT_004083e0;
  local_10.nLength = 0xc;
  BVar1 = CreateDirectoryW(param_1,&local_10);
  if (BVar1 == 0) {
    DVar2 = GetLastError();
  }
  else {
    DVar2 = 0;
  }
  return DVar2;
}



/* ===== FUN_00405c97 @ 00405c97 size=29 ===== */

DWORD FUN_00405c97(LPCWSTR param_1)

{
  BOOL BVar1;
  DWORD DVar2;
  
  BVar1 = CreateDirectoryW(param_1,(LPSECURITY_ATTRIBUTES)0x0);
  if (BVar1 == 0) {
    DVar2 = GetLastError();
  }
  else {
    DVar2 = 0;
  }
  return DVar2;
}



/* ===== FUN_00405cb4 @ 00405cb4 size=24 ===== */

undefined4 FUN_00405cb4(void)

{
  FARPROC pFVar1;
  int iVar2;
  
  pFVar1 = FUN_00406add(6);
  if (pFVar1 != (FARPROC)0x0) {
    iVar2 = (*pFVar1)();
    if (iVar2 != 0) {
      return 1;
    }
  }
  return 0;
}



/* ===== FUN_00405ccc @ 00405ccc size=67 ===== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

HANDLE FUN_00405ccc(LPWSTR param_1)

{
  BOOL BVar1;
  HANDLE pvVar2;
  _PROCESS_INFORMATION local_14;
  
  _DAT_00425f58 = 0x44;
  BVar1 = CreateProcessW((LPCWSTR)0x0,param_1,(LPSECURITY_ATTRIBUTES)0x0,(LPSECURITY_ATTRIBUTES)0x0,
                         0,0x4000000,(LPVOID)0x0,(LPCWSTR)0x0,(LPSTARTUPINFOW)&DAT_00425f58,
                         &local_14);
  pvVar2 = (HANDLE)0x0;
  if (BVar1 != 0) {
    CloseHandle(local_14.hThread);
    pvVar2 = local_14.hProcess;
  }
  return pvVar2;
}



/* ===== FUN_00405d0f @ 00405d0f size=24 ===== */

void FUN_00405d0f(SHELLEXECUTEINFOW *param_1)

{
  param_1->lpIDList = (void *)0x0;
  param_1->cbSize = 0x3c;
  ShellExecuteExW(param_1);
  return;
}



/* ===== FUN_00405d2d @ 00405d2d size=28 ===== */

void FUN_00405d2d(int param_1,LPWSTR param_2)

{
  GetDlgItemTextW(DAT_00428a38,param_1,param_2,0x400);
  return;
}



/* ===== FUN_00405d49 @ 00405d49 size=100 ===== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00405d49(undefined4 param_1,uint param_2)

{
  uint uVar1;
  
  uVar1 = param_2 & 0x1fffff;
  if ((DAT_00429b00 == 0) || (param_2 >> 0x15 == 0)) {
    if (DAT_00429b08 != 0) {
      uVar1 = uVar1 ^ 0x180000;
    }
    _DAT_0040a3e4 = DAT_00429a68;
    _DAT_0040a3e8 = DAT_00429a60;
    _DAT_0040a3ec = param_1;
    _DAT_0040a3f0 = &DAT_00428a60;
    _DAT_0040a3f4 = uVar1;
    MessageBoxIndirectW((MSGBOXPARAMSW *)&DAT_0040a3e0);
  }
  return;
}



/* ===== FUN_00405dad @ 00405dad size=72 ===== */

undefined4 FUN_00405dad(LPCWSTR param_1,byte param_2)

{
  DWORD dwFileAttributes;
  int iVar1;
  
  dwFileAttributes = FUN_004061b4(param_1);
  if (dwFileAttributes != 0xffffffff) {
    if ((param_2 & 1) == 0) {
      iVar1 = DeleteFileW(param_1);
    }
    else {
      iVar1 = RemoveDirectoryW(param_1);
    }
    if (iVar1 != 0) {
      return 1;
    }
    if ((param_2 & 4) == 0) {
      SetFileAttributesW(param_1,dwFileAttributes);
    }
  }
  return 0;
}



/* ===== FUN_00405df5 @ 00405df5 size=451 ===== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00405df5(LPCWSTR param_1,uint param_2)

{
  uint uVar1;
  bool bVar2;
  undefined3 extraout_var;
  BOOL BVar3;
  int iVar4;
  HANDLE hFindFile;
  int iVar5;
  undefined *puVar6;
  _WIN32_FIND_DATAW local_25c;
  int local_c;
  uint local_8;
  
  local_8 = param_2 & 4;
  bVar2 = FUN_004060c0(param_1);
  local_c = CONCAT31(extraout_var,bVar2);
  if ((param_2 & 8) == 0) {
    uVar1 = param_2 & 1;
    if ((uVar1 == 0) || ((local_c != 0 && ((param_2 & 2) != 0)))) {
      FUN_004066e9(&DAT_00424f58,param_1);
      if (uVar1 == 0) {
        FUN_00406004(param_1);
      }
      else {
        lstrcatW(&DAT_00424f58,u______0040a59c);
      }
      if ((*param_1 != L'\0') || (DAT_00424f58 == 0x5c)) {
        lstrcatW(param_1,(LPCWSTR)&DAT_0040a014);
      }
      iVar4 = lstrlenW(param_1);
      hFindFile = FindFirstFileW(&DAT_00424f58,&local_25c);
      if (hFindFile != (HANDLE)0xffffffff) {
        do {
          if ((local_25c.cFileName[0] != L'.') ||
             ((local_25c.cFileName[1] != L'\0' &&
              ((local_25c.cFileName[1] != L'.' || (local_25c.cFileName[2] != L'\0')))))) {
            FUN_004066e9(param_1 + iVar4,local_25c.cFileName);
            if (((byte)local_25c.dwFileAttributes & 0x10) == 0) {
              iVar5 = FUN_00405dad(param_1,(byte)local_8);
              if (iVar5 == 0) {
                if (local_8 == 0) {
                  _DAT_00429ae8 = _DAT_00429ae8 + 1;
                }
                else {
                  FUN_0040576e(-0xf,param_1);
                  FUN_004064a9(param_1,(LPCWSTR)0x0);
                }
              }
              else {
                FUN_0040576e(-0xe,param_1);
              }
            }
            else if (((byte)param_2 & 3) == 3) {
              FUN_00405df5(param_1,param_2);
            }
          }
          BVar3 = FindNextFileW(hFindFile,&local_25c);
        } while (BVar3 != 0);
        FindClose(hFindFile);
      }
      if (uVar1 != 0) {
        (param_1 + iVar4)[-1] = L'\0';
      }
    }
    if (uVar1 != 0) {
      if (local_c != 0) {
        puVar6 = FUN_00406a46(param_1);
        if (puVar6 == (undefined *)0x0) {
          return;
        }
        FUN_00405fb8(param_1);
        iVar4 = FUN_00405dad(param_1,(byte)local_8 | 1);
        if (iVar4 != 0) {
          FUN_0040576e(-0x1b,param_1);
          return;
        }
        if (local_8 != 0) {
          FUN_0040576e(-0xf,param_1);
          FUN_004064a9(param_1,(LPCWSTR)0x0);
          return;
        }
      }
      _DAT_00429ae8 = _DAT_00429ae8 + 1;
    }
  }
  else {
    BVar3 = DeleteFileW(param_1);
    _DAT_00429ae8 = _DAT_00429ae8 + (uint)(BVar3 == 0);
  }
  return;
}



/* ===== FUN_00405fb8 @ 00405fb8 size=45 ===== */

LPCWSTR FUN_00405fb8(LPCWSTR param_1)

{
  int iVar1;
  LPWSTR pWVar2;
  
  iVar1 = lstrlenW(param_1);
  pWVar2 = CharPrevW(param_1,param_1 + iVar1);
  if (*pWVar2 != L'\\') {
    lstrcatW(param_1,(LPCWSTR)&DAT_0040a014);
  }
  return param_1;
}



/* ===== FUN_00405fe5 @ 00405fe5 size=31 ===== */

void FUN_00405fe5(LPCWSTR param_1,WCHAR param_2)

{
  for (; (*param_1 != L'\0' && (*param_1 != param_2)); param_1 = CharNextW(param_1)) {
  }
  return;
}



/* ===== FUN_00406004 @ 00406004 size=43 ===== */

LPCWSTR FUN_00406004(LPCWSTR param_1)

{
  int iVar1;
  LPCWSTR lpszCurrent;
  
  iVar1 = lstrlenW(param_1);
  lpszCurrent = param_1 + iVar1;
  do {
    if (*lpszCurrent == L'\\') break;
    lpszCurrent = CharPrevW(param_1,lpszCurrent);
  } while (param_1 < lpszCurrent);
  *lpszCurrent = L'\0';
  return lpszCurrent + 1;
}



/* ===== FUN_0040602f @ 0040602f size=52 ===== */

undefined4 FUN_0040602f(ushort *param_1)

{
  ushort uVar1;
  undefined4 uVar2;
  
  uVar1 = *param_1 | 0x20;
  if (((*param_1 == 0x5c) && (param_1[1] == 0x5c)) ||
     ((0x60 < uVar1 && ((uVar1 < 0x7b && (param_1[1] == 0x3a)))))) {
    uVar2 = 1;
  }
  else {
    uVar2 = 0;
  }
  return uVar2;
}



/* ===== FUN_00406063 @ 00406063 size=93 ===== */

LPWSTR FUN_00406063(LPCWSTR param_1)

{
  LPWSTR lpsz;
  LPWSTR lpsz_00;
  short *psVar1;
  int iVar2;
  
  lpsz = CharNextW(param_1);
  lpsz_00 = CharNextW(lpsz);
  if (((*param_1 == L'\0') || (*lpsz != L':')) || (lpsz[1] != L'\\')) {
    if ((*param_1 == L'\\') && (param_1[1] == L'\\')) {
      iVar2 = 2;
      do {
        iVar2 = iVar2 + -1;
        psVar1 = (short *)FUN_00405fe5(lpsz_00,L'\\');
        if (*psVar1 == 0) goto LAB_004060b8;
        lpsz_00 = psVar1 + 1;
      } while (iVar2 != 0);
    }
    else {
LAB_004060b8:
      lpsz_00 = (LPWSTR)0x0;
    }
  }
  else {
    lpsz_00 = CharNextW(lpsz_00);
  }
  return lpsz_00;
}



/* ===== FUN_004060c0 @ 004060c0 size=126 ===== */

bool FUN_004060c0(LPCWSTR param_1)

{
  LPWSTR pWVar1;
  byte *pbVar2;
  int iVar3;
  DWORD DVar4;
  
  FUN_004066e9((LPWSTR)&DAT_00425758,param_1);
  pWVar1 = FUN_00406063((LPCWSTR)&DAT_00425758);
  if ((pWVar1 != (LPWSTR)0x0) &&
     ((FUN_00406997(pWVar1), ((byte)DAT_00429a78 & 0x80) == 0 ||
      ((*pWVar1 != L'\0' && (*pWVar1 != L'\\')))))) {
    while( true ) {
      iVar3 = lstrlenW((LPCWSTR)&DAT_00425758);
      if (iVar3 <= (int)(pWVar1 + -0x212bac) >> 1) {
        FUN_00405fb8((LPCWSTR)&DAT_00425758);
        DVar4 = GetFileAttributesW((LPCWSTR)&DAT_00425758);
        return DVar4 != 0xffffffff;
      }
      pbVar2 = FUN_00406a46((LPCWSTR)&DAT_00425758);
      if ((pbVar2 != (byte *)0x0) && ((*pbVar2 & 0x10) == 0)) break;
      FUN_00406004((LPCWSTR)&DAT_00425758);
    }
  }
  return false;
}



/* ===== FUN_0040613e @ 0040613e size=86 ===== */

LPCSTR FUN_0040613e(LPSTR param_1,LPCSTR param_2)

{
  CHAR CVar1;
  int iVar2;
  int iVar3;
  
  iVar2 = lstrlenA(param_2);
  while( true ) {
    iVar3 = lstrlenA(param_1);
    if (iVar3 < iVar2) {
      return (LPCSTR)0x0;
    }
    CVar1 = param_1[iVar2];
    param_1[iVar2] = '\0';
    iVar3 = lstrcmpiA(param_1,param_2);
    param_1[iVar2] = CVar1;
    if (iVar3 == 0) break;
    param_1 = CharNextA(param_1);
  }
  return param_1;
}



/* ===== FUN_00406194 @ 00406194 size=32 ===== */

void FUN_00406194(undefined1 *param_1,int param_2,int param_3)

{
  int iVar1;
  
  if (param_3 != 0) {
    iVar1 = param_2 - (int)param_1;
    do {
      *param_1 = param_1[iVar1];
      param_1 = param_1 + 1;
      param_3 = param_3 + -1;
    } while (param_3 != 0);
  }
  return;
}



/* ===== FUN_004061b4 @ 004061b4 size=37 ===== */

DWORD FUN_004061b4(LPCWSTR param_1)

{
  DWORD DVar1;
  
  DVar1 = GetFileAttributesW(param_1);
  if (DVar1 != 0xffffffff) {
    SetFileAttributesW(param_1,DVar1 & 0xfffffffe);
  }
  return DVar1;
}



/* ===== FUN_004061d9 @ 004061d9 size=47 ===== */

void FUN_004061d9(LPCWSTR param_1,DWORD param_2,DWORD param_3)

{
  DWORD DVar1;
  
  DVar1 = GetFileAttributesW(param_1);
  CreateFileW(param_1,param_2,1,(LPSECURITY_ATTRIBUTES)0x0,param_3,
              -(uint)(DVar1 != 0xffffffff) & DVar1,(HANDLE)0x0);
  return;
}



/* ===== FUN_00406208 @ 00406208 size=84 ===== */

LPWSTR FUN_00406208(LPWSTR param_1,LPCWSTR param_2)

{
  DWORD DVar1;
  UINT UVar2;
  int iVar3;
  undefined4 local_c;
  undefined4 local_8;
  
  iVar3 = 100;
  do {
    iVar3 = iVar3 + -1;
    local_c = DAT_0040a5a8;
    local_8 = DAT_0040a5ac;
    DVar1 = GetTickCount();
    local_8 = CONCAT22(local_8._2_2_,(short)local_8 + (short)(DVar1 % 0x1a));
    UVar2 = GetTempFileNameW(param_2,(LPCWSTR)&local_c,0,param_1);
    if (UVar2 != 0) {
      return param_1;
    }
  } while (iVar3 != 0);
  *param_1 = L'\0';
  return (LPWSTR)0x0;
}



/* ===== FUN_0040625c @ 0040625c size=47 ===== */

undefined4 FUN_0040625c(HANDLE param_1,LPVOID param_2,DWORD param_3)

{
  DWORD DVar1;
  BOOL BVar2;
  undefined4 uVar3;
  
  DVar1 = param_3;
  BVar2 = ReadFile(param_1,param_2,param_3,&param_3,(LPOVERLAPPED)0x0);
  if ((BVar2 == 0) || (DVar1 != param_3)) {
    uVar3 = 0;
  }
  else {
    uVar3 = 1;
  }
  return uVar3;
}



/* ===== FUN_0040628b @ 0040628b size=47 ===== */

undefined4 FUN_0040628b(HANDLE param_1,LPCVOID param_2,DWORD param_3)

{
  DWORD DVar1;
  BOOL BVar2;
  undefined4 uVar3;
  
  DVar1 = param_3;
  BVar2 = WriteFile(param_1,param_2,param_3,&param_3,(LPOVERLAPPED)0x0);
  if ((BVar2 == 0) || (DVar1 != param_3)) {
    uVar3 = 0;
  }
  else {
    uVar3 = 1;
  }
  return uVar3;
}



/* ===== FUN_004062ba @ 004062ba size=117 ===== */

int FUN_004062ba(HANDLE param_1,int param_2)

{
  HANDLE hFile;
  DWORD DVar1;
  int iVar2;
  
  hFile = param_1;
  DVar1 = SetFilePointer(param_1,0,(PLONG)0x0,1);
  if (DVar1 == 0) {
    iVar2 = FUN_0040625c(hFile,(LPVOID)((int)&param_1 + 2),2);
    if ((iVar2 != 0) && (param_1._2_2_ == -0x101)) {
      return 0;
    }
    if ((param_2 != 0) && (DVar1 = SetFilePointer(hFile,0,(PLONG)0x0,1), DVar1 == 0)) {
      iVar2 = FUN_0040628b(hFile,&DAT_00408414,2);
      return (-(uint)(iVar2 != 0) & 0x7fffbffb) + 0x80004005;
    }
    SetFilePointer(hFile,0,(PLONG)0x0,0);
  }
  return 1;
}



/* ===== FUN_0040632f @ 0040632f size=378 ===== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void __cdecl FUN_0040632f(LPCWSTR param_1,LPCWSTR param_2)

{
  HANDLE pvVar1;
  DWORD DVar2;
  int iVar3;
  LPCSTR pCVar4;
  LPSTR hMem;
  int iVar5;
  LPCSTR pCVar6;
  LPCSTR pCVar7;
  CHAR *pCVar8;
  LPSTR pCVar9;
  
  _DAT_004265f0 = 0x55004e;
  _DAT_004265f4 = 0x4c;
  if (param_2 != (LPCWSTR)0x0) {
    pvVar1 = (HANDLE)FUN_004061d9(param_2,0,1);
    CloseHandle(pvVar1);
    DVar2 = GetShortPathNameW(param_2,(LPWSTR)&DAT_004265f0,0x400);
    if (DVar2 == 0) {
      return;
    }
    if (0x400 < (int)DVar2) {
      return;
    }
  }
  DVar2 = GetShortPathNameW(param_1,(LPWSTR)&DAT_00426df0,0x400);
  if (DVar2 == 0) {
    return;
  }
  if (0x400 < (int)DVar2) {
    return;
  }
  iVar3 = wsprintfA(&DAT_004261f0,s__ls__ls_0040a5c0,&DAT_004265f0,&DAT_00426df0);
  FUN_00406726((LPWSTR)&DAT_00426df0,*(int *)(DAT_00429a70 + 0x128));
  pvVar1 = (HANDLE)FUN_004061d9((LPCWSTR)&DAT_00426df0,0xc0000000,4);
  if (pvVar1 == (HANDLE)0xffffffff) {
    return;
  }
  pCVar4 = (LPCSTR)GetFileSize(pvVar1,(LPDWORD)0x0);
  hMem = GlobalAlloc(0x40,(SIZE_T)(pCVar4 + iVar3 + 10));
  if ((hMem == (LPSTR)0x0) || (iVar5 = FUN_0040625c(pvVar1,hMem,(DWORD)pCVar4), iVar5 == 0))
  goto LAB_0040649d;
  pCVar6 = FUN_0040613e(hMem,s__Rename__0040a5b4);
  if (pCVar6 == (LPCSTR)0x0) {
    lstrcpyA(hMem + (int)pCVar4,s__Rename__0040a5b4);
    pCVar6 = pCVar4 + 10;
LAB_00406470:
    pCVar4 = pCVar6;
  }
  else {
    pCVar7 = FUN_0040613e(pCVar6 + 10,&DAT_0040a5b0);
    pCVar6 = pCVar4;
    if (pCVar7 == (LPCSTR)0x0) goto LAB_00406470;
    pCVar9 = hMem + (int)pCVar4;
    pCVar8 = pCVar9 + iVar3;
    for (; pCVar7 < pCVar9; pCVar9 = pCVar9 + -1) {
      *pCVar8 = *pCVar9;
      pCVar8 = pCVar8 + -1;
    }
    pCVar6 = pCVar7 + (1 - (int)hMem);
  }
  FUN_00406194(hMem + (int)pCVar6,0x4261f0,iVar3);
  SetFilePointer(pvVar1,0,(PLONG)0x0,0);
  FUN_0040628b(pvVar1,hMem,(DWORD)(pCVar4 + iVar3));
  GlobalFree(hMem);
LAB_0040649d:
  CloseHandle(pvVar1);
  return;
}



/* ===== FUN_004064a9 @ 004064a9 size=44 ===== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_004064a9(LPCWSTR param_1,LPCWSTR param_2)

{
  BOOL BVar1;
  
  BVar1 = MoveFileExW(param_1,param_2,5);
  if (BVar1 == 0) {
    FUN_0040632f(param_1,param_2);
  }
  _DAT_00429af0 = _DAT_00429af0 + 1;
  return;
}



/* ===== FUN_004064d5 @ 004064d5 size=129 ===== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint FUN_004064d5(uint param_1,uint *param_2)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  
  uVar1 = *param_2;
  uVar3 = (-(uint)(DAT_00429b1c < '\0') & 0xffffff00) + 0x100;
  if (((uVar1 & 0x20) == 0) || ((param_1 & 0x60000000) == 0)) {
    if ((uVar1 & 0x100000) != 0) {
      uVar1 = uVar1 | _DAT_00429b10;
    }
  }
  else {
    uVar2 = param_1 >> 0x15 & 0x300;
    if (uVar2 == 0x300) {
      uVar2 = ~uVar3 & _DAT_00429b10;
    }
    uVar1 = (uVar1 & 0xfffffeff | uVar2) & 0xfffffdff;
    param_1 = param_1 & 0x9fffffff;
  }
  *param_2 = uVar1 & 0xffefffdf;
  return ~-(uint)((uVar1 & uVar3) != 0) & param_1;
}



/* ===== FUN_00406556 @ 00406556 size=46 ===== */

LSTATUS FUN_00406556(uint param_1,LPCWSTR param_2,REGSAM param_3,PHKEY param_4)

{
  HKEY hKey;
  LSTATUS LVar1;
  
  hKey = (HKEY)FUN_004064d5(param_1,&param_3);
  if (hKey == (HKEY)0x0) {
    LVar1 = 6;
  }
  else {
    LVar1 = RegOpenKeyExW(hKey,param_2,0,param_3,param_4);
  }
  return LVar1;
}



/* ===== FUN_00406584 @ 00406584 size=51 ===== */

LSTATUS FUN_00406584(uint param_1,LPCWSTR param_2,REGSAM param_3,PHKEY param_4)

{
  HKEY hKey;
  LSTATUS LVar1;
  
  hKey = (HKEY)FUN_004064d5(param_1,&param_3);
  if (hKey == (HKEY)0x0) {
    LVar1 = 6;
  }
  else {
    LVar1 = RegCreateKeyExW(hKey,param_2,0,(LPWSTR)0x0,0,param_3,(LPSECURITY_ATTRIBUTES)0x0,param_4,
                            (LPDWORD)0x0);
  }
  return LVar1;
}



/* ===== FUN_004065b7 @ 004065b7 size=121 ===== */

void FUN_004065b7(uint param_1,LPCWSTR param_2,LPCWSTR param_3,LPBYTE param_4,HKEY param_5)

{
  LPBYTE pBVar1;
  LSTATUS LVar2;
  DWORD local_8;
  
  local_8 = 0x800;
  LVar2 = FUN_00406556(param_1,param_2,-(uint)(param_5 != (HKEY)0x0) & 0x100 | 0x20019,&param_5);
  pBVar1 = param_4;
  if (LVar2 == 0) {
    LVar2 = RegQueryValueExW(param_5,param_3,(LPDWORD)0x0,(LPDWORD)&param_2,param_4,&local_8);
    RegCloseKey(param_5);
    pBVar1[0x7fe] = '\0';
    pBVar1[0x7ff] = '\0';
    if (LVar2 == 0) {
      if (param_2 == (LPCWSTR)0x1) {
        return;
      }
      if (param_2 == (LPCWSTR)0x2) {
        return;
      }
    }
  }
  pBVar1[0] = '\0';
  pBVar1[1] = '\0';
  return;
}



/* ===== FUN_00406630 @ 00406630 size=25 ===== */

void FUN_00406630(LPWSTR param_1,undefined4 param_2)

{
  wsprintfW(param_1,L"%d",param_2);
  return;
}



/* ===== FUN_00406649 @ 00406649 size=160 ===== */

int FUN_00406649(ushort *param_1)

{
  ushort uVar1;
  ushort uVar2;
  ushort *puVar3;
  uint uVar4;
  int iVar5;
  uint uVar6;
  int local_c;
  int local_8;
  
  local_8 = 0;
  uVar2 = 10;
  local_c = 1;
  uVar6 = 0x39;
  if (*param_1 == 0x2d) {
    param_1 = param_1 + 1;
    local_c = -1;
  }
  puVar3 = param_1;
  if (*param_1 == 0x30) {
    puVar3 = param_1 + 1;
    uVar1 = *puVar3;
    if ((0x2f < uVar1) && (uVar1 < 0x38)) {
      uVar2 = 8;
      uVar6 = 0x37;
    }
    if ((uVar1 & 0xffdf) == 0x58) {
      uVar2 = 0x10;
      puVar3 = param_1 + 2;
    }
  }
  do {
    uVar4 = (uint)*puVar3;
    puVar3 = puVar3 + 1;
    if ((uVar4 < 0x30) || (uVar6 < uVar4)) {
      if ((uVar2 != 0x10) || (((uVar4 & 0xffffffdf) < 0x41 || (0x46 < (uVar4 & 0xffffffdf))))) {
        return local_c * local_8;
      }
      iVar5 = (uVar4 & 7) + 9;
    }
    else {
      iVar5 = uVar4 - 0x30;
    }
    local_8 = (uint)uVar2 * local_8 + iVar5;
  } while( true );
}



/* ===== FUN_004066e9 @ 004066e9 size=22 ===== */

void FUN_004066e9(LPWSTR param_1,LPCWSTR param_2)

{
  lstrcpynW(param_1,param_2,0x400);
  return;
}



/* ===== FUN_0040670b @ 0040670b size=27 ===== */

void __cdecl FUN_0040670b(LPCWSTR param_1,LPSTR param_2,int param_3)

{
  WideCharToMultiByte(0,0,param_1,-1,param_2,param_3,(LPCSTR)0x0,(LPBOOL)0x0);
  return;
}



/* ===== FUN_00406726 @ 00406726 size=625 ===== */

void FUN_00406726(LPWSTR param_1,int param_2)

{
  byte bVar1;
  WCHAR WVar2;
  LPWSTR pWVar3;
  FARPROC pFVar4;
  LPCITEMIDLIST pidl;
  BOOL BVar5;
  int iVar6;
  uint uVar7;
  uint uVar8;
  LPWSTR lpBuffer;
  WCHAR *pWVar9;
  WCHAR *pWVar10;
  uint local_10 [4];
  
  pWVar3 = param_1;
  if (param_2 < 0) {
    param_2 = *(int *)(DAT_00428a3c - (param_2 * 4 + 4));
  }
  pWVar10 = (WCHAR *)(DAT_00429a98 + param_2 * 2);
  lpBuffer = &DAT_00427a00;
  if (((LPWSTR)0x4279ff < param_1) && ((uint)((int)(param_1 + -0x213d00) >> 1) < 0x800)) {
    param_1 = (LPWSTR)0x0;
    lpBuffer = pWVar3;
  }
  do {
    while( true ) {
      WVar2 = *pWVar10;
      if ((WVar2 == L'\0') || (0x7ff < (int)((uint)(lpBuffer + -0x213d00) & 0xfffffffe))) {
        *lpBuffer = L'\0';
        if (param_1 != (LPWSTR)0x0) {
          FUN_004066e9(param_1,&DAT_00427a00);
        }
        return;
      }
      pWVar9 = pWVar10 + 1;
      if ((ushort)WVar2 < 4) break;
      if (WVar2 == L'\x04') {
        *lpBuffer = *pWVar9;
        lpBuffer = lpBuffer + 1;
        pWVar10 = pWVar10 + 2;
      }
      else {
        *lpBuffer = WVar2;
        lpBuffer = lpBuffer + 1;
        pWVar10 = pWVar9;
      }
    }
    bVar1 = (byte)*pWVar9;
    local_10[1] = (uint)bVar1;
    uVar7 = (*(byte *)((int)pWVar10 + 3) & 0x7f) << 7 | bVar1 & 0x7f;
    local_10[0] = local_10[1] | 0x8000;
    uVar8 = (uint)*(byte *)((int)pWVar10 + 3);
    local_10[3] = uVar8;
    local_10[2] = uVar8 | 0x8000;
    if (WVar2 == L'\x02') {
      param_2 = 2;
      if (DAT_00429ae4 != 0) {
        param_2 = 4;
      }
      if ((char)bVar1 < '\0') {
        FUN_004065b7(0x80000002,L"Software\\Microsoft\\Windows\\CurrentVersion",
                     (LPCWSTR)(DAT_00429a98 + (local_10[1] & 0x3f) * 2),(LPBYTE)lpBuffer,
                     (HKEY)(local_10[1] & 0x40));
        if (*lpBuffer == L'\0') {
          FUN_00406726(lpBuffer,uVar8);
          goto LAB_004068e0;
        }
LAB_004068e5:
        if (uVar8 == 0x1a) {
          lstrcatW(lpBuffer,L"\\Microsoft\\Internet Explorer\\Quick Launch");
        }
      }
      else {
        if (local_10[1] == 0x25) {
          GetSystemDirectoryW(lpBuffer,0x400);
        }
        else {
          if (local_10[1] == 0x24) {
            GetWindowsDirectoryW(lpBuffer,0x400);
            param_2 = 0;
          }
          if (param_2 != 0) {
            do {
              param_2 = param_2 + -1;
              uVar8 = local_10[param_2];
              if ((DAT_00429a64 != (code *)0x0) &&
                 (iVar6 = (*DAT_00429a64)(DAT_00429a68,uVar8 & 0xffffffbf,0,0,lpBuffer), iVar6 == 0)
                 ) break;
              pFVar4 = FUN_00406add(7);
              pidl = (LPCITEMIDLIST)(*pFVar4)(DAT_00429a68,uVar8 & 0xbf,uVar8 & 0x8000);
              if (pidl != (LPCITEMIDLIST)0x0) {
                BVar5 = SHGetPathFromIDListW(pidl,lpBuffer);
                CoTaskMemFree(pidl);
                if (BVar5 != 0) break;
              }
              *lpBuffer = L'\0';
            } while (param_2 != 0);
            uVar8 = local_10[3];
          }
        }
LAB_004068e0:
        if (*lpBuffer != L'\0') goto LAB_004068e5;
      }
LAB_004068f5:
      FUN_00406997(lpBuffer);
    }
    else if (WVar2 == L'\x03') {
      if (uVar7 == 0x1d) {
        FUN_00406630(lpBuffer,DAT_00429a68);
      }
      else {
        FUN_004066e9(lpBuffer,(LPCWSTR)(&DAT_0042a000 + uVar7 * 0x800));
      }
      if (uVar7 - 0x15 < 7) goto LAB_004068f5;
    }
    else if (WVar2 == L'\x01') {
      FUN_00406726(lpBuffer,-1 - uVar7);
    }
    iVar6 = lstrlenW(lpBuffer);
    lpBuffer = lpBuffer + iVar6;
    pWVar10 = pWVar10 + 2;
  } while( true );
}



/* ===== FUN_00406997 @ 00406997 size=175 ===== */

void FUN_00406997(LPCWSTR param_1)

{
  WCHAR WVar1;
  int iVar2;
  short *psVar3;
  LPWSTR pWVar4;
  LPCWSTR lpsz;
  LPCWSTR lpsz_00;
  
  if ((((*param_1 == L'\\') && (param_1[1] == L'\\')) && (param_1[2] == L'?')) &&
     (param_1[3] == L'\\')) {
    param_1 = param_1 + 4;
  }
  if ((*param_1 != L'\0') && (iVar2 = FUN_0040602f((ushort *)param_1), iVar2 != 0)) {
    param_1 = param_1 + 2;
  }
  WVar1 = *param_1;
  lpsz_00 = param_1;
  lpsz = param_1;
  while (WVar1 != L'\0') {
    if ((0x1f < (ushort)WVar1) &&
       (psVar3 = (short *)FUN_00405fe5(u____<>____0040a5cc,WVar1), *psVar3 == 0)) {
      pWVar4 = CharNextW(lpsz_00);
      FUN_00406194((undefined1 *)lpsz,(int)lpsz_00,(int)pWVar4 - (int)lpsz_00 >> 1);
      lpsz = CharNextW(lpsz);
    }
    lpsz_00 = CharNextW(lpsz_00);
    WVar1 = *lpsz_00;
  }
  *lpsz = L'\0';
  while( true ) {
    lpsz = CharPrevW(param_1,lpsz);
    if ((*lpsz != L' ') && (*lpsz != L'\\')) break;
    *lpsz = L'\0';
    if (lpsz <= param_1) {
      return;
    }
  }
  return;
}



/* ===== FUN_00406a46 @ 00406a46 size=39 ===== */

undefined * FUN_00406a46(LPCWSTR param_1)

{
  HANDLE hFindFile;
  undefined *puVar1;
  
  hFindFile = FindFirstFileW(param_1,(LPWIN32_FIND_DATAW)&DAT_00425fa0);
  if (hFindFile == (HANDLE)0xffffffff) {
    puVar1 = (undefined *)0x0;
  }
  else {
    FindClose(hFindFile);
    puVar1 = &DAT_00425fa0;
  }
  return puVar1;
}



/* ===== FUN_00406a6d @ 00406a6d size=112 ===== */

void FUN_00406a6d(undefined4 param_1)

{
  UINT UVar1;
  int iVar2;
  WCHAR local_240 [286];
  
  UVar1 = GetSystemDirectoryW(local_240,0x104);
  if (0x104 < UVar1) {
    UVar1 = 0;
  }
  if ((UVar1 == 0) || (local_240[UVar1 - 1] == L'\\')) {
    iVar2 = 1;
  }
  else {
    iVar2 = 0;
  }
  wsprintfW(local_240 + UVar1,u__s_S_dll_0040a5e0,&DAT_0040a014 + iVar2 * 2,param_1);
  LoadLibraryExW(local_240,(HANDLE)0x0,8);
  return;
}



/* ===== FUN_00406add @ 00406add size=60 ===== */

FARPROC FUN_00406add(int param_1)

{
  LPCSTR lpModuleName;
  HMODULE hModule;
  FARPROC pFVar1;
  
  lpModuleName = (&PTR_s_KERNEL32_0040a408)[param_1 * 2];
  hModule = GetModuleHandleA(lpModuleName);
  if ((hModule == (HMODULE)0x0) &&
     (hModule = (HMODULE)FUN_00406a6d(lpModuleName), hModule == (HMODULE)0x0)) {
    return (FARPROC)0x0;
  }
  pFVar1 = GetProcAddress(hModule,(&PTR_s_SetDefaultDllDirectories_0040a40c)[param_1 * 2]);
  return pFVar1;
}



/* ===== FUN_00406b19 @ 00406b19 size=51 ===== */

void FUN_00406b19(UINT param_1)

{
  BOOL BVar1;
  MSG local_20;
  
  while( true ) {
    BVar1 = PeekMessageW(&local_20,(HWND)0x0,param_1,param_1,1);
    if (BVar1 == 0) break;
    DispatchMessageW(&local_20);
  }
  return;
}



/* ===== FUN_00406b4c @ 00406b4c size=60 ===== */

FARPROC FUN_00406b4c(HMODULE param_1,LPCWSTR param_2)

{
  int iVar1;
  FARPROC pFVar2;
  CHAR local_104 [256];
  
  iVar1 = FUN_0040670b(param_2,local_104,0x100);
  if (iVar1 == 0) {
    pFVar2 = (FARPROC)0x0;
  }
  else {
    pFVar2 = GetProcAddress(param_1,local_104);
  }
  return pFVar2;
}



/* ===== FUN_00406b88 @ 00406b88 size=66 ===== */

DWORD FUN_00406b88(HANDLE param_1)

{
  DWORD DVar1;
  DWORD local_8;
  
  DVar1 = WaitForSingleObject(param_1,100);
  while (DVar1 == 0x102) {
    FUN_00406b19(0xf);
    DVar1 = WaitForSingleObject(param_1,100);
  }
  GetExitCodeProcess(param_1,&local_8);
  return local_8;
}



/* ===== FUN_00406bca @ 00406bca size=110 ===== */

uint FUN_00406bca(uint param_1,byte *param_2,int param_3)

{
  uint uVar1;
  uint uVar2;
  int iVar3;
  
  if (DAT_004275f4 == 0) {
    uVar2 = 0;
    do {
      iVar3 = 8;
      uVar1 = uVar2;
      do {
        uVar1 = uVar1 >> 1 ^ -(uint)((uVar1 & 1) != 0) & 0xedb88320;
        iVar3 = iVar3 + -1;
      } while (iVar3 != 0);
      (&DAT_004275f0)[uVar2] = uVar1;
      uVar2 = uVar2 + 1;
    } while ((int)uVar2 < 0x100);
  }
  uVar2 = ~param_1;
  if (param_3 != 0) {
    do {
      uVar2 = uVar2 >> 8 ^ (&DAT_004275f0)[uVar2 & 0xff ^ (uint)*param_2];
      param_2 = param_2 + 1;
      param_3 = param_3 + -1;
    } while (param_3 != 0);
  }
  return ~uVar2;
}



/* ===== FUN_00406c38 @ 00406c38 size=32 ===== */

void __fastcall FUN_00406c38(int param_1)

{
  int iVar1;
  
  iVar1 = 0x80;
  do {
    iVar1 = iVar1 + -1;
    *(undefined1 *)(iVar1 + param_1) = 0;
  } while (iVar1 != 0);
  *(undefined4 *)(param_1 + 0x78) = 0xffffffff;
  *(undefined4 *)(param_1 + 0x68) = 1;
  *(undefined4 *)(param_1 + 100) = 1;
  *(undefined4 *)(param_1 + 0x60) = 1;
  *(undefined4 *)(param_1 + 0x5c) = 1;
  return;
}



/* ===== FUN_00406c58 @ 00406c58 size=2642 ===== */

undefined4 __fastcall FUN_00406c58(SIZE_T *param_1)

{
  byte bVar1;
  ushort uVar2;
  ulonglong uVar3;
  ulonglong uVar4;
  SIZE_T dwBytes;
  byte *pbVar5;
  byte *pbVar6;
  uint uVar7;
  uint uVar8;
  sbyte sVar9;
  int iVar10;
  uint uVar11;
  ushort *puVar12;
  SIZE_T *pSVar13;
  SIZE_T *pSVar14;
  bool bVar15;
  SIZE_T local_8c [5];
  uint local_78;
  byte *local_74;
  int local_70;
  byte *local_6c;
  int local_68;
  uint local_64;
  byte local_60;
  byte local_5f;
  ushort *local_5c;
  ushort *local_58;
  int local_54;
  uint local_50;
  uint local_4c;
  uint local_48;
  uint local_44;
  undefined4 local_40;
  int local_3c;
  int local_38;
  int local_34;
  uint local_30;
  uint local_2c;
  uint local_28;
  uint local_24;
  uint local_20;
  uint local_1c;
  uint local_18;
  uint local_14;
  uint local_10;
  HGLOBAL local_c;
  HGLOBAL local_8;
  
  pSVar13 = param_1;
  pSVar14 = local_8c;
  for (iVar10 = 0x22; iVar10 != 0; iVar10 = iVar10 + -1) {
    *pSVar14 = *pSVar13;
    pSVar13 = pSVar13 + 1;
    pSVar14 = pSVar14 + 1;
  }
  if (local_34 == -1) {
    return 1;
  }
  uVar11 = local_48;
  puVar12 = local_58;
LAB_00406c8b:
  do {
    uVar7 = local_24;
    uVar8 = local_30;
    pbVar6 = local_6c;
    pbVar5 = local_74;
    switch(local_8c[0]) {
    case 0:
      if (local_70 == 0) goto LAB_0040768d;
      local_70 = local_70 + -1;
      local_74 = local_74 + 1;
      bVar1 = *pbVar5;
      if (0xe1 < bVar1) {
        return 0xffffffff;
      }
      uVar3 = (ulonglong)((uint)bVar1 % 0x2d);
      uVar4 = uVar3 % 9;
      local_40 = (int)uVar4;
      sVar9 = (sbyte)((ulonglong)(uint)bVar1 / 0x2d);
      local_20 = (1 << sVar9) - 1;
      local_1c = (1 << (sbyte)(uVar3 / 9)) - 1;
      iVar10 = (0x300 << (char)uVar4 + sVar9) + 0x736;
      dwBytes = iVar10 * 2;
      if (dwBytes != local_8c[4]) {
        if (local_8 != (HGLOBAL)0x0) {
          GlobalFree(local_8);
        }
        local_8 = GlobalAlloc(0x40,dwBytes);
        if (local_8 == (HGLOBAL)0x0) {
          return 0xffffffff;
        }
        local_8c[4] = dwBytes;
      }
      while (iVar10 != 0) {
        iVar10 = iVar10 + -1;
        *(undefined2 *)((int)local_8 + iVar10 * 2) = 0x400;
      }
      local_44 = 0;
      for (local_4c = 0; (int)local_4c < 4; local_4c = local_4c + 1) {
switchD_00406c9a_caseD_1:
        if (local_70 == 0) {
          local_8c[0] = 1;
          goto LAB_0040768d;
        }
        local_70 = local_70 + -1;
        local_44 = local_44 | (uint)*local_74 << ((byte)(local_4c << 3) & 0x1f);
        local_74 = local_74 + 1;
      }
      if (local_44 != local_78) {
        local_78 = local_44;
        if (local_c != (HGLOBAL)0x0) {
          GlobalFree(local_c);
        }
        local_c = GlobalAlloc(0x40,local_44);
        if (local_c == (HGLOBAL)0x0) {
          return 0xffffffff;
        }
      }
      local_4c = 5;
      *(undefined1 *)((int)local_c + (local_78 - 1)) = 0;
      while (uVar8 = local_4c, local_4c = local_4c - 1, uVar8 != 0) {
switchD_00406c9a_caseD_3:
        if (local_70 == 0) {
          local_8c[0] = 3;
          goto LAB_0040768d;
        }
        local_70 = local_70 + -1;
        bVar1 = *local_74;
        local_74 = local_74 + 1;
        local_10 = local_10 << 8 | (uint)bVar1;
      }
    case 2:
      local_8c[1] = 6;
      local_50 = local_64 & local_20;
      puVar12 = (ushort *)((int)local_8 + (local_3c * 0x10 + (local_64 & local_20)) * 2);
      break;
    case 1:
      goto switchD_00406c9a_caseD_1;
    case 3:
      goto switchD_00406c9a_caseD_3;
    case 4:
      goto switchD_00406c9a_caseD_4;
    case 5:
      goto switchD_00406c9a_caseD_5;
    case 6:
      if (local_44 != 0) {
        local_38 = 1;
        local_8c[1] = 7;
        puVar12 = (ushort *)((int)local_8 + local_3c * 2 + 0x180);
        break;
      }
      local_5c = (ushort *)
                 (((uint)(local_60 >> (8 - (byte)local_40 & 0x1f)) +
                  ((local_64 & local_1c) << ((byte)local_40 & 0x1f))) * 0x600 + 0xe6c + (int)local_8
                 );
      if (local_3c < 4) {
        local_3c = 0;
      }
      else if (local_3c < 10) {
        local_3c = local_3c + -3;
      }
      else {
        local_3c = local_3c + -6;
      }
      if (local_38 != 0) {
        uVar8 = local_18 - local_30;
        if (local_78 <= uVar8) {
          uVar8 = uVar8 + local_78;
        }
        uVar11 = 1;
        local_5f = *(byte *)(uVar8 + (int)local_c);
        do {
          bVar1 = local_5f;
          local_5f = local_5f << 1;
          local_4c = (uint)(bVar1 >> 7);
          puVar12 = local_5c + ((bVar1 >> 7) + 1) * 0x100 + uVar11;
          uVar2 = *puVar12;
          local_58 = puVar12;
          uVar8 = (local_14 >> 0xb) * (uint)uVar2;
          bVar15 = uVar8 <= local_10;
          if (bVar15) {
            local_14 = local_14 - uVar8;
            local_10 = local_10 - uVar8;
            local_44 = 1;
            uVar11 = uVar11 * 2 + 1;
            *puVar12 = uVar2 - (uVar2 >> 5);
          }
          else {
            local_44 = 0;
            local_14 = uVar8;
            uVar11 = uVar11 * 2;
            *puVar12 = (short)((int)(0x800 - (uint)uVar2) >> 5) + uVar2;
          }
          local_44 = (uint)bVar15;
          local_48 = uVar11;
          if (local_14 < 0x1000000) {
switchD_00406c9a_caseD_d:
            if (local_70 == 0) {
              local_8c[0] = 0xd;
              goto LAB_0040768d;
            }
            local_14 = local_14 << 8;
            bVar1 = *local_74;
            local_70 = local_70 + -1;
            local_74 = local_74 + 1;
            local_10 = local_10 << 8 | (uint)bVar1;
          }
          if (local_4c != local_44) goto LAB_00406f7e;
        } while ((int)uVar11 < 0x100);
        goto LAB_00406fe2;
      }
      uVar11 = 1;
      do {
        puVar12 = local_5c + uVar11;
        uVar2 = *puVar12;
        local_58 = puVar12;
        uVar8 = (local_14 >> 0xb) * (uint)uVar2;
        if (local_10 < uVar8) {
          local_14 = uVar8;
          uVar11 = uVar11 * 2;
          *puVar12 = (short)((int)(0x800 - (uint)uVar2) >> 5) + uVar2;
        }
        else {
          local_14 = local_14 - uVar8;
          local_10 = local_10 - uVar8;
          uVar11 = uVar11 * 2 + 1;
          *puVar12 = uVar2 - (uVar2 >> 5);
        }
        local_48 = uVar11;
        if (local_14 < 0x1000000) {
switchD_00406c9a_caseD_f:
          if (local_70 == 0) {
            local_8c[0] = 0xf;
            goto LAB_0040768d;
          }
          local_14 = local_14 << 8;
          bVar1 = *local_74;
          local_70 = local_70 + -1;
          local_74 = local_74 + 1;
          local_10 = local_10 << 8 | (uint)bVar1;
        }
      } while ((int)uVar11 < 0x100);
      goto LAB_00406fe6;
    case 7:
      if (local_44 != 1) {
        local_8c[2] = 0x16;
        local_24 = local_28;
        local_28 = local_2c;
        local_2c = local_30;
        local_3c = ((6 < local_3c) - 1 & 0xfffffffd) + 10;
        local_5c = (ushort *)((int)local_8 + 0x664);
        goto switchD_00406c9a_caseD_11;
      }
      local_8c[1] = 8;
      puVar12 = (ushort *)((int)local_8 + local_3c * 2 + 0x198);
      break;
    case 8:
      if (local_44 == 0) {
        local_8c[1] = 9;
        puVar12 = (ushort *)((int)local_8 + ((local_3c + 0xf) * 0x10 + local_50) * 2);
      }
      else {
        local_8c[1] = 10;
        puVar12 = (ushort *)((int)local_8 + local_3c * 2 + 0x1b0);
      }
      break;
    case 9:
      if (local_44 != 0) goto LAB_0040720e;
      if (local_64 == 0) {
        return 0xffffffff;
      }
      local_3c = (uint)(6 < local_3c) * 2 + 9;
    case 0x1b:
      if (local_68 == 0) {
        local_8c[0] = 0x1b;
        goto LAB_0040768d;
      }
      uVar8 = local_18 - local_30;
      if (local_78 <= uVar8) {
        uVar8 = uVar8 + local_78;
      }
      local_60 = *(byte *)(uVar8 + (int)local_c);
      *(byte *)(local_18 + (int)local_c) = local_60;
      local_64 = local_64 + 1;
      local_6c = local_6c + 1;
      local_68 = local_68 + -1;
      *pbVar6 = local_60;
      goto LAB_004071b2;
    case 10:
      if (local_44 == 0) goto LAB_00407205;
      local_8c[1] = 0xb;
      puVar12 = (ushort *)((int)local_8 + local_3c * 2 + 0x1c8);
      break;
    case 0xb:
      if (local_44 == 0) {
        uVar7 = local_28;
      }
      else {
        local_24 = local_28;
      }
      local_28 = local_2c;
      local_2c = uVar7;
LAB_00407205:
      local_30 = local_2c;
      local_2c = uVar8;
LAB_0040720e:
      local_8c[2] = 0x15;
      local_5c = (ushort *)((int)local_8 + 0xa68);
    case 0x11:
switchD_00406c9a_caseD_11:
      local_8c[1] = 0x12;
      puVar12 = local_5c;
      break;
    case 0xc:
      while (local_70 != 0) {
        local_14 = local_14 << 8;
        bVar1 = *local_74;
        local_70 = local_70 + -1;
        local_74 = local_74 + 1;
        local_10 = local_10 << 8 | (uint)bVar1;
        uVar8 = local_30;
        do {
          local_4c = local_4c - 1;
LAB_004072d6:
          if ((int)local_4c < 1) {
            local_44 = 4;
            local_30 = uVar8 + uVar11 * 0x10;
            local_5c = (ushort *)((int)local_8 + 0x644);
            goto LAB_0040731a;
          }
          uVar11 = uVar11 * 2;
          local_14 = local_14 >> 1;
          local_48 = uVar11;
          if (local_14 <= local_10) {
            local_10 = local_10 - local_14;
            uVar11 = uVar11 | 1;
            local_48 = uVar11;
          }
        } while (0xffffff < local_14);
      }
      local_8c[0] = 0xc;
      goto LAB_0040768d;
    case 0xd:
      goto switchD_00406c9a_caseD_d;
    case 0xe:
      goto switchD_00406c9a_caseD_e;
    case 0xf:
      goto switchD_00406c9a_caseD_f;
    case 0x10:
      goto switchD_00406c9a_caseD_10;
    case 0x12:
      if (local_44 == 0) {
        local_34 = 0;
        iVar10 = local_50 * 8 + 2;
LAB_00407454:
        local_5c = local_5c + iVar10;
        local_44 = 3;
        goto LAB_00407531;
      }
      local_8c[1] = 0x13;
      puVar12 = local_5c + 1;
      break;
    case 0x13:
      if (local_44 == 0) {
        local_34 = 8;
        iVar10 = local_50 * 8 + 0x82;
        goto LAB_00407454;
      }
      local_5c = local_5c + 0x102;
      local_34 = 0x10;
      local_44 = 8;
LAB_00407531:
      local_8c[3] = 0x14;
    case 0x17:
switchD_00406c9a_caseD_17:
      local_54 = 1;
      for (local_4c = local_44; 0 < (int)local_4c; local_4c = local_4c - 1) {
        puVar12 = local_5c + local_54;
        local_58 = puVar12;
        uVar2 = *puVar12;
        uVar11 = (local_14 >> 0xb) * (uint)uVar2;
        if (local_10 < uVar11) {
          local_14 = uVar11;
          local_54 = local_54 << 1;
          *puVar12 = (short)((int)(0x800 - (uint)uVar2) >> 5) + uVar2;
        }
        else {
          local_14 = local_14 - uVar11;
          local_10 = local_10 - uVar11;
          *puVar12 = uVar2 - (uVar2 >> 5);
          local_54 = local_54 * 2 + 1;
        }
        if (local_14 < 0x1000000) {
switchD_00406c9a_caseD_18:
          if (local_70 == 0) {
            local_8c[0] = 0x18;
            goto LAB_0040768d;
          }
          local_14 = local_14 << 8;
          bVar1 = *local_74;
          local_70 = local_70 + -1;
          local_74 = local_74 + 1;
          local_10 = local_10 << 8 | (uint)bVar1;
        }
      }
      uVar11 = local_54 - (1 << ((byte)local_44 & 0x1f));
      local_48 = uVar11;
      local_8c[0] = local_8c[3];
      goto LAB_004074ef;
    case 0x14:
      local_34 = local_34 + uVar11;
      local_8c[0] = local_8c[2];
      goto LAB_004074ef;
    case 0x15:
      local_3c = ((6 < local_3c) - 1 & 0xfffffffd) + 0xb;
      goto LAB_004073d6;
    case 0x16:
      iVar10 = local_34;
      if (3 < local_34) {
        iVar10 = 3;
      }
      local_44 = 6;
      local_8c[3] = 0x19;
      local_5c = (ushort *)(iVar10 * 0x80 + 0x360 + (int)local_8);
      goto switchD_00406c9a_caseD_17;
    case 0x18:
      goto switchD_00406c9a_caseD_18;
    case 0x19:
      if ((int)uVar11 < 4) {
        local_30 = uVar11;
      }
      else {
        iVar10 = (int)uVar11 >> 1;
        local_44 = iVar10 - 1;
        uVar8 = (uint)((byte)uVar11 & 1 | 2) << ((byte)local_44 & 0x1f);
        local_30 = uVar8;
        if (0xd < (int)uVar11) {
          uVar11 = 0;
          local_4c = iVar10 - 5;
          goto LAB_004072d6;
        }
        local_5c = (ushort *)((int)local_8 + (uVar8 - uVar11) * 2 + 0x55e);
LAB_0040731a:
        uVar11 = 0;
        local_54 = 1;
        local_48 = 0;
        for (local_4c = 0; (int)local_4c < (int)local_44; local_4c = local_4c + 1) {
          puVar12 = local_5c + local_54;
          local_58 = puVar12;
          uVar2 = *puVar12;
          uVar8 = (local_14 >> 0xb) * (uint)uVar2;
          if (local_10 < uVar8) {
            local_14 = uVar8;
            local_54 = local_54 << 1;
            *puVar12 = (short)((int)(0x800 - (uint)uVar2) >> 5) + uVar2;
          }
          else {
            local_14 = local_14 - uVar8;
            local_10 = local_10 - uVar8;
            uVar11 = local_48 | 1 << ((byte)local_4c & 0x1f);
            local_48 = uVar11;
            *puVar12 = uVar2 - (uVar2 >> 5);
            local_54 = local_54 * 2 + 1;
          }
          if (local_14 < 0x1000000) {
switchD_00406c9a_caseD_10:
            if (local_70 == 0) {
              local_8c[0] = 0x10;
              goto LAB_0040768d;
            }
            local_14 = local_14 << 8;
            bVar1 = *local_74;
            local_70 = local_70 + -1;
            local_74 = local_74 + 1;
            local_10 = local_10 << 8 | (uint)bVar1;
          }
        }
        local_30 = local_30 + uVar11;
      }
      local_30 = local_30 + 1;
LAB_004073d6:
      if (local_30 == 0) {
        local_34 = 0xffffffff;
        goto LAB_0040768d;
      }
      if (local_64 < local_30) {
        return 0xffffffff;
      }
      local_34 = local_34 + 2;
      local_64 = local_64 + local_34;
switchD_00406c9a_caseD_1c:
      do {
        pbVar5 = local_6c;
        if (local_68 == 0) {
          local_8c[0] = 0x1c;
          goto LAB_0040768d;
        }
        uVar8 = local_18 - local_30;
        if (local_78 <= uVar8) {
          uVar8 = uVar8 + local_78;
        }
        local_60 = *(byte *)(uVar8 + (int)local_c);
        *(byte *)(local_18 + (int)local_c) = local_60;
        local_6c = local_6c + 1;
        local_68 = local_68 + -1;
        local_34 = local_34 + -1;
        *pbVar5 = local_60;
        local_18 = (local_18 + 1) % local_78;
      } while (0 < local_34);
      goto LAB_004071b5;
    case 0x1a:
      goto switchD_00406c9a_caseD_1a;
    case 0x1c:
      goto switchD_00406c9a_caseD_1c;
    default:
      return 0xffffffff;
    }
    local_58 = puVar12;
switchD_00406c9a_caseD_4:
    uVar2 = *puVar12;
    uVar8 = (local_14 >> 0xb) * (uint)uVar2;
    bVar15 = uVar8 <= local_10;
    if (bVar15) {
      local_14 = local_14 - uVar8;
      local_10 = local_10 - uVar8;
      local_44 = 1;
      *puVar12 = uVar2 - (uVar2 >> 5);
    }
    else {
      local_14 = uVar8;
      local_44 = 0;
      *puVar12 = (short)((int)(0x800 - (uint)uVar2) >> 5) + uVar2;
    }
    local_44 = (uint)bVar15;
    if (local_14 < 0x1000000) {
switchD_00406c9a_caseD_5:
      if (local_70 == 0) {
        local_8c[0] = 5;
        goto LAB_0040768d;
      }
      local_14 = local_14 << 8;
      bVar1 = *local_74;
      local_70 = local_70 + -1;
      local_74 = local_74 + 1;
      local_10 = local_10 << 8 | (uint)bVar1;
    }
    local_8c[0] = local_8c[1];
LAB_004074ef:
  } while( true );
LAB_00406f7e:
  if ((int)uVar11 < 0x100) {
    puVar12 = local_5c + uVar11;
    uVar2 = *puVar12;
    local_58 = puVar12;
    uVar8 = (local_14 >> 0xb) * (uint)uVar2;
    if (local_10 < uVar8) {
      local_14 = uVar8;
      uVar11 = uVar11 * 2;
      *puVar12 = (short)((int)(0x800 - (uint)uVar2) >> 5) + uVar2;
    }
    else {
      local_14 = local_14 - uVar8;
      local_10 = local_10 - uVar8;
      uVar11 = uVar11 * 2 + 1;
      *puVar12 = uVar2 - (uVar2 >> 5);
    }
    local_48 = uVar11;
    if (local_14 < 0x1000000) {
switchD_00406c9a_caseD_e:
      if (local_70 == 0) {
        local_8c[0] = 0xe;
        goto LAB_0040768d;
      }
      local_14 = local_14 << 8;
      bVar1 = *local_74;
      local_70 = local_70 + -1;
      local_74 = local_74 + 1;
      local_10 = local_10 << 8 | (uint)bVar1;
    }
    goto LAB_00406f7e;
  }
LAB_00406fe2:
  local_38 = 0;
LAB_00406fe6:
  local_60 = (byte)local_48;
switchD_00406c9a_caseD_1a:
  if (local_68 == 0) {
    local_8c[0] = 0x1a;
LAB_0040768d:
    pSVar13 = local_8c;
    for (iVar10 = 0x22; iVar10 != 0; iVar10 = iVar10 + -1) {
      *param_1 = *pSVar13;
      pSVar13 = pSVar13 + 1;
      param_1 = param_1 + 1;
    }
    return 0;
  }
  local_64 = local_64 + 1;
  local_6c = local_6c + 1;
  local_68 = local_68 + -1;
  *pbVar6 = local_60;
  *(byte *)(local_18 + (int)local_c) = local_60;
LAB_004071b2:
  local_18 = (local_18 + 1) % local_78;
LAB_004071b5:
  local_8c[0] = 2;
  goto LAB_00406c8b;
}


