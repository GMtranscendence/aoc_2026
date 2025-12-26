#include <windows.h>
#include <stdio.h>

typedef struct {
  INT x;
  INT y;
} Dims;

BOOL IsNum(BYTE chr) {
  if (chr >= '0' && chr <= '9') {
    return TRUE;
  }
  return FALSE;
}

Dims DetermineDims(HANDLE hFile){
  BYTE tempBuffer[1]; 
  DWORD bytesRead;
  BOOL isFirstSpace;
  Dims dims = {0};

  while (TRUE) {
    ReadFile(hFile, tempBuffer, 1, &bytesRead, NULL);
    if (IsNum(tempBuffer[0])) {
      dims.x++;
      while (tempBuffer[0] != ' ' && tempBuffer[0] != '\r') {
        ReadFile(hFile, tempBuffer, 1, &bytesRead, NULL);
      }
    }
    else if (tempBuffer[0] == '\n') {
      dims.y++;
      break;
    }
  }

  while (TRUE) {
    ReadFile(hFile, tempBuffer, 1, &bytesRead, NULL);
    if (bytesRead == 0) {
      dims.y++;
      break;
    }

    else if (tempBuffer[0] == '\r') {
      dims.y++;
    }
  }
  //dims.y++;
  SetFilePointer(hFile, 0, NULL, FILE_BEGIN);
  return dims;
}

VOID ReadNumbers(HANDLE hFile, INT y, INT x, ULONGLONG buff[y][x]) {
  BYTE tempBuffer[1]; 
  DWORD bytesRead;
  BOOL isFirstSpace;
  ULONGLONG currNumber = 0;
  UINT newLineLen = 1;
  INT j = 0;
  for (INT i = 0; i < y - 1; i++) {
    while (TRUE) {
      ReadFile(hFile, tempBuffer, 1, &bytesRead, NULL);
      if (tempBuffer[0] == ' '){
        if (isFirstSpace){
          isFirstSpace = FALSE;
          buff[i][j] = currNumber;
          currNumber = 0;
          j++;
        } 
        continue;
      }
      else if (tempBuffer[0] == '\r') {
        buff[i][j] = currNumber;
        currNumber = 0;
        j = 0;
        break;
      }
      else {
        currNumber = currNumber * 10 + tempBuffer[0] - '0';
        isFirstSpace = TRUE;
      }
    }
    SetFilePointer(hFile, newLineLen, NULL, FILE_CURRENT);
  }
}

VOID ReadOperators(HANDLE hFile, INT y, INT x, ULONGLONG buff[y][x]) {
  BYTE tempBuffer[1]; 
  DWORD bytesRead;
  BOOL isFirstSpace;
  ULONGLONG currOperator;
  UINT newLineLen = 1;
  INT j = 0;
  while (TRUE) {
    ReadFile(hFile, tempBuffer, 1, &bytesRead, NULL);
    if (bytesRead == 0) {
      break;
    }

    if (tempBuffer[0] == '+' || tempBuffer[0] == '*') {
      buff[y-1][j] = tempBuffer[0];
      j++;
    }
  }
}

ULONGLONG Calculate(INT y, INT x, ULONGLONG buff[y][x]) {
  ULONGLONG res = 0;
  ULONGLONG tempRes;
  BOOL isMul = FALSE;
  BOOL isAdd = FALSE;
  for (INT i = 0; i < x; i++) {
    for (INT j = y - 1; j >= 0; j--) {
      if (j == 4 && buff[j][i] == '*') {
        tempRes = 1;
        isMul = TRUE;
      }
      else if (j == 4 && buff[j][i] == '+') {
        tempRes = 0;
        isAdd = TRUE;
      }
      else if (isMul) {
        tempRes *= buff[j][i];
      }
      else if (isAdd) {
        tempRes += buff[j][i];
      }
    }
    res += tempRes;
    isMul = FALSE;
    isAdd = FALSE;
  }
  return res;
}

INT main() {
  HANDLE hFile = CreateFileA("input.txt", GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
  ULONGLONG result;
  Dims dims = DetermineDims(hFile);
  ULONGLONG buff[dims.y][dims.x];
  BYTE currOperation;

  ReadNumbers(hFile, dims.y, dims.x, buff);
  ReadOperators(hFile, dims.y, dims.x, buff);
  result = Calculate(dims.y, dims.x, buff);

  // too lazy to use WinAPI here, microshit doesnt have a normal function to display numbers instead of strings
  printf("res %I64u\n", result);
  return 0;
}
