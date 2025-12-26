#include <windows.h>
#include <stdio.h>

typedef struct {
  INT x;
  INT y;
} Point;

INT DetermineDims(HANDLE hFile){
  BYTE tempBuffer[1]; 
  DWORD bytesRead;
  INT x = 0;

  while (TRUE) {
    ReadFile(hFile, tempBuffer, 1, &bytesRead, NULL);
    if (bytesRead == 0) {
      x++;
      break;
    }
    if (tempBuffer[0] == '\r') {
      x++;
    }
  }
  SetFilePointer(hFile, 0, NULL, FILE_BEGIN);
  return x;
}

VOID ReadPoints(HANDLE hFile, INT len, INT buff[len][2]) {
  INT i = 0, j = 0;
  DWORD bytesRead;
  BYTE tempBuffer[1];
  while (TRUE) {
    ReadFile(hFile, tempBuffer, 1, &bytesRead, NULL);
    if (bytesRead == 0) {
      break;
    }
    if (tempBuffer[0] == ',') {
      i++;
    }
    else if (tempBuffer[0] == '\r') {
      i--;
      j++;
    }
    else if (tempBuffer[0] >= '0' && tempBuffer[0] <= '9') {
      buff[j][i] = buff[j][i] * 10 + tempBuffer[0] - '0';
      //printf("reading... %d\n", buff[j][i]);
    }
  }
}

INT Abs(INT num) {
  if (num < 0) return -num;
  return num;
}

LONGLONG Calculate(INT len, INT buff[len][2]) {
  LONGLONG maxArea = 0;
  LONGLONG currArea;
  INT x1, y1, x2, y2;
  INT dx, dy;
  for (INT i = 0; i < len-1; i++) {
    for (INT j = i+1; j < len; j++) {
      x1 = buff[i][0];
      y1 = buff[i][1];
      x2 = buff[j][0];
      y2 = buff[j][1];
      dx = Abs(x2 - x1) + 1;
      dy = Abs(y2 - y1) + 1;
      currArea = (LONGLONG)dx * (LONGLONG)dy;
      if (maxArea < currArea) maxArea = currArea;
    }
  }
  return maxArea;
}

INT main() {
  HANDLE hFile = CreateFileA("input.txt", GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
  //HANDLE hFile = CreateFileA("input.txt.bak", GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
  LONGLONG result;
  INT len = DetermineDims(hFile);
  INT buff[len][2];
  for (INT i = 0; i < len; i++) {
    buff[i][0] = 0;
    buff[i][1] = 0;
  }
  printf("dim %d\n", len);
  ReadPoints(hFile, len, buff);

  result = Calculate(len, buff);

  // too lazy to use WinAPI here, microshit doesnt have a normal function to display numbers instead of strings
  printf("res %I64d\n", result);
  CloseHandle(hFile);
  return 0;
}
