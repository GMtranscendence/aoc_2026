#include <windows.h>
#include <stdio.h>

typedef struct {
  INT full_x;
  INT x;
  INT y;
} Dims;

typedef struct {
  INT len;
  BYTE op;
} NumLenAndOp;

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
      dims.full_x++;
      dims.x++;
      while (tempBuffer[0] != ' ' && tempBuffer[0] != '\r') {
        dims.full_x++;
        ReadFile(hFile, tempBuffer, 1, &bytesRead, NULL);
      }
    }
    else if (tempBuffer[0] == '\n') {
      dims.y++;
      dims.full_x--;
      break;
    }
    else {
      dims.full_x++;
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
  SetFilePointer(hFile, 0, NULL, FILE_BEGIN);
  return dims;
}

NumLenAndOp DetermineNumberLenAndOperator(INT currIndex, INT x, BYTE buff[x]) {
  NumLenAndOp numLenAndOp;
  numLenAndOp.len = 0;
  while (buff[currIndex--] == ' ') {
    numLenAndOp.len++;
  } 
  numLenAndOp.len++;
  numLenAndOp.op = buff[++currIndex];

  return numLenAndOp;
}

ULONGLONG Calculate(INT y, INT x, BYTE buff[y][x]) {
  ULONGLONG res = 0;
  ULONGLONG tempRes;
  ULONGLONG currNumber = 0;

  for (INT i = x - 1; i >= 0; i--) {
    NumLenAndOp numLenAndOp = DetermineNumberLenAndOperator(i, x, buff[4]);
    if (numLenAndOp.op == '*') {
      tempRes = 1;
    }
    else if (numLenAndOp.op == '+') {
      tempRes = 0;
    }

    for (INT j = 0; j < numLenAndOp.len; j++) {
      for (INT k = 0; k < 4; k++){
        if (buff[k][i-j] != ' ') {
          currNumber = currNumber * 10 + buff[k][i-j] - '0';
        } 
      }
      if (numLenAndOp.op == '*'){
        tempRes *= currNumber;
      }
      else if (numLenAndOp.op == '+') {
        tempRes += currNumber;
      }
      currNumber = 0;
    }
    res += tempRes;
    i -= numLenAndOp.len;
  }
  return res;
}

VOID ReadAllPrintable(HANDLE hFile, INT y, INT x, BYTE buff[y][x]) {
  BYTE tempBuffer[x]; 
  DWORD bytesRead;
  UINT newLineLen = 1;
  INT i = 0;
  INT j = 0;

  for (INT i = 0; i < y; i++) {
    ReadFile(hFile, tempBuffer, x, &bytesRead, NULL);
    if (bytesRead == 0) {
      break;
    }
    for (INT j = 0; j < x; j++) {
      buff[i][j] = tempBuffer[j];
    }
    SetFilePointer(hFile, 2, NULL, FILE_CURRENT);
  }
}

INT main() {
  HANDLE hFile = CreateFileA("input.txt", GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
  ULONGLONG result = 0;
  Dims dims = DetermineDims(hFile);
  BYTE buff[dims.y][dims.full_x];
  BYTE currOperation;
  ReadAllPrintable(hFile, dims.y, dims.full_x, buff);

  result = Calculate(dims.y, dims.full_x, buff);

  printf("res %I64u\n", result);
  return 0;
}
